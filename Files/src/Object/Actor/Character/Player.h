#pragma once
#include <list>
#include <memory>
#include <numbers>
#include "../../../Common/MathUtil.h"
#include "Inventory.h"
#include "CharacterBase3D.h"

class Player : public CharacterBase3D
{
public:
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
#endif

	Inventory* GetInventoryPtr() const { return inv_.get(); }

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

#ifdef _DEBUG
	bool godMode_ = false;
#endif

	void InitParam() override;
	void InitModel() override;
	void InitAnim() override;
	void InitOther() override;

	void Move() override;
	void AnimationSwitch() override;
	void LateProc() override;

	void TurnVisual() override;

};
