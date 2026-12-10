#pragma once
#include <vector>
#include "Application.h"

struct Button;

class Setting
{
public:
	static void CreateInstance(int pad_max) { if (instance_ == nullptr) instance_ = new Setting(); }
	static Setting& GetInstance() { return *instance_; }
	static void DeleteInstance() { if (instance_ != nullptr) delete instance_; instance_ = nullptr; }

private:
	static Setting* instance_;

	Setting();
	~Setting();

	void Draw();

	Setting(const Setting&) = delete;
	Setting& operator=(const Setting&) = delete;
	Setting(Setting&&) = delete;
	Setting& operator=(Setting&&) = delete;

public:
	struct Settings
	{
		bool windowed = false;
		int outputResolutionX = 1920;
		int outputResolutionY = 1080;
		float bgmVolume = 1.0f;
		float seVolume = 1.0f;
		float mouseSensitivity = 1.0f;
	};

	void Load();
	void Save();

private:
	static constexpr Vector2 MENU_POS = { Application::RESOLUTION_WIDTH / 2, 240 };
	static constexpr Vector2 MENU_SIZE = { 480, 72 };
	static constexpr float MENU_MARGIN_Y = MENU_SIZE.y * 1.5f;

	Settings settings_;
	Settings tempSettings_;
	std::vector<Button> btns_;
};

