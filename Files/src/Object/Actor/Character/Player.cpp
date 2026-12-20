#include <DxLib.h>
#include "../../../Application.h"
#include "../../../Common/DxLibUtil.h"
#include "../../../Manager/InputManager.h"
#include "../../../Manager/ResourceManager.h"
#include "../../../Manager/SceneManager.h"
#include "Player.h"

Player::Player(int player_num)
	:
	PLAYER_NUM(player_num),
	INPUT_NUM(PLAYER_NUM + INPUT_INDEX_ADJUSTER),
	CharacterBase3D()
{
}

void Player::Draw()
{
	if (!isAlive_) return;

	inv_->Draw();

	if (scnMng_.GetCameraPtr().GetCameraMode() == Camera::MODE::FOLLOW_FP)
	{
		MV1SetMeshOpacityRate(transform_.modelId, 0, 0.0f);
	}
	else
	{
		MV1SetMeshOpacityRate(transform_.modelId, 0, 1.0f);
	}

	CharacterBase3D::Draw();
}

#ifdef _DEBUG
void Player::DrawUI()
{
	DrawLine3D(
		Vec3ToVEC(transform_.position + lineCollider_.first),
		Vec3ToVEC(transform_.position + lineCollider_.second),
		0xff8000u);

	const int POS_X = 1200;

	DrawFormatString(POS_X, 400, 0xffffffu, "Velocity: %.3f\n(X: %.3f, Z: %.3f)",
		velocity_.XZ().Length(), velocity_.x, velocity_.z);

	DrawFormatString(POS_X, 480, 0xffffffu, "Rotation: %.3f, %.3f, %.3f",
		transform_.rotation.x, transform_.rotation.y, transform_.rotation.z);
}
#endif

void Player::Release()
{
	inv_->Release();

	CharacterBase3D::Release();
}

#ifdef _DEBUG
void Player::CalcDamage(float num, bool ignore_shield, bool ignore_hp)
{
	if (godMode_) return;

	CharacterBase3D::CalcDamage(num, ignore_shield, ignore_hp);
}
#endif

float Player::GetInteract(INTERACT_TYPE type) const
{
	auto it = interact_.find(type);

	if (it == interact_.end()) return -1.0f;

	return (*it).second.ratio;
}

void Player::SetInteract(INTERACT_TYPE type, float time, const char* message)
{
	auto it = interact_.find(type);

	if (it != interact_.end()) return;

	interact_[type] = { 0.0f, time, message };
}

void Player::DeleteInteract(INTERACT_TYPE type)
{
	auto it = interact_.find(type);

	if (it == interact_.end()) return;

	interact_.erase(it);
}

void Player::InitParam()
{
	isAlive_ = true;
	
	invincible_ = 3.0f;

	stats_.hp = baseStats_.hp;
}

void Player::InitModel()
{
	auto i = static_cast<int>(ResourceManager::SRC::MODEL_PLAYER);

	transform_.modelId = resMng_.LoadModelDuplicate(
		ResourceManager::SRC(static_cast<ResourceManager::SRC>(i + PLAYER_NUM)));
	transform_.scale = PLAYER_SCALE;
	transform_.position = PLAYER_POSITION_INIT;
	transform_.localPosition = PLAYER_POSITION_LOCAL;
	transform_.rotation = PLAYER_ROTATION_INIT;
	transform_.localRotation.y = DX_PI_F;

	colliders_.emplace_back(
		std::make_shared<Collider3D>(
			Collider3D::TYPE::COLLIDER,
			Vector3(0, 24, 0),
			Vector3(0, 60, 0),
			8.0f));

	colliders_.emplace_back(
		std::make_shared<Collider3D>(
			Collider3D::TYPE::PLAYER,
			transform_.modelId));

	lineCollider_ = { Vector3(0, -4, 0), Vector3(0, 68, 0) };

	MV1SetMaterialEmiColor(transform_.modelId, 0, COLOR_F(0.2f, 0.2f, 0.2f, 1.0f));
}

void Player::InitAnim()
{
	animation_ = std::make_unique<AnimationController>(transform_.modelId);
	
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_IDLE, 0, 30.0f);
	
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_DOWN, 0, 30.0f,
		AnimationController::ARMS);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_DRAW_WEAPON, 0, 30.0f,
		AnimationController::ARMS);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_UN_DEATH, 0, 40.0f,
		AnimationController::MASTER);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_WALK_F, 0, 40.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_WALK_FL, 0, 30.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_WALK_FR, 0, 30.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_WALK_L, 0, 40.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_WALK_R, 0, 40.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_WALK_B, 0, 30.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_WALK_BL, 0, 30.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_WALK_BR, 0, 30.0f,
		AnimationController::FULL_BODY);

	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_RUN_UPPER, 0, 30.0f,
		AnimationController::ARMS);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_RUN_F, 0, 30.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_RUN_FL, 0, 30.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_RUN_FR, 0, 30.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_RUN_L, 0, 30.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_RUN_R, 0, 30.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_RUN_B, 0, 30.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_RUN_BL, 0, 30.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_RUN_BR, 0, 30.0f,
		AnimationController::FULL_BODY);

	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_HG_IDLE, 0, 30.0f,
		AnimationController::ARMS);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_HG_DOWN, 0, 30.0f,
		AnimationController::ARMS);

	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_JUMP, 0, 30.0f,
		AnimationController::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_PL_RF_RELOAD, 0, 30.0f,
		AnimationController::UPPER_BODY);

	animation_->Set(ResourceManager::SRC::ANIME_PL_RF_IDLE, 0);
}

void Player::InitOther()
{
	inv_ = std::make_unique<Inventory>(this);
}

void Player::Move()
{
	auto dt = scnMng_.GetDeltaTime();

	// 別名
	using tag = InputManager::TAGS;

	// ローカル定数
	const auto& INS = InputManager::GetInstance();
	const auto& CAMERA = scnMng_.GetCameraPtr();
	const auto& ITEM_DAT = inv_->GetData();

	// 移動方向
	moveDir_ = {};

	// 上移動の処理
	moveDir_.z += INS.CheckNowMap(INPUT_NUM, tag::MOVE_UP);
	// 下移動の処理
	moveDir_.z -= INS.CheckNowMap(INPUT_NUM, tag::MOVE_DOWN);
	// 左移動の処理
	moveDir_.x -= INS.CheckNowMap(INPUT_NUM, tag::MOVE_LEFT);
	// 右移動の処理
	moveDir_.x += INS.CheckNowMap(INPUT_NUM, tag::MOVE_RIGHT);

	// 入力強度を別で取っておく
	auto len = (std::min)(1.0f, moveDir_.Length() / Gamepad::DINPUT_STICK_MAX);

	// 先の処理のために正規化
	moveDir_.Normalize();

	// スプリント
	if (INS.CheckDownMap(INPUT_NUM, tag::SPRINT)) sprintFlag_ = !sprintFlag_;
	// ジャンプ
	if (INS.CheckDownMap(INPUT_NUM, tag::JUMP)) Jump();

	// スプリント姿勢の遷移
	auto sprintPowTrans = stats_.sprintTrans * ITEM_DAT.sprintTrans * dt;
	if (sprintFlag_ && moveDir_.XZ().LengthSquare())
	{
		sprintStance_ += sprintPowTrans;
	}
	else
	{
		sprintStance_ -= sprintPowTrans;
		sprintFlag_ = false;
	}
	sprintStance_ = MathUtil::Saturate(sprintStance_);

	Vector3 moveSpeed;
	float dotRate = 0.0f;

	// 移動入力あり
	if (moveDir_.XZ().LengthSquare() > 0.0f)
	{
		// カメラのY軸回転を取った四元数を用意
		Quaternion quaMat = AngleAxis(Vector3(0, 1, 0), CAMERA.GetAngles().y);

		// 移動方向をカメラの向きに合わせて回転
		moveSpeed = (quaMat * moveDir_) * len * stats_.accel * dt;

		// 移動方向と速度の内積を計算して、減速率を調整
		dotRate = (Dot(moveSpeed.XZ().Normalized(), velocity_.XZ().Normalized()) + 1.0f) * 0.5f;
	}

	// 自身の足元～カメラの向き先
	auto toTarget = scnMng_.GetCameraPtr().GetTargetPosition() - transform_.position;

	// 移動方向とカメラ方向で内積を取る
	const auto DOT = Dot(
		Vector2(moveSpeed.x, moveSpeed.z).Normalized(),
		Vector2(toTarget.x, toTarget.z).Normalized());

	// 移動方向による移動速度倍率
	const auto DIR_MOVE_MULT = 1.0f - 0.1f + DOT * 0.1f;
	// スプリント姿勢による移動速度倍率
	const auto SPRINT_MULT = 1.0f + sprintStance_ * (stats_.sprint - 1.0f);
	// 移動速度上限
	auto maxSpd_ = stats_.movement * DIR_MOVE_MULT * SPRINT_MULT * dt * ITEM_DAT.movement;

#ifdef _DEBUG
	const float GOD_SPEED = (godMode_ ? 1.334f : 1.0f);
	moveSpeed *= GOD_SPEED;
	maxSpd_ *= GOD_SPEED;
#endif

	// 移動方向に応じて緩やかに減速、多少滑る
	float decaySpeed = MathUtil::Lerp(
		std::exp(-stats_.deccel * (0.0033f / dt)), 1.0f, std::pow(dotRate, 1.2f));
	velocity_.x *= decaySpeed;
	velocity_.z *= decaySpeed;

	// 移動速度を加算、ただし移動速度上限に接触している場合は無効
	if (moveDir_.XZ().LengthSquare() > 0.0f &&
		velocity_.XZ().Length() < maxSpd_)
	{
		velocity_.x += moveSpeed.x;
		velocity_.z += moveSpeed.z;
	}
	// 移動速度上限超過時の補正
	else if (velocity_.XZ().Length() > maxSpd_)
	{
		auto maxLen = velocity_.XZ().Length();
		auto mul = (std::min)(maxSpd_ / maxLen, 1.0f);
		velocity_.x *= mul;
		velocity_.z *= mul;
	}

	auto fov = scnMng_.GetCameraPtr().GetSpeedFOV();
	scnMng_.GetCameraPtr().SetSpeedFOV(
		MathUtil::Lerp(fov, velocity_.XZ().Length() / dt, 4.0f * dt));

	// 本移動
	transform_.position += velocity_;

	// マップから落下した場合
	if (!MathUtil::Within(transform_.position.y, -1000.0f, 1000.0f))
	{
#ifdef _DEBUG
		transform_.position.y = 150.0f;
#else
		hp_ = 0.0f; // リリース版だと即死なので注意
#endif
	}
}

void Player::AfterMove()
{
	auto dt = scnMng_.GetDeltaTime();
	auto& ins = InputManager::GetInstance();
	using tag = InputManager::TAGS;

	if (stop_ || !ins.CheckNowMap(INPUT_NUM, tag::INTERACT))
	{
		for (auto& [ty, i] : interact_)
			i.ratio = 0.0f;

		return;
	}
	else
	{
		for (auto& [ty, i] : interact_)
		{
			i.ratio += dt / i.time;

			if (i.ratio >= 1.0f)
			{
				i.ratio = 1.0f;
			}
		}
	}
}

void Player::AnimationSwitch()
{
	auto& ins = InputManager::GetInstance();
	using tag = InputManager::TAGS;

	if (GetHP() <= 0.0f)
	{
		animation_->Play(ResourceManager::SRC::ANIME_UN_DEATH, 0, false, 1.0f, 1.0f, false);

		if (!animation_->IsPlaying(ResourceManager::SRC::ANIME_UN_DEATH, 0)) isAlive_ = false;

		return;
	}

	if (inv_->IsDrawing())
	{
		float animLen = inv_->GetData().drawTime;
		float power = MathUtil::Lerp(0.6f, 0.3f, sprintStance_);
		animation_->PlayInSeconds(ResourceManager::SRC::ANIME_PL_DRAW_WEAPON, 0, animLen, power);
	}
	else if (inv_->GetReloadProg())
	{
		float animLen = inv_->GetData().reloadTime;
		animation_->PlayInSeconds(ResourceManager::SRC::ANIME_PL_RF_RELOAD, 0, animLen);
	}
	else
	{
		animation_->ForceStop(ResourceManager::SRC::ANIME_PL_RF_RELOAD, 0);
	}

	Vector3 dirs[] =
	{
		Vector3(0, 0, 1),
		Vector3(-1, 0, 1),
		Vector3(1, 0, 1),
		Vector3(-1, 0, 0),
		Vector3(1, 0, 0),
		Vector3(0, 0, -1),
		Vector3(-1, 0, -1),
		Vector3(1, 0, -1)
	};

	auto srcW = int(ResourceManager::SRC::ANIME_PL_RF_WALK_F);
	auto srcR = int(ResourceManager::SRC::ANIME_PL_RF_RUN_F);

	auto pistol = inv_->GetData().oneHanded;
	if (pistol && !inv_->GetReloadProg())
	{
		animation_->Play(ResourceManager::SRC::ANIME_PL_HG_IDLE, 0);
	}
	else
	{
		animation_->Stop(ResourceManager::SRC::ANIME_PL_HG_IDLE, 0);
	}

	if (isLanding_)
	{
		animation_->Stop(ResourceManager::SRC::ANIME_PL_RF_JUMP, 0);

		auto speed = velocity_.Length() / scnMng_.GetDeltaTime() / baseStats_.movement;

		const float DOT_RATE = 0.75f;

		if (sprintStance_)
		{
			if (inv_->GetData().category != 1 ||
				inv_->IsDrawing() || inv_->GetReloadProg())
			{
				animation_->Play(ResourceManager::SRC::ANIME_PL_RF_DOWN, 0, true, 0.32f * sprintStance_);
			}
			else
			{
				animation_->Stop(ResourceManager::SRC::ANIME_PL_RF_DOWN, 0);
			}

			for (auto i = 0; i <= 7; ++i)
			{
				float dot = (Dot(moveDir_, dirs[i].Normalized()) - DOT_RATE) / (1.0f - DOT_RATE);

				if (dot >= 0.0f)
					animation_->Play(ResourceManager::SRC(srcR + i), 0, true, dot, dot * speed / baseStats_.sprint);
				else
					animation_->Stop(ResourceManager::SRC(srcR + i), 0);

				animation_->Stop(ResourceManager::SRC(srcW + i), 0);
			}
		}
		else
		{
			for (auto i = 0; i <= 7; ++i)
			{
				animation_->Stop(ResourceManager::SRC::ANIME_PL_RF_DOWN, 0);

				float dot = (Dot(moveDir_, dirs[i].Normalized()) - DOT_RATE) / (1.0f - DOT_RATE);

				if (dot >= 0.0f)
					animation_->Play(ResourceManager::SRC(srcW + i), 0, true, dot, dot * speed);
				else
					animation_->Stop(ResourceManager::SRC(srcW + i), 0);

				animation_->Stop(ResourceManager::SRC(srcR + i), 0);
			}
		}
	}
	else
	{
		animation_->Play(ResourceManager::SRC::ANIME_PL_RF_JUMP, 0, false, 1.0f, 1.0f, false);

		for (auto i = 0; i <= 7; ++i)
		{
			animation_->Stop(ResourceManager::SRC(srcW + i), 0);
			animation_->Stop(ResourceManager::SRC(srcR + i), 0);
		}
	}

	return;
}

void Player::LateProc()
{
	if (!isAlive_) return;

	inv_->Update();

	if (inv_->IsActed()) sprintFlag_ = false;
}

void Player::TurnVisual()
{
	if (GetHP() > 0.0f)
	{
		// キャラクターから注視点へのベクトル
		auto toTarget = scnMng_.GetCameraPtr().GetTargetPosition() - transform_.position;
		// ここでY軸要素を除去しないと回転が不均一になる
		toTarget.y = 0.0f;

		// 正面をカメラの向きに同期
		transform_.rotation.y = LookRotation(toTarget).ToEuler().y;

		// 徐々に体を折り曲げる
		int frameCnt = _countof(ROTATABLE_FRAME_INDEX);

		float visualAngleX = -scnMng_.GetCameraPtr().GetAngles().x;

		Quaternion qRot = Quaternion().Euler(
			visualAngleX * 0.8f / frameCnt,
			0,
			visualAngleX * 0.64f / frameCnt);

		// ここにフレーム本来の座標、回転、拡大率が入る
		MATRIX mat = MGetIdent();

		for (const int& idx : ROTATABLE_FRAME_INDEX)
		{
			MV1ResetFrameUserLocalMatrix(transform_.modelId, idx);
			mat = MV1GetFrameLocalMatrix(transform_.modelId, idx);
			MV1SetFrameUserLocalMatrix(transform_.modelId, idx, MMult(mat, Mat4x4ToMAT(qRot.ToMatrix())));
		}

		transform_.Update();
	}
}
