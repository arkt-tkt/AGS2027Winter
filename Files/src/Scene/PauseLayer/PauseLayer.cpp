#include <DxLib.h>
#include "../../Application.h"
#include "../../Common/DxLibUtil.h"
#include "../../Common/MathUtil.h"
#include "../../Manager/InputManager.h"
#include "../../Manager/ResourceManager.h"
#include "../../Manager/SceneManager.h"
#include "PauseLayer.h"

bool PauseLayer::Init()
{
    update_ = &PauseLayer::_UpdateFadeIn;
    draw_ = &PauseLayer::_DrawFading;

    auto reso = Application::RESOLUTION;

    auto& button = buttons_.emplace_back();
    button.label = "ゲームを再開";
	button.pos = { reso.x / 2.0f - BUTTON_SIZE.x * 1.5f, reso.y / 2.0f };
	button.size = BUTTON_SIZE;

    auto& button2 = buttons_.emplace_back();
    button2.label = "タイトル画面に戻る";
    button2.pos = { reso.x / 2.0f + BUTTON_SIZE.x * 1.5f, reso.y / 2.0f };
    button2.size = BUTTON_SIZE;

	return true;
}

void PauseLayer::Update()
{
    (this->*update_)();
}

void PauseLayer::Draw()
{
}

void PauseLayer::DrawUI()
{
    (this->*draw_)();
}

bool PauseLayer::Release()
{
	return true;
}

void PauseLayer::_UpdateFadeIn()
{
    fadeRate_ += scnMng_.GetDeltaTime() * FADING_RATE;

    if (fadeRate_ >= 1.0f)
    {
        fadeRate_ = 1.0f;
        update_ = &PauseLayer::_UpdateStandard;
        draw_ = &PauseLayer::_DrawStandard;
    }
}

void PauseLayer::_UpdateFadeOut()
{
    fadeRate_ -= scnMng_.GetDeltaTime() * FADING_RATE;

    if (fadeRate_ <= 0.0f)
    {
        nextScene_ = SCENE::GAME;
    }
}

void PauseLayer::_UpdateStandard()
{/*
    if (InputManager::GetInstance().CheckDownMap(1, InputManager::TAGS::SYSTEM_OK))
    {
        nextScene_ = SceneBase::SCENE::TITLE;
    }

    if (InputManager::GetInstance().CheckDownMap(1, InputManager::TAGS::SYSTEM_NG))
    {
        update_ = &PauseLayer::_UpdateFadeOut;
        draw_ = &PauseLayer::_DrawFading;
    }
    */
    for (int i = 0; i < buttons_.size(); ++i)
    {
        auto& button = buttons_[i];

        if (button.CheckHit(InputManager::GetInstance().GetMousePos()))
        {
            buttonIndex_ = i;

            if (InputManager::GetInstance().CheckDownMapMouse(1, InputManager::TAGS::SYSTEM_OK))
            {
                PressButton();
            }
        }

        if (i == buttonIndex_)
        {
            button.alpha = 0xff;
        }
        else
        {
            button.alpha = 0x80;
        }
	}

    if (InputManager::GetInstance().CheckDownMap(1, InputManager::TAGS::MOVE_RIGHT))
    {
        buttonIndex_ = (buttonIndex_ + 1) % 2;
    }
    if (InputManager::GetInstance().CheckDownMap(1, InputManager::TAGS::MOVE_LEFT))
    {
        buttonIndex_ = (2 + buttonIndex_ - 1) % 2;
    }

    if (InputManager::GetInstance().CheckDownMap(1, InputManager::TAGS::SYSTEM_OK, false))
    {
        PressButton();
    }
    if (InputManager::GetInstance().CheckDownMap(1, InputManager::TAGS::SYSTEM_NG, false))
    {
        update_ = &PauseLayer::_UpdateFadeOut;
        draw_ = &PauseLayer::_DrawFading;
    }
}

void PauseLayer::_DrawFading()
{
    DrawOverlay(static_cast<int>(fadeRate_ * DIM_ALPHA));

    const float hRWidth = Application::RESOLUTION_WIDTH / 2.0f;
    const float hRHeight = Application::RESOLUTION_HEIGHT / 2.0f;

    // ウィンドウが画面中央から開閉する
    const float halfWidth = (hRWidth - WINDOW_MARGIN.x) * fadeRate_;
    const float halfHeight = (hRHeight - WINDOW_MARGIN.y) * fadeRate_;
    DrawWindow(
        Vector2(hRWidth - halfWidth, hRHeight - halfHeight),
        Vector2(hRWidth + halfWidth, hRHeight + halfHeight));
}

void PauseLayer::_DrawStandard()
{
    DrawOverlay(DIM_ALPHA);
    DrawWindow(WINDOW_MARGIN, Application::RESOLUTION - WINDOW_MARGIN);

    DrawStringToCenterPos(Application::RESOLUTION_WIDTH / 2, 200, "ポーズメニュー", 0xffffffu,
        ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_SYSTEM).handleId_);

    for (auto& button : buttons_)
    {
        button.Draw();
    }
}

void PauseLayer::PressButton()
{
    switch (buttonIndex_)
    {
    case 0:
        update_ = &PauseLayer::_UpdateFadeOut;
        draw_ = &PauseLayer::_DrawFading;
        break;
    case 1:
        nextScene_ = SceneBase::SCENE::TITLE;
        break;
    }
}

void PauseLayer::DrawOverlay(int alpha) const
{
    SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha);
    DrawBox(0, 0, Application::RESOLUTION_WIDTH, Application::RESOLUTION_HEIGHT, OVERLAY_COLOR, TRUE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void PauseLayer::DrawWindow(Vector2 min, Vector2 max) const
{
    SetDrawBlendMode(DX_BLENDMODE_ALPHA, DIM_ALPHA);
    DrawBoxAA(min.x, min.y, max.x, max.y, WINDOW_COLOR, TRUE);
    SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

    DrawBoxAA(min.x, min.y, max.x, max.y, WINDOW_BORDER_COLOR, FALSE);
}
