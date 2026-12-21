#include <DxLib.h>
#include "../../Application.h"
#include "../../Common/DxLibUtil.h"
#include "../../Manager/AudioManager.h"
#include "../../Manager/InputManager.h"
#include "../../Manager/ResourceManager.h"
#include "../Button.h"
#include "TitleScene.h"

bool TitleScene::Init()
{
    update_ = &TitleScene::_UpdateMenu;
    draw_ = &TitleScene::_DrawMenu;

    auto fId = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME).handleId_;

    Button btn;
    btn.font = fId;
    btn.pos = MENU_POS;
    btn.size = MENU_SIZE;
    btn.ChangeDrawPattern(Button::DRAW_PATT::CENTER);

    btn.label = "ゲーム開始";
    menuBtns_.emplace_back(btn);

    btn.label = "ゲーム終了";
    btn.pos.y += MENU_MARGIN_Y;
    menuBtns_.emplace_back(btn);

    return true;
}

void TitleScene::Update()
{
    (this->*update_)();
}

void TitleScene::Draw()
{
	std::string message = "Project: UNKNOWN";

    DrawStringFToHandle(TITLE_LOGO.x, TITLE_LOGO.y,
        message.c_str(), 0xffffffu,
        ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_SYSTEM).handleId_);

    (this->*draw_)();
}

void TitleScene::DrawUI()
{
}

bool TitleScene::Release()
{
    return true;
}

void TitleScene::PressMenuBtn()
{
    AudioManager::GetInstance().Play(ResourceManager::SRC::SE_CONFIRM);

    switch (cursorIdx_)
    {
    case 0:
        nextScene_ = SceneBase::SCENE::GAME;
        break;
    case 1:
        nextScene_ = SceneBase::SCENE::NONE;
        break;
    }
}

void TitleScene::_UpdateMenu()
{
    auto& input = InputManager::GetInstance();

	auto prevIndex = cursorIdx_;

    for (int i = 0; i < menuBtns_.size(); ++i)
    {
        auto& button = menuBtns_[i];

        if (button.CheckHit(input.GetMousePos()))
        {
            if (input.IsMouseMoved())
            {
                cursorIdx_ = i;
            }

            if (input.CheckDownMapMouse(1, InputManager::TAGS::SYSTEM_OK))
            {
                PressMenuBtn();
            }
        }
    }

    int size = int(menuBtns_.size());

    if (input.CheckDownMap(1, InputManager::TAGS::MOVE_DOWN))
    {
        cursorIdx_ = (cursorIdx_ + 1) % size;
    }
    if (input.CheckDownMap(1, InputManager::TAGS::MOVE_UP))
    {
        cursorIdx_ = (size + cursorIdx_ - 1) % size;
    }

    if (input.CheckDownMap(1, InputManager::TAGS::SYSTEM_OK, false))
    {
        PressMenuBtn();
    }

    if (input.CheckDownMap(1, InputManager::TAGS::SYSTEM_NG))
    {
        nextScene_ = SceneBase::SCENE::NONE;
        AudioManager::GetInstance().Play(ResourceManager::SRC::SE_WINDOW_CLOSE);
    }

    if (prevIndex != cursorIdx_)
    {
        AudioManager::GetInstance().Play(ResourceManager::SRC::SE_CURSOR);
    }
}

void TitleScene::_DrawMenu()
{
    for (int i = 0; i < menuBtns_.size(); ++i)
    {
        auto& button = menuBtns_[i];

        button.Draw();

        if (cursorIdx_ == i)
        {
            auto pos = button.pos - Vector2(button.size.x / 2, 0) + CURSOR_POS;

            DrawTriangleAA(
                pos.x + CURSOR_LOCAL_POS[0].x,
                pos.y + CURSOR_LOCAL_POS[0].y,
                pos.x + CURSOR_LOCAL_POS[1].x,
                pos.y + CURSOR_LOCAL_POS[1].y,
                pos.x + CURSOR_LOCAL_POS[2].x,
                pos.y + CURSOR_LOCAL_POS[2].y,
                0xffffffu, TRUE
            );
        }
    }
}
