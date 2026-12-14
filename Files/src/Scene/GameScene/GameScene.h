#include <memory>
#include "../../Shader/PostEffect.h"
#include "../../Object/Actor/Stage/Stage.h"
#include "../../Object/Common/Polygon3D.h"
#include "../SceneBase.h"
#include "BuyMenu.h"

class Player;

class GameScene : public SceneBase
{
public:
    bool Init() override;
    void Update() override;
    void LateUpdate() override;
    void Draw() override;
    void DrawUI() override;
    bool Release() override;
    void ActivateVendorMenu();

#ifdef _DEBUG
    bool IsGodMode() const { return godMode_; }
#endif

private:
    static constexpr float GAUSSIAN_SIGMA_RATIO = 2.57f;
    static constexpr float GAUSSIAN_STEPS = 7.0f;
    static constexpr float SIGMA_DECREMENT = 0.8f;

    static constexpr float SPATIAL_DAMAGE_START = 15.0f;
    static constexpr float SPATIAL_DAMAGE_MULT = 1.0f / 3.0f;
    static constexpr float SPATIAL_DAMAGE_FREQ = 1.0f;

    static constexpr float SURVIVAL_TIME = 240.0f;

    static constexpr FLOAT4 VIGNETTE_POWER = { 1.0f, 0.0f, 1.0f, 0.0f };
    static constexpr FLOAT4 VIGNETTE_COLOR = { 0.02f, 0.02f, 0.02f, 0.0f };
    static constexpr unsigned int VIGNETTE_COLOR_UINT =
        (unsigned int)(VIGNETTE_COLOR.x * 255) * 0x10000u +
        (unsigned int)(VIGNETTE_COLOR.y * 255) * 0x100u +
        (unsigned int)(VIGNETTE_COLOR.z * 255);
    static constexpr unsigned int VIGNETTE_COLOR_DAMAGE_UINT = 0x600000u;

    static constexpr Vector3 UI3D_ROT = {
        15 * MathUtil::PI_F / 180.0f, -15 * MathUtil::PI_F / 180.0f, 5 * MathUtil::PI_F / 180.0f };
    static constexpr int SHADOW_MAP_SIZE = 512 * 32;

    std::shared_ptr<Player> player_;
    std::unique_ptr<Stage> stage_;
    std::unique_ptr<BuyMenu> buyMenu_;
    Polygon3D uiPoly_;

    std::unique_ptr<PostEffect> gaussian_;
    std::unique_ptr<PostEffect> screenEffect_;

    int filteredRingNId_;
    int shadowStaticMap_;
    int shadowMap_;

    int effectScreen1Id_;
    int effectScreen2Id_;
    float sigma_ = 0.0f;
    float spDmgTimer_ = 0.0f;

    // UIån
    double prevAmmo_;
    double prevReserve_;

    // Ç¢Ç∏ÇÍè¡Ç∑
    float surviveTime_ = 0.0f;

#ifdef _DEBUG
    bool godMode_ = false;
#endif

    void DrawUI3D();

    void _StageProgress();
    void _PostEffect();

};