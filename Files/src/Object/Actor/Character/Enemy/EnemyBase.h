#pragma once
#include "../CharacterBase3D.h"

class EnemyBase : public CharacterBase3D
{
	friend class EnemyManager;

public:
	enum class TYPE
	{
		RUSHER,
	};

	EnemyBase(EnemyManager* manager);

	void Draw() override;
	void Release() override;

	void GetSoundPos(const Position3& pos);

private:
	static constexpr float SCALE = 0.4f;
	static constexpr float CHASE_UPDATE_SOUND_LEN_SPACE = 25.0f;
	static constexpr float TARGET_NEAR = 38.0f;
	static constexpr float ATTACK_RANGE = TARGET_NEAR * 1.25f;
	static constexpr float ATTACK_HIT_RADIUS = 12.5f;

	static constexpr float GROWL_COOLTIME = 1.75f;

	// マネージャ
	EnemyManager& enmMng_;

	// 壁に当たったか
	bool hitWall_ = false;

	// 追跡状態
	bool chasing_ = false;
	// 直前フレームの追跡状態
	bool prevChasing_ = chasing_;
	// 最後に知覚情報で得られた行先
	Position3 chasePos_;
	// 経路探索のパス
	std::vector<int> pathData_;
	// 最後に通過したノード
	unsigned int lastNode_ = (unsigned int)(-1);
	// 攻撃が当たる状態
	bool isCanHit_ = false;
	// 唸り声を上げるクールタイム
	float growlCT_ = 0.0f;

	void InitParam() override;
	void InitModel() override;
	void InitAnim() override;
	void InitOther() override;

	void Move() override;
	void LateProc() override;
	void AnimationSwitch() override;

	void CollisionMove() override;
	void Dead() override;

	void TurnVisual() override;

	void AttackPlayer();

};
