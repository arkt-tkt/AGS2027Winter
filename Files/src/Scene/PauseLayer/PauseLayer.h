#pragma once
#include "../Button.h"
#include "../SceneBase.h"

class PauseLayer : public SceneBase
{
public:
    bool Init() override;
    void Update() override;
    void Draw() override;
    void DrawUI() override;
    bool Release() override;

private:
    static constexpr float FADING_RATE = 1.0f / 0.3f;
    static constexpr unsigned int OVERLAY_COLOR = 0x000000u;
    static constexpr unsigned int WINDOW_COLOR = 0xff00ffu;
    static constexpr unsigned int WINDOW_BORDER_COLOR = 0xffffffu;
    static constexpr unsigned int DIM_ALPHA = 128;

    static constexpr Vector2 WINDOW_MARGIN = { 160, 80 };
    static constexpr Vector2 BUTTON_SIZE = { 180, 100 };

	using FuncPtr = void (PauseLayer::*)();

    FuncPtr update_;
    FuncPtr draw_;
    float fadeRate_ = 0.0f;

    Button resumeButton_;
    Button titleButton_;
    std::vector<Button> buttons_;
    int buttonIndex_;

    void _UpdateFadeIn();
    void _UpdateFadeOut();
    void _UpdateStandard();

    void _DrawFading();
    void _DrawStandard();

    void PressButton();
    void DrawOverlay(int alpha) const;
    void DrawWindow(Vector2 min, Vector2 max) const;

};

