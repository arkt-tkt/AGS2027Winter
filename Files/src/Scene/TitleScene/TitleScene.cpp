#include <DxLib.h>
#include "../../Application.h"
#include "../../Common/DxLibUtil.h"
#include "../../Manager/InputManager.h"
#include "../../Manager/ResourceManager.h"
#include "TitleScene.h"

bool TitleScene::Init()
{
    return true;
}

void TitleScene::Update()
{
    if (InputManager::GetInstance().CheckDownMap(1, InputManager::TAGS::SYSTEM_OK))
    {
        nextScene_ = SceneBase::SCENE::GAME;
    }

    if (InputManager::GetInstance().CheckDownMap(1, InputManager::TAGS::SYSTEM_NG))
    {
        nextScene_ = SceneBase::SCENE::NONE;
    }
}

void TitleScene::Draw()
{
	std::string message = "Project: UNKNOWN\n";
    message += "  ver. beta\n";

    DrawStringFToHandle(TITLE_LOGO.x, TITLE_LOGO.y,
        message.c_str(), 0xffffffu,
        ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_SYSTEM).handleId_);

    message = "「決定」ボタンで　ゲーム開始";

    DrawStringFToHandle(Application::RESOLUTION_WIDTH / 2.0f, START_TEXT_Y,
        message.c_str(), 0xffffffu,
        ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME).handleId_);

    message = "「ｷｬﾝｾﾙ」ボタンで　ゲーム終了";

    DrawStringFToHandle(Application::RESOLUTION_WIDTH / 2.0f, START_TEXT_Y + 30,
        message.c_str(), 0xffffffu,
        ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME).handleId_);
}

void TitleScene::DrawUI()
{
}

bool TitleScene::Release()
{
    return true;
}