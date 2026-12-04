#include <DxLib.h>
#include "Manager/ResourceManager.h"
#include "Setting.h"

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
	}
}

void Setting::Save()
{
	auto setting = ResourceManager::GetInstance().Load(ResourceManager::SRC::JSON_SETTINGS);

	for (auto& [key, data] : setting.json_.items())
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
	}


}
