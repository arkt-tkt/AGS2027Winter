#include <EffekseerForDXLib.h>
#include "../../../Common/DxLibUtil.h"
#include "../../../Common/MathUtil.h"
#include "../../../Manager/AudioManager.h"
#include "../../../Manager/EnemyManager.h"
#include "../../../Manager/ProjectileManager.h"
#include "../../../Manager/SceneManager.h"
#include "../../../Utility/RNG.h"
#include "../../../Application.h"
#include "../Character/CharacterBase3D.h"
#include "../Projectile/Projectile.h"
#include "ItemBase.h"

void ItemBase::Update()
{
	isActed_ = false;

	if (parent_.GetHP() <= 0.0f) return;

	auto dt = SceneManager::GetInstance().GetDeltaTime();

	if (drawTimer_ > 0.0f)
	{
		drawTimer_ -= dt;

		if (drawTimer_ <= 0.0f)
		{
			drawTimer_ = 0.0f;

			AudioManager::GetInstance().Play(ResourceManager::SRC::SE_DRAW_END);
		}

		return;
	}

	if (shotTimer_ > 0.0f)
	{
		auto tmp = shotTimer_ - dt;

		if (baseData_.type == 0 && tmp < 0.9f && shotTimer_ > 0.9f)
		{
			AudioManager::GetInstance().Play(ResourceManager::SRC::SE_BOLT_ACTION);
		}

		shotTimer_ = tmp;
	}

	if (fireCount_ > 0 && fireCount_ < fireCountTarget_)
	{
		Main(-1, InputManager::TAGS::NONE);

		if (fireCount_ >= fireCountTarget_)
		{
			fireCount_ = fireCountTarget_ = -1;
		}
	}

	if (reloadProg_)
	{
		reloadProg_ -= dt;

		if (reloadProg_ <= 0.0f)
		{
			reloadProg_ = 0.0f;

			int ammo = ammoReserve_ < baseData_.clipSize ?
				ammoReserve_ : baseData_.clipSize;

			int maxClip = baseData_.chambering ?
				baseData_.clipSize + baseData_.chambering : baseData_.clipSize;

			int resSub = (std::min)(maxClip - ammoClip_, baseData_.clipSize);

			ammoReserve_ = (std::max)(ammoReserve_ - resSub, 0);

			ammoClip_ = (std::min)(ammoClip_ + ammo, maxClip);
		}

		auto& cat = baseData_.category;
		bool flag = cat == 3 || cat == 4;
		ActUpdate(flag);
	}

	Collision();
}

void ItemBase::LateUpdate()
{
	// 座標
	auto lPos = VScale(Vec3ToVEC(HAND_OFFSET), 0.4f);
	auto oPos = MV1GetFramePosition(parent_.GetTransform().modelId, 35);
	auto lwMat = MV1GetFrameLocalWorldMatrix(parent_.GetTransform().modelId, 35);
	auto pos = VTransformSR(lPos, lwMat);
	transform_.position = VECToVec3(VAdd(oPos, pos));

	for (auto it = muzzleFlash_.begin(); it != muzzleFlash_.end(); )
	{
		if (IsEffekseer3DEffectPlaying(*it) == -1)
		{
			it = muzzleFlash_.erase(it);
			continue;
		}

		SetPosPlayingEffekseer3DEffect(*it,
			muzzlePos_.x, muzzlePos_.y, muzzlePos_.z);

		++it;
	}

	TurnVisual();

	muzzlePos_ = transform_.position + Quaternion().Euler(transform_.rotation) * baseData_.muzzle;
	muzzleFrontPos_ = muzzlePos_ + Quaternion().Euler(transform_.rotation) * Vector3(0, 0, 1);
	sightPos_ = transform_.position + Quaternion().Euler(transform_.rotation) * baseData_.sight;

	transform_.Update();
}

void ItemBase::Draw()
{
	if (transform_.modelId == -1) return;

	transform_.Draw();

#ifdef _DEBUG
	// 銃口
	auto muzzlePos = transform_.position + Quaternion().Euler(transform_.rotation) * baseData_.muzzle;
	DrawSphere3D(Vec3ToVEC(muzzlePos), 0.5f, 8, 0xff00ffu, 0xffffffu, FALSE);
	DrawSphere3D(Vec3ToVEC(muzzlePos), 5.0f, 4, 0xff00ffu, 0xffffffu, FALSE);

	// 射線
	DrawLine3D(Vec3ToVEC(muzzlePos), Vec3ToVEC(scnMng_.GetCameraPtr().GetTargetPosition()), 0xff00ffu);

	// オフセット位置
	auto lPos = VScale(Vec3ToVEC(HAND_OFFSET), 0.4f);
	auto oPos = MV1GetFramePosition(parent_.GetTransform().modelId, 35);
	auto lwMat = MV1GetFrameLocalWorldMatrix(parent_.GetTransform().modelId, 35);

	auto pos = VTransformSR(lPos, lwMat);
	auto vx = VTransformSR(VAdd(lPos, VECTOR(60, 0, 0)), lwMat);
	auto vy = VTransformSR(VAdd(lPos, VECTOR(0, 60, 0)), lwMat);
	auto vz = VTransformSR(VAdd(lPos, VECTOR(0, 0, 60)), lwMat);

	DrawLine3D(VAdd(oPos, pos), VAdd(oPos, vx), 0xff0000u);
	DrawLine3D(VAdd(oPos, pos), VAdd(oPos, vy), 0xff00u);
	DrawLine3D(VAdd(oPos, pos), VAdd(oPos, vz), 0xffu);
	DrawSphere3D(VAdd(oPos, pos), 1.5f, 8, 0xffff00u, 0xffffffu, TRUE);
#endif
}

void ItemBase::Main(int pad_num, InputManager::TAGS tag)
{
	const auto& ins = InputManager::GetInstance();

	bool ret = false;

	auto& cat = baseData_.category;
	bool shotReact = cat != 1;

	if (ins.CheckNowMap(pad_num, tag)) ret = shotReact;

	if (shotTimer_ > 0.0f || drawTimer_ > 0.0f) return;

	if (reloadProg_ || muzzleLock_)
	{
		fireCount_ = fireCountTarget_ = -1;

		return;
	}

	if (fireCount_ < fireCountTarget_)
	{
		ret = shotReact;

		if (pad_num != -1)
		{
			return;
		}
		else if (ammoClip_ == 0)
		{
			fireCount_ = fireCountTarget_ = -1;

			ActUpdate(ret);
			return;
		}

		++fireCount_;
	}
	else if (pad_num > 0)
	{
		int fireRound = baseData_.fireMode[firemode_];

		if (fireRound <= -1 && !ins.CheckNowMap(pad_num, tag) ||
			fireRound > 0 && !ins.CheckDownMap(pad_num, tag))
		{
			return;
		}

		ret = shotReact;

		if (ammoClip_ == 0)
		{
			fireCount_ = fireCountTarget_ = -1;

			if (ins.CheckDownMap(pad_num, tag))
			{
				AudioManager::GetInstance().Play(ResourceManager::SRC::SE_AMMO_OUT);
			}

			ActUpdate(ret);
			return;
		}

		fireCountTarget_ = fireRound;
		fireCount_ = fireRound > 0 ? 1 : -1;
	}
	else
	{
		ActUpdate(ret);
		return;
	}

	// 弾-1
	--ammoClip_;

	// 発射クールタイム
	shotTimer_ += _FireRate();

	// 発射
	switch (baseData_.type)
	{
	case 0:
		_Shoot();
		break;
	default:
		parent_.GainStatEffect(baseData_.script);
		break;
	}

	if (baseData_.soundEffect != -1)
	{
		AudioManager::GetInstance().Play(static_cast<ResourceManager::SRC>(
			static_cast<int>(ResourceManager::SRC::SE_USE_RF) + baseData_.soundEffect));
	}

	ActUpdate(ret);
}

void ItemBase::Sub(int pad_num, InputManager::TAGS tag)
{
	auto ret = false;
	float mult, lerp;
	scnMng_.GetCameraPtr().GetZoom(mult, lerp);
	auto dt = scnMng_.GetDeltaTime();

	auto lerpPerSec = 1.0f / baseData_.aimDown;
	auto zoomPerSec = (baseData_.zoom - 1.0f) / baseData_.aimDown;

	// ADS処理
	if (baseData_.type == 0 && !reloadProg_ && drawTimer_ <= 0.0f &&
		InputManager::GetInstance().CheckNowMap(pad_num, tag))
	{
		if (!parent_.GetSprintPower())
		{
			lerp = (std::min)(lerp + lerpPerSec * dt, 1.0f);
		}
		ret = true;
	}
	else
	{
		lerp = (std::max)(lerp - lerpPerSec * dt, 0.0f);
	}

	auto targetZoom = MathUtil::Lerp(1.0f, baseData_.zoom, lerp);

	if (mult > targetZoom)
	{
		mult = (std::max)(mult - zoomPerSec * 2.0f * dt, targetZoom);
	}
	else if (mult < targetZoom)
	{
		mult = (std::min)(mult + zoomPerSec * 2.0f * dt, targetZoom);
	}

	scnMng_.GetCameraPtr().SetZoom(mult, lerp);

	ActUpdate(ret);
}

void ItemBase::Alt()
{
}

void ItemBase::Reload(int pad_num, InputManager::TAGS tag)
{
	if (drawTimer_ > 0.0f) return;

	if (InputManager::GetInstance().CheckNowMap(pad_num, tag))
	{
		if (ammoClip_ >= baseData_.clipSize + baseData_.chambering ||
			ammoReserve_ == 0) return;

		if (!reloadProg_)
		{
			reloadProg_ = baseData_.reloadTime;
		}
	}
}

void ItemBase::CycleFiremode()
{
	if (fireCount_ < fireCountTarget_ ||
		shotTimer_ > 0.0f) return;

	firemode_ = (firemode_ + 1) % (unsigned int)baseData_.fireMode.size();

	_SetFiremodeLabel();

	AudioManager::GetInstance().Play(ResourceManager::SRC::SE_SWITCH_FIREMODE);
}

void ItemBase::Refill()
{
	if (baseData_.type == 0)
	{
		ammoReserve_ = baseData_.reserve;
	}
	else
	{
		ammoClip_ = baseData_.clipSize;
	}
}

void ItemBase::Switch()
{
	for (auto it = muzzleFlash_.begin(); it != muzzleFlash_.end(); ++it)
	{
		StopEffekseer3DEffect(*it);
	}

	muzzleFlash_.clear();

	shotTimer_ = 0.0f;
	reloadProg_ = 0.0f;
	drawTimer_ = baseData_.drawTime;
}

float ItemBase::GetReloadProg() const
{
	if (!reloadProg_)
	{
		return 0.0f;
	}
	else
	{
		return (baseData_.reloadTime - reloadProg_) / baseData_.reloadTime;
	}
}

void ItemBase::InitParam()
{
	ammoClip_ = baseData_.clipSize +
		baseData_.chambering;

	ammoReserve_ = baseData_.reserve;

	drawTimer_ = baseData_.drawTime;

	_SetFiremodeLabel();
}

void ItemBase::InitModel()
{
	transform_.modelId = resMng_.LoadModelDuplicate(
		static_cast<ResourceManager::SRC>(
			static_cast<int>(ResourceManager::SRC::MODEL_WEAP_AR_SG553) + baseData_.model));
	transform_.scale = baseData_.scale;
	transform_.position = 0.0f;
	transform_.localPosition = baseData_.offset;

	transform_.Update();
}

void ItemBase::Collision()
{
	muzzleLock_ = false;

	for (const auto& c : awayColliders_)
	{
		auto& dat = c.lock()->GetColliderData();

		if (dat.type != Collider3D::TYPE::STAGE || dat.modelId == -1) continue;

		// 銃口
		auto muzzlePos = transform_.position + Quaternion().Euler(transform_.rotation) * baseData_.muzzle;

		// 手
		auto lPos = VScale(Vec3ToVEC(HAND_OFFSET), 0.4f);
		auto oPos = MV1GetFramePosition(parent_.GetTransform().modelId, 35);
		auto lwMat = MV1GetFrameLocalWorldMatrix(parent_.GetTransform().modelId, 35);
		auto hPos = VAdd(oPos, VTransformSR(lPos, lwMat));

		auto hits = MV1CollCheck_Capsule(
			dat.modelId, -1,
			Vec3ToVEC(muzzlePos),
			hPos,
			2.0f);

		if (hits.HitNum)
		{
			muzzleLock_ = true;
		}

		// 検出した地面ポリゴン情報の後始末
		MV1CollResultPolyDimTerminate(hits);
	}
}

void ItemBase::TurnVisual()
{
	if (parent_.GetTransform().modelId == -1) return;

	using namespace DxLibUtil;

	// 一般的なmixamorigの35番は右手首
	auto lwMat = MV1GetFrameLocalWorldMatrix(parent_.GetTransform().modelId, 35);

	auto basePos = sightPos_;
	Vector3 forwardA;
	Vector3 forwardB;

	float ratio = parent_.GetSprintPower();
	if (baseData_.category == 1) ratio = 0.0f;
	if (IsDrawing() || GetReloadProg() || parent_.GetHP() <= 0.0f) ratio = 1.0f;

	{
		// ※行列はジンバルロックか何かを起こしてそうだったので、
		// 多少強引だがLookRotation関数で銃口の方向を向かせる
		auto vec = VECTOR(0, 1, 0);
		vec = VTransformSR(vec, lwMat);

		forwardA = (basePos + VECToVec3(vec) - basePos).Normalized();
		forwardA = AngleAxis(Vector3(0, 1, 0), 0.015 * MathUtil::PI) * forwardA;
	}

	{
		// 右手から注視点へのベクトルを取り、
		// その方向に銃口を向ける
		auto& lookPos = scnMng_.GetCameraPtr().GetTargetPosition();

		forwardB = (lookPos - basePos).Normalized();
	}

	Quaternion qRotA = LookRotation(forwardA, scnMng_.GetCameraPtr().GetUpVector());
	Quaternion qRotB = LookRotation(forwardB);
	transform_.rotation = LerpRad(qRotB.ToEuler(), qRotA.ToEuler(), ratio);
}

void ItemBase::ActUpdate(bool b)
{
	if (isActed_) return;
	isActed_ = b;
}

void ItemBase::_Shoot()
{
	// 乱数生成器の参照
	auto& rng = Application::GetInstance().GetRNGPointer();

	// 反動
	Vector3 recShake = {
		baseData_.recoilShake.x * rng.GetRandReal(-1.0f, 1.0f),
		baseData_.recoilShake.y * rng.GetRandReal(-1.0f, 1.0f),
		baseData_.recoilShake.z * rng.GetRandReal(-1.0f, 1.0f)
	};

	float zoom, lerp;
	scnMng_.GetCameraPtr().GetZoom(zoom, lerp);
	auto kMult = 1.0f - lerp * 0.35f;

	scnMng_.GetCameraPtr().Kick((baseData_.recoilKick + recShake) * kMult);

	Vector3 dirBase = !parent_.GetSprintPower() ?
		(scnMng_.GetCameraPtr().GetTargetPosition() - muzzlePos_).Normalized() : (muzzleFrontPos_ - muzzlePos_).Normalized();
	Vector3 dir;

	for (int i = 0; i < baseData_.shots; ++i)
	{
		// 基準となる方位を設定
		dir = dirBase;

		// ランダム角度
		float angleRand = rng.GetRandReal();
		// ランダム方位角
		float azimuthRand = rng.GetRandReal();

		// 最大拡散度
		float cosMaxAngle = std::cos(baseData_.dispersionRad);
		// ローカルZ軸の移動量
		float z = 1.0f - (1.0f - cosMaxAngle) * angleRand;

		// ねじれ角がゼロの時の、Z軸を除いた移動量
		float sinTheta = std::sqrt(1.0f - z * z);
		// ねじれ角()
		float phi = azimuthRand * MathUtil::PI_F * 2.0f;

		// sinThetaをcos/sinで処理し、ローカルX/Y軸の移動量を出す
		Vector3 localDir =
		{
			sinTheta * std::cos(phi),
			sinTheta * std::sin(phi),
			z
		};

		// 最後に、現在の向きへの回転を用いて補正
		dir = (LookRotation(dirBase) * localDir).Normalized();

		Projectile::Data dat;
		dat.parent = &parent_;
		dat.type = Collider3D::TYPE::PROJECTILE_PLAYER;
		dat.position = muzzlePos_;
		dat.velocity = dir * baseData_.velocity;
		dat.damage = baseData_.damage;
		dat.penetration = baseData_.penetration;

		if (ProjectileManager::GetInstance().CreateProjectile(dat))
		{
			muzzleFlash_.emplace_back(
				PlayEffekseer3DEffect(resMng_.Load(ResourceManager::SRC::EFFEKSEER_MUZZLE).handleId_));

			EnemyManager::GetInstance().TriggerSoundEvent(transform_.position, baseData_.loudness);
		}
		else
		{
			// これ以上空きが無いので、続行は無駄
			break;
		}
	}
}

void ItemBase::_SetFiremodeLabel()
{
	if (baseData_.fireMode[firemode_] == -1)
	{
		firemodeLabel_ = FIREMODE_LABEL_AUTO;
	}
	else if (baseData_.fireMode[firemode_] == -2)
	{
		firemodeLabel_ = FIREMODE_LABEL_AUTO_ALT;
	}
	else if (baseData_.fireMode[firemode_] == 1)
	{
		firemodeLabel_ = FIREMODE_LABEL_SEMI;
	}
	else
	{
		firemodeLabel_ = std::to_string(baseData_.fireMode[firemode_]) + FIREMODE_LABEL_BURST;
	}
}

float ItemBase::_FireRate()
{
	if (!MathUtil::Within(baseData_.fireMode[firemode_], -1, 1) &&
		baseData_.fireRate.size() == 2)
	{
		return baseData_.fireRate[1];
	}

	return baseData_.fireRate[0];
}
