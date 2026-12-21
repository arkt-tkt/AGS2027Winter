#pragma once
#include "../Character/CharacterBase3D.h"

class Player;
class Stage;

class Vendor : public CharacterBase3D
{
	friend Stage;

public:
	static constexpr float INTERACT_TIME = 1.0f;

	// コンストラクタ
	Vendor(Stage* ptr);

	// 描画処理
	void Draw() override;
	// UI描画処理
	void DrawUI() override;

	// 起動する
	void Activate();

private:
	// 拡大率
	static constexpr float SCALE = 0.36f;
	static constexpr Vector3 INIT_ROTATION = { 0, MathUtil::PI_F * 0.5f, 0 };

	Stage& stage_;

	float interactTimer_ = 0.0f;
	bool inRange_ = false;

	// パラメータ初期化
	void InitParam() override {}
	// モデル初期化
	void InitModel() override;
	// アニメ初期化
	void InitAnim() override {}

	// 移動処理
	void Move() override;

};