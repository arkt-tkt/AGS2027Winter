#include <vector>
#include "../../Common/Geometry.h"
#include "../SceneBase.h"

struct Button;

class TitleScene : public SceneBase
{
public:
    bool Init() override;
    void Update() override;
    void Draw() override;
    void DrawUI() override;
    bool Release() override;

private:
	static constexpr Vector2 TITLE_LOGO = { 200, 120 };
    static constexpr Vector2 TITLE_DESC = { 280, 300 };

    static constexpr Vector2 MENU_POS = { 1360, 720 };
    static constexpr Vector2 MENU_SIZE = { 480, 44 };
    static constexpr float MENU_MARGIN_Y = MENU_SIZE.y * 1.5f;

    static constexpr Vector2 CURSOR_POS = { -66, 0 };
    static constexpr Vector2 CURSOR_LOCAL_POS[3] = {
        { 0, -16 }, { 32, 0 }, { 0, 16 } };

    static constexpr int START_TEXT_Y = 900;

    using FuncPtr = void (TitleScene::*)();

    FuncPtr update_;
    FuncPtr draw_;

    std::vector<Button> menuBtns_;
    int cursorIdx_ = 0;

    void PressMenuBtn();
    void _UpdateMenu();
    void _DrawMenu();

};