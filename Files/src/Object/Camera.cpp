#include <cmath>
#include <DxLib.h>
#include <fstream>
#include <string>
#include <algorithm>
#include <EffekseerForDXLib.h>
#include "../Application.h"
#include "../Common/DxLibUtil.h"
#include "../Manager/AudioManager.h"
#include "../Manager/InputManager.h"
#include "../Manager/ResourceManager.h"
#include "../Manager/SceneManager.h"
#include "Common/Transform3D.h"
#include "Camera.h"

Camera::Camera()
{
	mouseCamControl_ = !InputManager::GetInstance().GetMouseVisibility();

	Reset();
}

Camera::~Camera()
{
	DeleteLightHandle(cameraLightId_);

	ResetAwayColliders();
}

void Camera::Reset()
{
	mode_ = MODE::FIXED;
	isReverseX_ = false;
	followTarget_ = nullptr;

	prevPos_ = pos_ = FIXED_CAMERA_LOCAL_POS;
	prevTargetPos_ = targetPos_ = FIXED_TARGET_POS;
	prevAngles_ = angles_ = INIT_ANGLES;

	if (cameraLightId_ != -1) DeleteLightHandle(cameraLightId_);

	cameraLightId_ = CreateSpotLightHandle(
		Vec3ToVEC(FIXED_CAMERA_LOCAL_POS),
		Vec3ToVEC(FIXED_CAMERA_ANGLES),
		CAMERA_FOV * 0.8f,
		MathUtil::PI_F / 180.0f * 15.0f, // 15度
		1000.0f,
		0.8f, 0.0001f, 5.0e-6f); // 内部的には「100.0f / 初期、距離比例の減衰率、距離二乗比例の減衰率」

	SetBackgroundColor(FOG_COLOR[0], FOG_COLOR[1], FOG_COLOR[2]);

	//SetLightUseShadowMap(0, TRUE);
	SetLightUseShadowMapHandle(cameraLightId_, 0, FALSE);
	SetLightUseShadowMapHandle(cameraLightId_, 1, FALSE);
}

void Camera::Update()
{
	prevPos_ = pos_;
	prevTargetPos_ = targetPos_;
	prevAngles_ = angles_;

	auto x = isReverseX_ ? -FOLLOW_TP_LOCAL_POS_X : FOLLOW_TP_LOCAL_POS_X;
	posLocalX_ = MathUtil::Lerp(posLocalX_, x, FOLLOW_TP_LOCAL_POS_X_TRANS_RATE);

	mouseCamControl_ = !InputManager::GetInstance().GetMouseVisibility();

	UpdateAngles();

	shakeTimer_ -= SceneManager::GetInstance().GetDeltaTime();
	if (shakeTimer_ < 0.0f) shakeTimer_ = 0.0f;

	CalcCameraRotation();
}

void Camera::BeforeDraw()
{
	// 描画の際は必ず直前に呼び出しておく
	UpdateDxLibCamera();

	CalcCameraRotation();

	// カメラの座標と回転を適用した後、Effekseerとの同期を行う
	Effekseer_Sync3DSetting();
}

#ifdef _DEBUG
void Camera::DebugDraw()
{
	using namespace MathUtil;

	const int POS_X = 1200;

	DrawFormatString(POS_X, 240, 0xffffff,
		"Camera: %.1f, %.1f, %.1f\nAngle : %.1f, %.1f, %.1f\nTarget: %.1f, %.1f, %.1f",
		pos_.x, pos_.y, pos_.z,
		RadToDeg(angles_.x), RadToDeg(angles_.y), RadToDeg(angles_.z),
		targetPos_.x, targetPos_.y, targetPos_.z);

	if (!followTarget_)
	{
		DrawFormatString(POS_X, 300, 0xffffff, "Follow: nil");
	}
	else
	{
		DrawFormatString(POS_X, 300, 0xffffff,
			"Follow: %.1f, %.1f, %.1f",
			followTarget_->position.x, followTarget_->position.y, followTarget_->position.z);
	}
}
#endif

void Camera::CalcCameraRotation()
{
	switch (mode_)
	{
	case MODE::FIXED:
		UpdateFixed(); break;
	case MODE::FOLLOW_TP:
		UpdateFollowTP(); break;
	case MODE::FOLLOW_FP:
		UpdateFollowFP(); break;
	}

	if (mode_ == MODE::FOLLOW_TP) CollisionStage();

	Vector3 finalPos = pos_;
	Vector3 finalTarget = targetPos_;

	// 画面の揺れを計算して反映させる
	ShakeScreen(finalPos, finalTarget);

	// 反動を考慮して上ベクトルを曲げる四元数
	Quaternion qRot = CameraQuaternion();

	// カメラの設定(位置と注視点による制御)
	SetCameraPositionAndTargetAndUpVec(
		Vec3ToVEC(finalPos), Vec3ToVEC(finalTarget), Vec3ToVEC(qRot * Vector3(0, 1, 0)));

	auto front = (finalTarget - finalPos).Normalized();

	AudioManager::GetInstance().Set3DListenerPos(
		finalPos, front, Vector3(0, 1, 0));

	CollisionPlayer();
}

void Camera::AddAwayCollider(std::weak_ptr<Collider3D> col)
{
	awayColliders_.push_back(col);
}

void Camera::AddAwayColliders(std::vector<std::shared_ptr<Collider3D>> cols)
{
	for (auto& col : cols)
	{
		awayColliders_.push_back(col);
	}
}

void Camera::ResetAwayColliders()
{
	awayColliders_.clear();
}

void Camera::SetFollowTransform(const Transform3D* t)
{
	if (!t)
	{
		followTarget_ = nullptr;
		ChangeCameraMode(MODE::FIXED);
		return;
	}

	followTarget_ = t;
	ChangeCameraMode(MODE::FOLLOW_FP);
}

void Camera::SetSightPosFP(const Vector3& pos)
{
	sightPosFP_ = pos;
}

void Camera::ChangeCameraMode(MODE mode)
{
	mode_ = mode;
}

void Camera::SwitchFollowMode()
{
	if (mode_ == MODE::NONE || mode_ == MODE::FIXED) return;

	auto intMode = (int)mode_;

	if (++intMode == (int)MODE::END)
	{
		intMode = (int)MODE::FIXED + 1;
	}

	mode_ = (Camera::MODE)intMode;
}

void Camera::SetNearFar(float c_near, float c_far)
{
	nearFar_ = { c_near, c_far };
	SetCameraNearFar(nearFar_.first, nearFar_.second);
}

bool Camera::IsInCameraBounds(Position3 pos)
{
	return MathUtil::Within(pos.x, 0.0f, Application::RESOLUTION.x) &&
		MathUtil::Within(pos.y, 0.0f, Application::RESOLUTION.y) &&
		MathUtil::Within(pos.z, 0.0f, 1.0f);
}

void Camera::StartShake(float intensity, float duration)
{
	shakeIntensity_ = intensity;
	shakeDuration_ = duration;
	shakeTimer_ = duration;
}

void Camera::UpdateDxLibCamera()
{
	// SetDrawScreen関数を使用した際にリセットされる各設定もここに記述する
	// ConvWorldPosToScreenPos関数などを使用する場合には、その前に必ずこの関数を呼び出すこと！


	/// カメラ
	// 遠近法カメラ(FOV)を設定する
	SetupCamera_Perspective((CAMERA_FOV + speedFOV_) / zoomRatio_);
	// カメラのNearとFarを設定する
	SetCameraNearFar(nearFar_.first, nearFar_.second);


	/// 深度バッファ
	// Zバッファを有効にする
	SetUseZBuffer3D(TRUE);
	// Zバッファへの書き込みを有効にする
	SetWriteZBuffer3D(TRUE);
	// バックカリングを有効にする
	SetUseBackCulling(DX_CULLING_LEFT);


	/// ライト
	// ライトの設定
#if false
	SetUseLighting(TRUE);
#else
	SetUsePixelLighting(TRUE);
#endif
	// 標準ライトを使用するかどうか
	SetLightEnable(TRUE);
	// 正面から斜め下に向かったライト
	ChangeLightTypeDir(Vec3ToVEC(LIGHT_DIRECTION));
	// やや暗い色にする
	SetLightDifColor(COLOR_F(0.3f, 0.3f, 0.3f));

	if (followTarget_)
	{
		auto vec = LookRotation((targetPos_ - followTarget_->position).Normalized()) * Vector3(0, 0, 1);
		// スポットライトの位置
		SetLightPositionHandle(cameraLightId_,
			VAdd(MV1GetFramePosition(followTarget_->modelId, 6), Vec3ToVEC(
				(targetPos_ - followTarget_->position).Normalized() * -9.0f)));
		// スポットライトの方向
		SetLightDirectionHandle(cameraLightId_, Vec3ToVEC(vec));
	}

	/// フォグ
	// フォグを有効化
	SetFogEnable(TRUE);
	// フォグの色を指定
	SetFogColor(FOG_COLOR[0], FOG_COLOR[1], FOG_COLOR[2]);
	// フォグの始点と終点を指定
	SetFogStartEnd(FOG_START_RANGE, FOG_END_RANGE);
}

void Camera::UpdateFixed()
{
	Quaternion qRot = AngleAxis(Vector3(0, 1, 0), angles_.y) * AngleAxis(Vector3(1, 0, 0), angles_.x);

	targetPos_ = FIXED_TARGET_POS;

	pos_ = (qRot * FIXED_CAMERA_LOCAL_POS);
}

void Camera::UpdateFollowTP()
{
	// フォロー先が無いやん！となったら一時固定カメラで
	if (followTarget_ == nullptr)
	{
		UpdateFixed();
		return;
	}

	Quaternion qRot = CameraQuaternion();

	auto fPos = followTarget_->position;

	targetPos_ = fPos + qRot * Position3(posLocalX_, FOLLOW_TP_LOCAL_POS_Y, FOLLOW_TP_LOCAL_TARGET_POS_Z);

	pos_ = fPos + qRot * Position3(posLocalX_, FOLLOW_TP_LOCAL_POS_Y, FOLLOW_TP_LOCAL_CAMERA_POS_Z);

	pos_ = fPos + qRot *
		Position3(
			posLocalX_ * 0.1f + posLocalX_ * 0.9f / zoomRatio_,
			FOLLOW_TP_LOCAL_POS_Y,
			FOLLOW_TP_LOCAL_CAMERA_POS_Z);
}

void Camera::UpdateFollowFP()
{
	// フォロー先が無いやん！となったら一時固定カメラで
	if (followTarget_ == nullptr)
	{
		UpdateFixed();
		return;
	}

	Quaternion qRot = CameraQuaternion();

	auto fNeckPos = MV1GetFramePosition(followTarget_->modelId, 6);
	auto fNeckMatrix = MV1GetFrameLocalWorldMatrix(followTarget_->modelId, 6);
	auto fPos = VECToVec3(VAdd(fNeckPos, VTransformSR(Vec3ToVEC(HEAD_LOCAL_POS), fNeckMatrix)));

	targetPos_ = fPos + qRot * Position3(0, 0, 500);

	pos_ = Lerp(fPos, sightPosFP_, zoomLerpRatio_);
}

void Camera::UpdateAngles()
{
	auto& ins = InputManager::GetInstance();
	const float dt = SceneManager::GetInstance().GetDeltaTime();

	Vector2 mVec;
	if (mouseCamControl_)
	{
		mVec = ins.GetMouseMoveLength() * ins.GetMouseSensitivity() * dt;
	}

	const float stickSensitivity = ins.GetStickMult(1) / float(Gamepad::DINPUT_STICK_MAX) * dt;
	Vector2 pVec;
	if (ins.GetMousePointerMode() != InputManager::MOUSE_POINTER::PADCTRL)
	{
		pVec.y -= ins.CheckNowMap(1, InputManager::TAGS::VIEW_UP);
		pVec.y += ins.CheckNowMap(1, InputManager::TAGS::VIEW_DOWN);
		pVec.x -= ins.CheckNowMap(1, InputManager::TAGS::VIEW_LEFT);
		pVec.x += ins.CheckNowMap(1, InputManager::TAGS::VIEW_RIGHT);
		pVec *= stickSensitivity;

		float pLen = pVec.Length();
		pVec.Normalize();
		pVec *= pLen;
	}

	angles_.x += (pVec.y + mVec.y) / zoomRatio_;
	angles_.y += (pVec.x + mVec.x) / zoomRatio_;

	auto recovDiff = Lerp(Vector3(), recovery_, 4.0f * dt);
	angles_ -= recovDiff;
	recovery_ -= recovDiff;

	auto kickDiff = Lerp(Vector3(), kickPower_, 20.0f * dt);
	kickPower_ -= kickDiff;
	recovery_ += Vector3(kickDiff.x * 0.7f, kickDiff.y * 0.7f, kickDiff.z);
	angles_ += kickDiff;

	angles_ = CameraAngleClamp(angles_);
}

void Camera::CollisionStage()
{
	Quaternion qRot = CameraQuaternion();

	auto fNeckPos = MV1GetFramePosition(followTarget_->modelId, 6);
	auto fNeckMatrix = MV1GetFrameLocalWorldMatrix(followTarget_->modelId, 6);
	auto fPos = VECToVec3(VAdd(fNeckPos, VTransformSR(Vec3ToVEC(HEAD_LOCAL_POS), fNeckMatrix)));

	for (const auto& c : awayColliders_)
	{
		auto& dat = c.lock()->GetColliderData();

		if (dat.type != Collider3D::TYPE::STAGE || dat.modelId == -1) continue;

		// 線分コライダ(追従対象の頭？～目標点)
		std::pair<Vector3, Vector3> lineCol = { fPos, pos_ };

		// 線分コライダに最も距離が近いポリゴンから、各種衝突情報を入手
		auto hitPoly = c.lock()->GetNearestHitPolyLine(
			lineCol.first,
			lineCol.second);

		// ここからは地形に当たってなきゃ意味が無い
		if (!hitPoly.HitFlag) continue;

		// ローカル座標の逆向きに少し押す
		auto pushBack =
			Vector3(-posLocalX_, 0, -FOLLOW_TP_LOCAL_CAMERA_POS_Z).Normalized() * 0.5f;

		// ヒットしたポリゴンの法線方向に押す
		auto norm = VECToVec3(hitPoly.Normal).Normalized() * 3.0f;

		// 上記のベクトルを足して新しい座標とする
		Vector3 newPos = VECToVec3(hitPoly.HitPosition) + qRot * pushBack + norm;
		// 本来の座標と新しい座標の差から、目標点を補正する
		Vector3 targetPosAdjust = newPos - pos_;

		pos_ = newPos;
		targetPos_ += targetPosAdjust;
	}
}

void Camera::CollisionPlayer()
{
	for (const auto& c : awayColliders_)
	{
		auto& dat = c.lock()->GetColliderData();

		if (dat.type != Collider3D::TYPE::PLAYER || dat.modelId == -1) continue;

		if (mode_ != MODE::FOLLOW_TP)
		{
			MV1SetOpacityRate(dat.modelId, 1.0f);
			return;
		}

		auto hit = MV1CollCheck_Line(
			dat.modelId, -1,
			Vec3ToVEC(pos_),
			Vec3ToVEC(targetPos_)
		);

		if (hit.HitFlag)
		{
			MV1SetOpacityRate(dat.modelId, 0.25f);
		}
		else if (MV1GetOpacityRate(dat.modelId) < 1.0f)
		{
			MV1SetOpacityRate(dat.modelId, 1.0f);
		}
	}
}

void Camera::ShakeScreen(Vector3& cam_pos, Vector3& tgt_pos) const
{
	// スクリーンシェイクの適用 (減衰付きランダムオフセット)
	if (shakeTimer_ > 0.0f)
	{
		// 残り時間に応じた減衰率 (1.0 -> 0.0)
		float power = shakeTimer_ / shakeDuration_;
		float currentIntensity = shakeIntensity_ * power;

		// X, Y, Z にランダムな揺れを加算
		Vector3 offset = {
			(GetRand(100) / 50.0f - 1.0f) * currentIntensity,
			(GetRand(100) / 50.0f - 1.0f) * currentIntensity,
			(GetRand(100) / 50.0f - 1.0f) * currentIntensity
		};

		cam_pos += offset;
		tgt_pos += offset;
	}
}

Vector3 Camera::CameraAngleClamp(const Vector3& v) const
{
	Vector3 ret = v;
	ret.x = MathUtil::Clamp(v.x, UP_ANGLE_LIMIT, DOWN_ANGLE_LIMIT);
	ret.y = MathUtil::RadIn2PI(v.y);
	return ret;
}

Quaternion Camera::CameraQuaternion() const
{
    return Quaternion().EulerZXY(angles_);
	//return AngleAxis(Vector3(0, 1, 0), angles_.y) * AngleAxis(Vector3(1, 0, 0), angles_.x) * AngleAxis(Vector3(0, 0, 1), angles_.z);
}
