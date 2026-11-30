#pragma once
#include "../ActorBase3D.h"

class Platform : public ActorBase3D
{
public:
	// 透過させるフレームの番号
	static constexpr int NOHIT_FRAME_ARR[] = {
		468, 493
	};

	Platform();

	void Update() override;
	void Draw() override;

private:
	// スカイドーム
	Transform3D skyDome_;

	// パラメータ初期化
	void InitParam() override;
	// モデル初期化
	void InitModel() override;
	// アニメ初期化
	void InitAnim() override;

	void Collision() override;

};