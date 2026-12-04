#include "../../Common/Geometry.h"
#include "../SceneBase.h"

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
    static constexpr int START_TEXT_Y = 900;

};