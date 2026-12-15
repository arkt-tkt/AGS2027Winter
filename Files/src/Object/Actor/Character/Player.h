#pragma once
#include <list>
#include <map>
#include <memory>
#include "../../../Common/MathUtil.h"
#include "Inventory.h"
#include "CharacterBase3D.h"

class Player : public CharacterBase3D
{
public:
	enum class INTERACT_TYPE
	{
		CAPTURE_POINT_A,
		CAPTURE_POINT_B,
		CAPTURE_POINT_C,
		CAPTURE_POINT_D,
		CAPTURE_POINT_E,
		RESUPPLY,
		VENDOR,
		EVAC_POINT,
		MAX
	};

	struct InteractProf
	{
		float ratio = 0.0f;
		float time = 1.0f;
		const char* message = "";
	};

	Player(int player_num);

	void Draw() override;
#ifdef _DEBUG
	void DrawUI() override;
#endif
	void Release() override;

	// プレイヤー番号（0始まり）
	const int& GetPlayerNumber() const { return PLAYER_NUM; }
	const int& GetInputNumber() const { return INPUT_NUM; }

#ifdef _DEBUG
	void SetGodMode(bool in) { godMode_ = in; }

	// ダメージを計算
	void CalcDamage(float num, bool ignore_shield = false, bool ignore_hp = false) override;

#endif

	Inventory* GetInventoryPtr() const { return inv_.get(); }

	float GetInteract(INTERACT_TYPE type) const;
	void SetInteract(INTERACT_TYPE type, float time = 1.0f, const char* message = "");
	void DeleteInteract(INTERACT_TYPE type);
	const std::map<INTERACT_TYPE, InteractProf>& GetInteractAll() const { return interact_; }

private:
	static constexpr float PLAYER_SCALE = 0.4f;
	static constexpr Position3 PLAYER_POSITION_INIT = { -700, 0, 1700 };
	static constexpr Position3 PLAYER_POSITION_LOCAL = { 0.0f, 0.0f, 0.0f };
	static constexpr Position3 PLAYER_ROTATION_INIT = { 0.0f, MathUtil::PI_F, 0.0f };

	static constexpr int ROTATABLE_FRAME_INDEX[] = { 2, 3, 4 };

	static constexpr int INPUT_INDEX_ADJUSTER = 1;

	static constexpr float INVINCIBLE_TIME = 3.0f;

	const int PLAYER_NUM;
	const int INPUT_NUM;

	bool sprintFlag_ = false;

	std::unique_ptr<Inventory> inv_;
	std::map<INTERACT_TYPE, InteractProf> interact_;

#ifdef _DEBUG
	bool godMode_ = false;
#endif

	void InitParam() override;
	void InitModel() override;
	void InitAnim() override;
	void InitOther() override;

	void Move() override;
	void AfterMove() override;
	void AnimationSwitch() override;

	void LateProc() override;

	void TurnVisual() override;

};
