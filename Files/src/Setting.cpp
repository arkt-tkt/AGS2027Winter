#include <DxLib.h>
#include "Common/DxLibUtil.h"
#include "Manager/ResourceManager.h"
#include "Scene/Button.h"
#include "Setting.h"

Setting::Setting()
{
	Load();
}

Setting::~Setting()
{
	Save();
}

void Setting::Draw()
{
	auto fsid = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_SYSTEM).handleId_;
	auto fid = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME).handleId_;

	DrawStringC(Application::RESOLUTION_WIDTH / 2, 240, "ê›íË", 0xffffffu, fsid);
	



}

void Setting::Load()
{
	auto& setting = ResourceManager::GetInstance().Load(ResourceManager::SRC::JSON_SETTINGS);

	for (auto& [key, data] : setting.json_.items())
	{
		if (key == "Windowed")
		{
			settings_.windowed = data.get<bool>();
		}
		else if (key == "OutputResolutionX")
		{
			settings_.outputResolutionX = data.get<int>();
		}
		else if (key == "OutputResolutionY")
		{
			settings_.outputResolutionY = data.get<int>();
		}
		else if (key == "BGMVolume")
		{
			settings_.bgmVolume = data.get<float>();
		}
		else if (key == "SEVolume")
		{
			settings_.seVolume = data.get<float>();
		}
		else if (key == "MouseSensitivity")
		{
			settings_.mouseSensitivity = data.get<float>();
		}
	}
}

void Setting::Save()
{
	auto& setting = ResourceManager::GetInstance().Load(ResourceManager::SRC::JSON_SETTINGS);

	// èëÇ´çûÇ›ópÇÃé Çµ
	nlohmann::json json = setting.json_;

	for (auto& [key, data] : json.items())
	{
		if (key == "Windowed")
		{
			data = settings_.windowed;
		}
		else if (key == "OutputResolutionX")
		{
			data = settings_.outputResolutionX;
		}
		else if (key == "OutputResolutionY")
		{
			data = settings_.outputResolutionY;
		}
		else if (key == "BGMVolume")
		{
			data = settings_.bgmVolume;
		}
		else if (key == "SEVolume")
		{
			data = settings_.seVolume;
		}
		else if (key == "MouseSensitivity")
		{
			data = settings_.mouseSensitivity;
		}
	}

	setting.SaveJSON(json);
}
