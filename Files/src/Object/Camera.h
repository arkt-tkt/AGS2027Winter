#pragma once
#include <vector>
#include "../Common/Geometry.h"
#include "../Common/MathUtil.h"

class Collider3D;
class Transform3D;

class Camera
{
public:
	static constexpr float CAMERA_NEAR_RANGE = 1.0f;
	static constexpr float CAMERA_FAR_RANGE = 2000.0f;

	static constexpr Vector3 LIGHT_DIRECTION = { 0.0f, -1.0f, -0.2f };

	enum class MODE
	{
		NONE,
		FIXED,
		FOLLOW_FP,
		FOLLOW_TP,
		END
	};

	Camera();
	~Camera();

	void Reset();

	void Update();

	// カメラおよび3D機能のセットアップ(SetDrawScreen関数使用後は呼び出し必須)
	void BeforeDraw();

#ifdef _DEBUG
	void DebugDraw(); // デバッグ用
#endif

	// カメラの回転を計算して適用
	void CalcCameraRotation();

	void AddAwayCollider(std::weak_ptr<Collider3D> col);
	void AddAwayColliders(std::vector<std::shared_ptr<Collider3D>> cols);
	void ResetAwayColliders();

	void Kick(Vector3 vec) { kickPower_ += vec; }

	// 追跡するTransformを指定
	void SetFollowTransform(const Transform3D* = nullptr);
	// MODE::FOLLOW_FP用
	void SetSightPosFP(const Vector3& pos);
	// MODEを変更
	void ChangeCameraMode(MODE mode);
	// MODE::FOLLOW_xxを切り替え
	void SwitchFollowMode();
	// MODE::FOLLOW_xxのカメラ座標X軸を反転
	void SwitchCameraSide() { isReverseX_ = !isReverseX_; }

	const std::pair<float, float> GetZoom() const {
		return { zoomRatio_, zoomLerpRatio_ }; }
	void GetZoom(float& mult, float& lerp) const {
		mult = zoomRatio_; lerp = zoomLerpRatio_; }
	void SetZoom(float mult = 1.0f, float lerp = 0.0f) {
		zoomRatio_ = mult; zoomLerpRatio_ = lerp; }

	void SetNearFar(float c_near = CAMERA_NEAR_RANGE, float c_far = CAMERA_FAR_RANGE);
	// 移動速度による追加FOV値を得る
	float GetSpeedFOV() const { return speedFOV_ / SPEED_FOV_MULT; }
	// 移動速度による追加FOV値を与える
	void SetSpeedFOV(float speed) { speedFOV_ = speed * SPEED_FOV_MULT; }
	
	// カメラ領域内に座標点が存在するかどうかを判定
	bool IsInCameraBounds(Position3 pos);

	const Vector3& GetPosition() const { return pos_; }
	const Vector3& GetTargetPosition() const { return targetPos_; }
	Vector3 GetTargetVector() const { return (targetPos_ - pos_).Normalized(); }
	const Vector3& GetAngles() const { return angles_; }
	Vector3 GetUpVector() const { return CameraQuaternion() * Vector3(0, 1, 0); }
	const MODE& GetCameraMode() const { return mode_; }

	void StartShake(float intensity, float duration);

private:
	static constexpr float FOG_START_RANGE = 1333.0f;
	static constexpr float FOG_END_RANGE = 2000.0f;
	static constexpr int FOG_COLOR[3] = { 0x08, 0x00, 0x10 };

	static constexpr float CAMERA_FOV = 70.0f * MathUtil::PI_F / 180.0f;
	static constexpr float SPEED_FOV_MULT = 0.075f * MathUtil::PI_F / 180.0f;

	static constexpr Vector3 FIXED_TARGET_POS = { 0.0f, 0.0f, 0.0f };
	static constexpr Vector3 FIXED_CAMERA_LOCAL_POS = { 0.0f, 0.0f, -320.0f };
	static constexpr Vector3 FIXED_CAMERA_ANGLES = { 0.0f, 0.0f, 0.0f };
	static constexpr Vector3 INIT_ANGLES = { 0.0f, MathUtil::PI_F, 0.0f };
	static constexpr Vector3 HEAD_LOCAL_POS = { 7, 12, -9 };

	static constexpr float FOLLOW_TP_LOCAL_POS_X_TRANS_RATE = 0.12f;
	static constexpr float FOLLOW_TP_LOCAL_POS_X = 35.0f;
	static constexpr float FOLLOW_TP_LOCAL_POS_Y = 60.0f;

	static constexpr float FOLLOW_TP_LOCAL_TARGET_POS_Z = 500.0f;
	static constexpr float FOLLOW_TP_LOCAL_CAMERA_POS_Z = -100.0f;

	static constexpr float MOUSE_SENSITIVITY_INIT = 0.1f;

	static constexpr float UP_ANGLE_LIMIT = -64.0f * MathUtil::PI_F / 180.0f;
	static constexpr float DOWN_ANGLE_LIMIT = 64.0f * MathUtil::PI_F / 180.0f;

	const Transform3D* followTarget_;

	std::vector<std::weak_ptr<Collider3D>> awayColliders_;

	MODE mode_;

	int cameraLightId_ = -1;

	Vector3 pos_;
	Vector3 prevPos_;
	Vector3 sightPosFP_;

	Vector3 targetPos_;
	Vector3 prevTargetPos_;
	
	Vector3 angles_; // ラジアン度
	Vector3 prevAngles_; // ラジアン度

	Vector3 kickPower_;
	Vector3 recovery_;

	float shakeTimer_ = 0.0f;
	float shakeDuration_ = 0.0f;
	float shakeIntensity_ = 0.0f;

	std::pair<float, float> nearFar_ = { CAMERA_NEAR_RANGE, CAMERA_FAR_RANGE };
	float speedFOV_ = 0.0f;

	bool isReverseX_ = false;
	float posLocalX_ = FOLLOW_TP_LOCAL_POS_X;

	float zoomRatio_ = 1.0f;
	float zoomLerpRatio_ = 0.0f;

	bool mouseCamControl_;
	float mouseSensitivity_ = MOUSE_SENSITIVITY_INIT;

	void UpdateDxLibCamera();

	void UpdateFixed();
	void UpdateFollowTP();
	void UpdateFollowFP();

	void UpdateAngles();

	void CollisionStage();
	void CollisionPlayer();

	void ShakeScreen(Vector3& cam_pos, Vector3& tgt_pos) const;

	Vector3 CameraAngleClamp(const Vector3&) const;
	Quaternion CameraQuaternion() const;

};
