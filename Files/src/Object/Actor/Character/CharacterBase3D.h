#pragma once
#include <list>
#include "../../Common/AnimationController.h"
#include "../ActorBase3D.h"

class CharacterBase3D : public ActorBase3D
{
public:
	// ステータス構造体
	struct Stats
	{
		int model = 0;
		Vector3 scale = { 1.0f, 1.0f, 1.0f };
		int bounty = 0;

		float hp = 100;
		float regen = 1.0f; // HP自然回復量
		float heal = 0; // HP回復量
		float shield = 100;
		float recharge = 2.0f;
		float armor = 0; // 装甲値(敵専用)
		float damage = 5; // 攻撃力(敵専用)
		float attackSpeed = 1.0f;
		float movement = 120;
		float sprint = 1.8f;
		float sprintTrans = 4.0f;
		float accel = 9.0f; // 加速度
		float deccel = 9.0f; // 減速度
	};

	// ステータス効果構造体
	struct StatEffects
	{
		float duration = 0.0f;
		unsigned int color = 0xffffffu;

		float healAdd = 0.0f;
		float shieldAdd = 0.0f;
	};

	static constexpr Stats STATS_INIT = {};

	static constexpr float JUMP_OFFSET = 3.0f;
	static constexpr float JUMP_POW = 6.4f;
	static constexpr float GRAVITY_POW = 32.0f;
	static constexpr float MAX_FALL_VELOCITY = -24.0f;

	static constexpr float DAMAGE_TIMER_MAX = 0.5f;

	CharacterBase3D() : ActorBase3D() {}

	void Update() override final;
	void LateUpdate() override final;

	void Draw() override;
	
	// アニメーションコントローラを取得
	const std::unique_ptr<AnimationController>& GetAnimControl() const { return animation_; }
	// 生存フラグを取得
	virtual const bool& IsAlive() const { return isAlive_; }
	// ダッシュ状態を取得
	const float& GetSprintPower() const { return sprintStance_; }
	// 移動禁止フラグを取得
	const bool& IsStop() const { return stop_; }
	// 移動禁止フラグを設定
	void SetStop(bool stop) { stop_ = stop; }

	// HPを取得
	float GetHP() const { return hp_; }
	// 最大HPを取得
	float GetMaxHP() const { return stats_.hp; }
	// シールド値を取得
	float GetShield() const { return shield_; }
	// 最大シールド値を取得
	float GetMaxShield() const { return stats_.shield; }

	// スコア加算
	void AddScore(int num) { score_ += num; }
	// スコア加算
	bool ConsumeScore(int num);
	// スコア取得
	const int GetScore() const { return score_; }

	// ダメージを計算
	virtual void CalcDamage(float num, bool ignore_shield = false, bool ignore_hp = false);
	// 死亡時真っ先に一度だけ走る処理
	virtual void Dead() {}
	// ダメージタイマを取得
	float GetDamageTimer() const { return damageTimer_; }
	// 無敵状態を取得
	bool IsInvincible() const { return invincible_ < 0.0f; }
	//
	void GainStatEffect(int num);
	//
	std::map<int, float> GetStatEffectMap() { return statEffects_; }

protected:
	// シールドのダメージ吸収率(0付近)
	static constexpr float SHIELD_ABSORVE_MIN = 0.4f;
	// シールドのダメージ吸収率(最大値)
	static constexpr float SHIELD_ABSORVE_MAX = 0.667f;

	// アニメータ
	std::unique_ptr<AnimationController> animation_;
	// 地面用線分コライダ
	std::pair<Vector3, Vector3> lineCollider_;
	// 発射物のヒットログ(ほぼ敵専用)
	std::map<CharacterBase3D*, float> hitLog_;

	// 基礎ステータス
	Stats baseStats_;
	// ステータス効果
	std::map<int, float> statEffects_;
	// 現在のステータス
	Stats stats_;
	// 生存フラグ
	bool isAlive_ = true;
	// ダッシュ状態フラグ
	float sprintStance_ = 0.0f;
	// 移動禁止フラグ
	bool stop_ = false;

	// 現在のHP
	float hp_ = 100.0f;
	// 現在のシールド
	float shield_ = 100.0f;
	// ダメージを受けると作動するタイマ
	float damageTimer_ = 0.0f;

	// 無敵状態タイマー
	float invincible_ = 0.0f;
	// スコア
	int score_ = 0;

	// ローカル移動方向
	Vector3 moveDir_;

	// 着地状態
	bool isLanding_ = true;
	// 衝突時の対法線平行移動速度をフルスピードで可能にするかどうか
	bool fullSpeedParallel_ = false;

	// ジャンプ入力への反応
	void Jump();

	// 状態効果処理
	void UpdateStatEffects();

	// アニメーション変更
	virtual void AnimationSwitch() {}

	// ステージに対するカプセルコライダの衝突判定
	bool CollisionStage();
	// CollisionStage() = trueの場合のみ発生する移動処理
	virtual void CollisionMove() {}
	// 重力方向の衝突判定
	void CollisionGravity();
	// 発射物の衝突判定
	void CollisionProjectile();

	// Move関数直後に走る処理
	virtual void AfterMove() {}
	// その他下位クラスの処理
	virtual void LateProc() {}

	// 視線判定
	bool CheckLOS(int away_model_id);
	// ヒットログ書き込み
	void WriteHitLog(CharacterBase3D* ptr, float dmg);
};
