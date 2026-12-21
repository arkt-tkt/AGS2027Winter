#include <DxLib.h>
#include "../../Application.h"
#include "../../Common/DxLibUtil.h"
#include "../../Common/MathUtil.h"
#include "../../Manager/AudioManager.h"
#include "../../Manager/InputManager.h"
#include "../../Manager/ResourceManager.h"
#include "../../Manager/SceneManager.h"
#include "PauseLayer.h"

bool PauseLayer::Init()
{
    update_ = &PauseLayer::_UpdateFadeIn;
    draw_ = &PauseLayer::_DrawFading;

    auto fId = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME).handleId_;
    auto reso = Application::RESOLUTION;

    auto& button = buttons_.emplace_back();
    button.label = "ゲームを再開";
	button.pos = { reso.x / 2.0f - BUTTON_SIZE.x, reso.y / 2.0f };
	button.size = BUTTON_SIZE;
    button.font = fId;
    button.ChangeDrawPattern(Button::DRAW_PATT::CENTER);

    auto& button2 = buttons_.emplace_back();
    button2.label = "タイトル画面に戻る";
    button2.pos = { reso.x / 2.0f + BUTTON_SIZE.x, reso.y / 2.0f };
    button2.size = BUTTON_SIZE;
    button2.font = fId;
    button2.ChangeDrawPattern(Button::DRAW_PATT::CENTER);

	AudioManager::GetInstance().Play(ResourceManager::SRC::SE_WINDOW_OPEN);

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
{
    auto& input = InputManager::GetInstance();

    auto prevIndex = buttonIndex_;

    for (int i = 0; i < buttons_.size(); ++i)
    {
        auto& button = buttons_[i];

        if (button.CheckHit(input.GetMousePos()))
        {
            if (input.IsMouseMoved())
            {
                buttonIndex_ = i;
            }

            if (input.CheckDownMapMouse(1, InputManager::TAGS::SYSTEM_OK))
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

    if (input.CheckDownMap(1, InputManager::TAGS::MOVE_RIGHT))
    {
        buttonIndex_ = (buttonIndex_ + 1) % int(buttons_.size());
    }
    if (input.CheckDownMap(1, InputManager::TAGS::MOVE_LEFT))
    {
        buttonIndex_ = (int(buttons_.size()) + buttonIndex_ - 1) % int(buttons_.size());
    }

    if (input.CheckDownMap(1, InputManager::TAGS::SYSTEM_OK, false))
    {
        PressButton();
    }
    if (input.CheckDownMap(1, InputManager::TAGS::SYSTEM_NG))
    {
        update_ = &PauseLayer::_UpdateFadeOut;
        draw_ = &PauseLayer::_DrawFading;
        AudioManager::GetInstance().Play(ResourceManager::SRC::SE_WINDOW_CLOSE);
    }

    if (prevIndex != buttonIndex_)
    {
        AudioManager::GetInstance().Play(ResourceManager::SRC::SE_CURSOR);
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
    auto sysFId = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_SYSTEM).handleId_;

    DrawOverlay(DIM_ALPHA);
    DrawWindow(WINDOW_MARGIN, Application::RESOLUTION - WINDOW_MARGIN);

    DrawStringC(Application::RESOLUTION_WIDTH / 2, 200,
        "ポーズメニュー", 0xffffffu, sysFId);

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
        AudioManager::GetInstance().Play(ResourceManager::SRC::SE_WINDOW_CLOSE);
        break;
    case 1:
        nextScene_ = SceneBase::SCENE::TITLE;
        AudioManager::GetInstance().Play(ResourceManager::SRC::SE_CONFIRM);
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
