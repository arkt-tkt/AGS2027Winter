#include "../../Manager/InputManager.h"
#include "GuideScene.h"

void GuideScene::Update()
{
    if (InputManager::GetInstance().CheckDownMapMouse(
        1, InputManager::TAGS::SYSTEM_OK))
    {
		nextScene_ = SceneBase::SCENE::GAME;
    }
}

void GuideScene::Draw()
{
}
