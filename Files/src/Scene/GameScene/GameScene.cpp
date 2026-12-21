#include <DxLib.h>
#include <EffekseerForDXLib.h>
#include "../../Application.h"
#include "../../Common/DxLibUtil.h"
#include "../../Common/MathUtil.h"
#include "../../Manager/AudioManager.h"
#include "../../Manager/EnemyManager.h"
#include "../../Manager/InputManager.h"
#include "../../Manager/ItemManager.h"
#include "../../Manager/ProjectileManager.h"
#include "../../Manager/ResourceManager.h"
#include "../../Manager/SceneManager.h"
#include "../../Object/Actor/Character/Player.h"
#include "GameScene.h"

bool GameScene::Init()
{
    auto& resLoad = ResourceManager::GetInstance();
    using COL_TY = Collider3D::TYPE;
    
    // アイテムマネージャ
    ItemManager::CreateInstance();
	ItemManager::GetInstance().LoadItemData();

    // ステージ
    stage_ = std::make_unique<Stage>(this);
    stage_->Init();

    // プレイヤー
    player_ = std::make_shared<Player>(0);
    player_->Init();
    auto stCols = stage_->GetWeakColliders();
    player_->AddAwayColliders(stCols);

    // ステージ(続き)
    stage_->SetPlayerPtr(player_);

    // カメラ
    auto& cam = SceneManager::GetInstance().GetCameraPtr();
    cam.Reset();
    cam.SetFollowTransform(&player_->GetTransform());
    cam.AddAwayColliders(player_->GetTypedColliders(COL_TY::PLAYER));
    cam.AddAwayColliders(stage_->GetColliders());
    cam.Update();

    // プレイヤー(続き)
    player_->GetInventoryPtr()->SetSharedAwayColliders(stCols);
    player_->GetInventoryPtr()->Init();

    buyMenu_ = std::make_unique<BuyMenu>(player_);
    
    uiPoly_.handle_ = MakeScreen(512, 512, TRUE);

    // 敵マネージャ
    EnemyManager::CreateInstance(this);
    EnemyManager::GetInstance().SetPlayerPtr(player_);
    EnemyManager::GetInstance().SetPathFindPtr(stage_->GetPathFindPtr());
    EnemyManager::GetInstance().AddAwayColliders(stage_->GetColliders());

    // 発射物マネージャ
    ProjectileManager::CreateInstance();

    // 音源マネージャ
    AudioManager::GetInstance().Play(ResourceManager::SRC::BGM_GAME);

    // ポストエフェクト関連
    effectScreen1Id_ = MakeScreen(int(Application::RESOLUTION.x), int(Application::RESOLUTION.y));
    effectScreen2Id_ = MakeScreen(int(Application::RESOLUTION.x), int(Application::RESOLUTION.y));

    auto& shaderProf1 = resLoad.Load(ResourceManager::SRC::SHADER_GAUSS);
    gaussian_ = std::make_unique<PostEffect>(
        shaderProf1.handleId_, shaderProf1.constBufferId_, shaderProf1.constBufferSize_);
    gaussian_->SetUseTextures({ Application::GetInstance().GetPreDrawScreen() });
    gaussian_->MakeSquareVertex(Vector2(0, 0), Application::RESOLUTION);
    gaussian_->SetTexAddressMode(PostEffect::TEXADDRESS::WRAP);
    gaussian_->AddConstantBuffer({ 1.0f, 0.0f,
        1.0f / Application::RESOLUTION.x, 1.0f / Application::RESOLUTION.y });
    gaussian_->AddConstantBuffer({ sigma_, GAUSSIAN_STEPS, false, false });

    auto& shaderProf2 = resLoad.Load(ResourceManager::SRC::SHADER_SCREEN);
    screenEffect_ = std::make_unique<PostEffect>(
        shaderProf2.handleId_, shaderProf2.constBufferId_, shaderProf2.constBufferSize_);
    screenEffect_->SetUseTextures({ effectScreen2Id_ });
    screenEffect_->MakeSquareVertex(Vector2(0, 0), Application::RESOLUTION);
    screenEffect_->SetTexAddressMode(PostEffect::TEXADDRESS::WRAP);
    screenEffect_->AddConstantBuffer(VIGNETTE_POWER);
    screenEffect_->AddConstantBuffer(VIGNETTE_COLOR);
    screenEffect_->AddConstantBuffer({ 0.0f, 1.0f, 0.0f, 0.75f });

    // 画像系
    int w, h;
    GetGraphSize(ResourceManager::GetInstance().Load(ResourceManager::SRC::IMAGE_RING_N).handleId_,
        &w, &h);
    filteredRingNId_ = MakeGraph(w, h);
    GraphFilterBlt(ResourceManager::GetInstance().Load(ResourceManager::SRC::IMAGE_RING_N).handleId_,
        filteredRingNId_, DX_GRAPH_FILTER_HSB, 0, 0, 0, -0x80);

    shadowStaticMap_ = MakeShadowMap(SHADOW_MAP_SIZE, SHADOW_MAP_SIZE);
    SetShadowMapDrawArea(shadowStaticMap_, VGet(-3000, -500, -3000), VGet(3000, 2000, 3000));

    ShadowMap_DrawSetup(shadowStaticMap_);
    stage_->DrawStatic();
    ShadowMap_DrawEnd();
    
    shadowMap_ = MakeShadowMap(SHADOW_MAP_SIZE, SHADOW_MAP_SIZE);
    //SetShadowMapDrawArea(shadowMap_, VGet(-1500, -500, -1500), VGet(1500, 1500, 1500));

    return true;
}

void GameScene::Update()
{
    const auto& input = InputManager::GetInstance();

    _StageProgress();

    if (player_->GetHP() > 0.0f)
    {
        if (input.CheckDownMap(
            player_->GetInputNumber(), InputManager::TAGS::VIEW_CHANGE_MODE))
        {
            scnMng_.GetCameraPtr().SwitchFollowMode();
        }

        if (input.CheckDownMap(
            player_->GetInputNumber(), InputManager::TAGS::VIEW_SWITCH_SIDE))
        {
            scnMng_.GetCameraPtr().SwitchCameraSide();
        }
    }
    else
    {
        scnMng_.GetCameraPtr().ChangeCameraMode(Camera::MODE::FOLLOW_FP);
    }

    stage_->Update();

#ifdef _DEBUG
    player_->SetGodMode(godMode_);
#endif
    player_->Update();

    EnemyManager::GetInstance().Update();

    ProjectileManager::GetInstance().Update();

    buyMenu_->Update();

    if (input.CheckDownMap(1, InputManager::TAGS::SYSTEM_PAUSE))
    {
        nextScene_ = SceneBase::SCENE::PAUSE;
    }
    else if (!player_->IsAlive())
    {
        nextScene_ = SceneBase::SCENE::END;
    }

    UpdateEffekseer3D();

    _PostEffect();
}

void GameScene::LateUpdate()
{
    scnMng_.GetCameraPtr().Update(); 

    EnemyManager::GetInstance().LateUpdate();

    player_->LateUpdate();

    scnMng_.GetCameraPtr().CalcCameraRotation();

    player_->GetInventoryPtr()->LateUpdate();

    scnMng_.GetCameraPtr().CalcCameraRotation();
}

void GameScene::Draw()
{
    DrawUI3D();

    ShadowMap_DrawSetup(shadowMap_);

    stage_->Draw();

    EnemyManager::GetInstance().Draw();

    player_->Draw();

    ShadowMap_DrawEnd();

    SetUseShadowMap(0, shadowStaticMap_);
    SetUseShadowMap(1, shadowMap_);

    stage_->DrawStatic();
    stage_->Draw();

    EnemyManager::GetInstance().Draw();

    ProjectileManager::GetInstance().Draw();

    //DrawEffekseer3D_Begin();
    //DrawEffekseer3D_End();
    DrawEffekseer3D();

    player_->Draw();

    SetUseShadowMap(0, -1);
    SetUseShadowMap(1, -1);

#ifdef _DEBUG
    if (godMode_) return;
#endif

    // ここから画面効果(ポストエフェクト)
    SetDrawScreen(effectScreen1Id_);

    if (sigma_ != 0.0f)
    {
        gaussian_->SetUseTextures({ Application::GetInstance().GetPreDrawScreen() });
        gaussian_->EditConstantBuffer(0, { 1.0f, 0.0f,
            1.0f / Application::RESOLUTION.x, 1.0f / Application::RESOLUTION.y });
        gaussian_->Draw();

        SetDrawScreen(effectScreen2Id_);

        gaussian_->SetUseTextures({ effectScreen1Id_ });
        gaussian_->EditConstantBuffer(0, { 0.0f, 1.0f,
            1.0f / Application::RESOLUTION.x, 1.0f / Application::RESOLUTION.y });
        gaussian_->Draw();

        SetDrawScreen(effectScreen1Id_);

        screenEffect_->SetUseTextures({ effectScreen2Id_ });
        screenEffect_->Draw();
    }
    else
    {
        screenEffect_->SetUseTextures({ Application::GetInstance().GetPreDrawScreen() });
        screenEffect_->Draw();
    }

    SetDrawScreen(Application::GetInstance().GetPreDrawScreen());

    DrawGraph(0, 0, effectScreen1Id_, TRUE);
}

void GameScene::DrawUI()
{
#ifdef _DEBUG
    TestDrawShadowMap(shadowStaticMap_, 1720, 0, 1920, 200);
    TestDrawShadowMap(shadowMap_, 1720, 200, 1920, 400);
#endif
    stage_->DrawUI();

    ProjectileManager::GetInstance().DrawUI();
#ifdef _DEBUG
    player_->DrawUI();

    DrawFormatString(20, 200, 0xffffffu, "起動中の装置: %1d\n作戦進行度: %.1f%%",
        stage_->GetCaptureCount(), stage_->GetProgress() * 100.0f);
#endif

	auto fId = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME).handleId_;

    SetUseZBuffer3D(FALSE); SetUseLighting(FALSE);
    uiPoly_.Draw();
    SetUseZBuffer3D(TRUE); SetUseLighting(TRUE);
    
    int x = 1320, y = 900, xp = 500;
    auto& interact = player_->GetInteractAll();
    for (auto& i : interact)
    {
        DrawFormatStringToHandle(x, y, 0xffffffu, fId, i.second.message);

        DrawBox(x, y + 32, x + xp, y + 62, 0u, TRUE);
        DrawBox(x, y + 32, x + int(i.second.ratio * xp), y + 62, 0xff8000u, TRUE);
        DrawBox(x, y + 32, x + xp, y + 62, 0xffffffu, FALSE);

        y -= 100;
    }

    buyMenu_->Draw();
}

bool GameScene::Release()
{
    DeleteGraph(effectScreen1Id_);
    DeleteGraph(effectScreen2Id_);

    DeleteGraph(uiPoly_.handle_);
    DeleteGraph(filteredRingNId_);
	DeleteShadowMap(shadowStaticMap_);
    DeleteShadowMap(shadowMap_);

    AudioManager::GetInstance().Stop(ResourceManager::SRC::BGM_GAME);

    auto& cam = SceneManager::GetInstance().GetCameraPtr();
    cam.SetFollowTransform();
    cam.ResetAwayColliders();

    stage_->Release();
    player_->Release();

    EnemyManager::DeleteInstance();
    ProjectileManager::DeleteInstance();
    ItemManager::DeleteInstance();

    return true;
}

void GameScene::ActivateVendorMenu()
{
    if (buyMenu_) buyMenu_->Activate();
}

void GameScene::DrawUI3D()
{
    SetDrawScreen(uiPoly_.handle_);
    ClearDrawScreen();

    SetDrawBlendMode(DX_BLENDMODE_ALPHA, 0xa0);
    DrawCircleAA(256, 256, 256, 32, 0x101010u);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0x0);

    auto fId = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME).handleId_;
    auto fSId = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_SYSTEM).handleId_;

    std::map<float, unsigned int> colorMap;
    colorMap.emplace(0.0f, 0xff0000u);
    colorMap.emplace(0.15f, 0xff0000u);
    colorMap.emplace(0.35f, 0xff8000u);
    colorMap.emplace(0.5f, 0xffff00u);
    colorMap.emplace(0.8f, 0xffffffu);
    colorMap.emplace(1.0f, 0xffffffu);
    auto healthCol = LerpColorMap(colorMap,
        MathUtil::Saturate(player_->GetHP() / CharacterBase3D::STATS_INIT.hp));

    colorMap.clear();
    colorMap.emplace(0.0f, 0x808080u);
    colorMap.emplace(0.01f, 0xffc040u);
    colorMap.emplace(0.5f, 0xc0ffffu);
    colorMap.emplace(1.0f, 0x40ffffu);
    auto shieldCol = LerpColorMap(colorMap,
        MathUtil::Saturate(player_->GetShield() / CharacterBase3D::STATS_INIT.shield));

    auto& iDat = player_->GetInventoryPtr()->GetData();
    auto ammo = player_->GetInventoryPtr()->GetAmmo();
    int y = 48;

    // 進行度
    auto prog = std::to_string(stage_->GetProgress());
    prog.resize(4);
    DrawStringC(256, y, "危険度", 0xff8000u, fId);
    DrawStringC(256, y + 30, prog.c_str(), 0xffffffu, fId);

    y = 200;
    // HP
    DrawRotaGraph(60, y, 0.2, 0.0,
        ResourceManager::GetInstance().Load(ResourceManager::SRC::IMAGE_HEALTH).handleId_, TRUE);
    DrawStringC(160, y, std::to_string(MathUtil::Round(player_->GetHP())).c_str(), healthCol, fSId);

    // シールド
    DrawRotaGraph(512 - 60, y, 0.2, 0.0,
        ResourceManager::GetInstance().Load(ResourceManager::SRC::IMAGE_SHIELD).handleId_, TRUE);
    DrawStringC(512 - 160, y, std::to_string(MathUtil::Round(player_->GetShield())).c_str(), shieldCol, fSId);

    y = 280;
    // クレジット
    DrawRotaGraph(72, y, 0.14, 0.0,
        ResourceManager::GetInstance().Load(ResourceManager::SRC::IMAGE_CREDIT).handleId_, TRUE);
    DrawStringC(280, y,
        ("$ " + std::to_string(player_->GetScore())).c_str(),
        0xffffffu, fId);

    y = 350;
    // タイマー
    DrawRotaGraph(72, y, 0.14, 0.0,
        ResourceManager::GetInstance().Load(ResourceManager::SRC::IMAGE_BALANCE).handleId_, TRUE);

    DrawStringC(172, y,
        (std::to_string(MathUtil::Round(stage_->GetSpStability())) + "%").c_str(),
        0xffffffu, fId);

    auto strVal = std::to_string(stage_->GetSpStabChangeRate());
    std::string subStr = "-";

    if (strVal.find(subStr) != std::string::npos)
    {
        std::size_t pos = 0;
        while ((pos = strVal.find(subStr, pos)) != std::string::npos)
        {
            strVal.erase(pos, subStr.size());
        }
        strVal.resize(4);
        strVal = "▼" + strVal;
    }
    else
    {
        strVal.resize(4);

        if (strVal != "0.00")
            strVal = "▲" + strVal;
    }
    DrawStringC(512 - 172, y, ("(" + strVal + "%)").c_str(), 0xffffffu, fId);

    // 武器
    auto width = GetDrawStringWidthToHandle(iDat.name.c_str(), -1, fId);
    if (width > 512 - 200)
    {
        double scale = 312.0 / width;
        DrawExtendStringToHandle(100, 400, scale, 1.0, iDat.name.c_str(),
            0xffffffu, fId);
    }
    else
    {
        DrawStringC(256, 416, iDat.name.c_str(), 0xffffffu, fId);
    }
    DrawStringC(256, 416 + 30, player_->GetInventoryPtr()->GetFiremodeLabel().c_str(),
        0xffffffu, fId);

    // リング部分
    auto dt = scnMng_.GetDeltaTime();

    double nowAmmo = double(ammo.first - iDat.chambering) / iDat.clipSize;
    prevAmmo_ = MathUtil::Lerp(prevAmmo_, nowAmmo, 10.0f * dt);
    DrawCircleGauge(256, 256, 100.0 * prevAmmo_,
        ResourceManager::GetInstance().Load(ResourceManager::SRC::IMAGE_RING_T).handleId_);

    nowAmmo = iDat.reserve == 0 ? 0 : double(ammo.second) / iDat.reserve;
    prevReserve_ = MathUtil::Lerp(prevReserve_, nowAmmo, 10.0f * dt);
    DrawCircleGauge(256, 256, 100.0 * prevReserve_,
        filteredRingNId_);

    auto& cam = scnMng_.GetCameraPtr();
    auto zoom = cam.GetZoom().first;
    auto& rot = cam.GetAngles();

    if (cam.GetCameraMode() == Camera::MODE::FOLLOW_TP)
    {
        uiPoly_.pos_ = cam.GetPosition() + Quaternion().EulerZXY(rot) *
            Vector3(-8.5f / (1.0f + (zoom - 1.0f) * 1.5f), -3.5f / zoom, 12);
    }
    else
    {
        uiPoly_.pos_ = cam.GetPosition() + Quaternion().EulerZXY(rot) *
            Vector3(-8.5f / zoom, -3.5f / zoom, 12);
    }
    uiPoly_.size_ = Vector3(7, 7, 0) / zoom;
    uiPoly_.rot_ = rot + UI3D_ROT;

    SetDrawScreen(Application::GetInstance().GetPreDrawScreen());
    scnMng_.GetCameraPtr().BeforeDraw();
}

void GameScene::_StageProgress()
{
    const auto& input = InputManager::GetInstance();

#ifdef _DEBUG
    if (input.CheckNowKey(KEY_INPUT_LCONTROL) && input.CheckNowKey(KEY_INPUT_LSHIFT))
    {
        if (input.CheckDownKey(KEY_INPUT_G))
        {
            godMode_ = !godMode_;
        }
        if (input.CheckDownKey(KEY_INPUT_P))
        {
            stage_->SetSpStability(14.0f);
        }
        if (input.CheckDownKey(KEY_INPUT_K))
        {
            player_->AddScore(1000);
        }
    }
#endif

    auto dt = scnMng_.GetDeltaTime();

    auto stability = stage_->GetSpStability();

    // 空間安定度
    {
        if (stability < SPATIAL_DAMAGE_START)
        {
            spDmgTimer_ += dt;

            if (spDmgTimer_ >= SPATIAL_DAMAGE_FREQ)
            {
                while (spDmgTimer_ >= SPATIAL_DAMAGE_FREQ)
                    spDmgTimer_ -= SPATIAL_DAMAGE_FREQ;
                
                auto spatialDmg = (SPATIAL_DAMAGE_START - stability) * SPATIAL_DAMAGE_MULT;

                player_->CalcDamage(spatialDmg, true);
            }
        }
        else
        {
            spDmgTimer_ = 0.0f;
        }
    }

    // ステージ進行
    {
        if (stage_->GetProgress() >= 1.0f)
        {
            scnMng_.SetNextSceneVariable(1);

            nextScene_ = SceneBase::SCENE::END;
        }
    }
}

void GameScene::_PostEffect()
{
    auto dt = scnMng_.GetDeltaTime();

    auto spRate = MathUtil::Clamp(-(stage_->GetSpStability() - 40.0f) / 40.0f, 0.0f, 1.0f);
    
    float nextSigma = spRate;
    
    nextSigma = nextSigma > player_->GetDamageTimer() / CharacterBase3D::DAMAGE_TIMER_MAX ?
        nextSigma : player_->GetDamageTimer() / CharacterBase3D::DAMAGE_TIMER_MAX;

    nextSigma = player_->GetHP() < 35.0f ?
        1.0f : nextSigma;

    if (sigma_ < nextSigma)
        sigma_ = nextSigma;
    else
        sigma_ = (std::max)(0.0f, sigma_ - SIGMA_DECREMENT * dt);

    gaussian_->EditConstantBuffer(1, { sigma_ * GAUSSIAN_SIGMA_RATIO, GAUSSIAN_STEPS, false, false });

    std::map<unsigned int, float> cbm;
    auto psem = player_->GetStatEffectMap();
    for (auto& pse : psem)
    {
        auto& sc = ItemManager::GetInstance().GetScriptData(pse.first);
        cbm.emplace(sc.color, pse.second / sc.duration);
    }
    cbm.emplace(VIGNETTE_COLOR_DAMAGE_UINT, player_->GetDamageTimer() / CharacterBase3D::DAMAGE_TIMER_MAX);
    auto vigCol = UInt2ColorF(BlendColor(cbm, VIGNETTE_COLOR_UINT));
    screenEffect_->EditConstantBuffer(1, { vigCol.r, vigCol.g, vigCol.b, false });

    screenEffect_->EditConstantBuffer(2, { spRate, 1.0f, 0.0f, 0.75f });
}
