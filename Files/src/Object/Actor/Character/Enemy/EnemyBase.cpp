#include "../../../../Algorithm/PathFind.h"
#include "../../../../Common/DxLibUtil.h"
#include "../../../../Common/MathUtil.h"
#include "../../../../Manager/AudioManager.h"
#include "../../../../Manager/EnemyManager.h"
#include "../../../../Manager/SceneManager.h"
#include "../../../../Utility/RNG.h"
#include "../../../../Application.h"
#include "../Player.h"
#include "EnemyBase.h"

EnemyBase::EnemyBase(EnemyManager* manager)
	:
	enmMng_(*manager)
{
	isAlive_ = false;
	stats_.hp = 0.0f;
}

void EnemyBase::Draw()
{
	if (!isAlive_) return;

#ifdef _DEBUG
	DrawLine3D(
		Vec3ToVEC(transform_.position + lineCollider_.first),
		Vec3ToVEC(transform_.position + lineCollider_.second),
		0xff8000u);

	auto vecZ = Quaternion().Euler(transform_.rotation) * Vector3(0, 0, 10);

	DrawLine3D(
		Vec3ToVEC(transform_.position),
		Vec3ToVEC(transform_.position + vecZ),
		0x0000ffu);
#endif

	if (Dot(transform_.position - scnMng_.GetCameraPtr().GetPosition(),
		scnMng_.GetCameraPtr().GetTargetVector()) < 0.0f) return;
	
	CharacterBase3D::Draw();
}

void EnemyBase::Release()
{
	pathData_.clear();

	CharacterBase3D::Release();
}

void EnemyBase::GetSoundPos(const Position3& pos)
{
	if ((pos - chasePos_).LengthSquare() >
		CHASE_UPDATE_SOUND_LEN_SPACE * CHASE_UPDATE_SOUND_LEN_SPACE)
	{
		chasePos_ = pos;
		
		auto look = LookRotation(chasePos_ - transform_.position) * Vector3(0, 0, 1);
		transform_.rotation.y = look.y;

		pathData_ = enmMng_.GetPathFindPtr().lock()->
			PathGetR(transform_.position, chasePos_, look);
	}
}

void EnemyBase::InitParam()
{
	isAlive_ = true;
	fullSpeedParallel_ = true;

	hp_ = baseStats_.hp;
}

void EnemyBase::InitModel()
{
	Position3 pos;
	pos.x = Application::GetInstance().GetRNGPointer().GetRandReal(-900.0f, 900.0f);
	pos.y = 800.0f;
	pos.z = Application::GetInstance().GetRNGPointer().GetRandReal(-900.0f, 900.0f);

	float rot = Application::GetInstance().GetRNGPointer().GetRandReal(0.0f, 2.0f * MathUtil::PI_F);

	transform_.modelId = resMng_.LoadModelDuplicate(
		static_cast<ResourceManager::SRC>(
			static_cast<int>(ResourceManager::SRC::MODEL_ENEMY_RUSH) + baseStats_.model));

	transform_.scale = baseStats_.scale;
	transform_.position = pos;
	transform_.rotation.y = rot;
	transform_.localRotation.y = DX_PI_F;

	colliders_.emplace_back(
		std::make_shared<Collider3D>(
			Collider3D::TYPE::COLLIDER,
			Vector3(0, 24, 0),
			Vector3(0, 24, 0) + Vector3(0, 36, 0) * baseStats_.scale.y / 0.4f,
			8.0f * (baseStats_.scale.x + baseStats_.scale.z) / 2.0f / 0.4f));

	colliders_.emplace_back(
		std::make_shared<Collider3D>(
			Collider3D::TYPE::ENEMY,
			transform_.modelId));

	lineCollider_ = { Vector3(0, -4, 0), Vector3(0, 68, 0) * baseStats_.scale.y / 0.4f };
}

void EnemyBase::InitAnim()
{
	animation_ = std::make_unique<AnimationController>(transform_.modelId);

	animation_->AddFromOther(ResourceManager::SRC::ANIME_EN_IDLE, 0, 30.0f);

	animation_->AddFromOther(ResourceManager::SRC::ANIME_UN_DEATH, 0, 40.0f,
		AnimationController::MASTER);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_EN_MOVE, 0, 30.0f * baseStats_.movement / 140.0f,
		AnimationController::PARTS::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_EN_JUMP, 0, 30.0f,
		AnimationController::PARTS::FULL_BODY);
	animation_->AddFromOther(ResourceManager::SRC::ANIME_EN_PUNCH, 0, 30.0f * baseStats_.attackSpeed,
		AnimationController::PARTS::UPPER_BODY);

	animation_->Play(ResourceManager::SRC::ANIME_EN_IDLE, 0);
}

void EnemyBase::InitOther()
{
	chasePos_ = transform_.position;
	chasePos_.y = 0.0f;

	pathData_.reserve(10);
}

void EnemyBase::Move()
{
	if (hitWall_)
	{
		hitWall_ = false;
		Jump();
	}

	transform_.position += velocity_;
}

void EnemyBase::LateProc()
{
	if (GetHP() <= 0.0f) return;

	if (!stop_)
	{
		// 経路探索
		auto pf = enmMng_.GetPathFindPtr().lock();

		// プレイヤー
		auto player = enmMng_.GetPlayerPtr();
		auto playerPos = player->GetTransform().position;

		// LoSチェック
		bool chkLos = CheckLOS(player->GetTransform().modelId);
		// 方向チェック
		auto qRotVec = (Quaternion().Euler(transform_.rotation) * Vector3(0, 0, 1)).Normalized();
		float chkDir = Dot(qRotVec, (playerPos - transform_.position).Normalized());

		// 追跡状態更新
		prevChasing_ = chasing_;
		chasing_ = chkLos && chkDir >= 0.0f;

		Vector2 moveDir;

		growlCT_ = (std::max)(growlCT_ - scnMng_.GetDeltaTime(), 0.0f);

		// 追跡および経路探索
		if (chasing_)
		{
			auto vec = (playerPos - transform_.position).XZ();

			if (vec.LengthSquare() > TARGET_NEAR * TARGET_NEAR)
			{
				// 追跡中は直接プレイヤーを追いかける
				moveDir = vec.Normalized();
			}

			// 追っかけ対象の座標を覚えておく
			chasePos_ = playerPos;

			auto growl = Application::GetInstance().GetRNGPointer().GetRandUInt(
				MathUtil::Round(1000 * 60 * scnMng_.GetDeltaTime()));

			if (growl < 19u && growlCT_ <= 0.0f)
			{
				AudioManager::GetInstance().Play3D(ResourceManager::SRC::SE_ENEMY_GROWL,
					transform_.position, 750.0f);

				growlCT_ = GROWL_COOLTIME;
			}
		}
		else
		{
			if (prevChasing_)
			{
				// パスの再計算
				pathData_ = enmMng_.GetPathFindPtr().lock()->
					PathGetR(transform_.position, chasePos_,
						LookRotation(chasePos_ - transform_.position) * Vector3(0, 0, 1));
			}

			if (pathData_.size() > 1)
			{
				// 現在の移動先ノード
				unsigned int tgtNode = pathData_.back();

				// 移動方向
				moveDir = (pf->NodeToPos(tgtNode) - transform_.position).XZ().Normalized();

				// 現在のノードに十分近づいたら次のノードへ
				if ((pf->NodeToPos(pathData_.back()) - transform_.position).XZ().LengthSquare() <= 10.0f * 10.0f)
				{
					pathData_.pop_back();
				}
			}
			else
			{
				moveDir = (chasePos_ - transform_.position).XZ().Normalized();
			}
		}

		moveDir *= baseStats_.movement * scnMng_.GetDeltaTime();

		velocity_.x = moveDir.x;
		velocity_.z = moveDir.y;
	}

	AttackPlayer();
}

void EnemyBase::AnimationSwitch()
{
	if (GetHP() <= 0.0f)
	{
		animation_->Play(ResourceManager::SRC::ANIME_UN_DEATH, 0, false, 1.0f, 1.0f, false);

		if (!animation_->IsPlaying(ResourceManager::SRC::ANIME_UN_DEATH, 0)) isAlive_ = false;

		return;
	}

	if (isLanding_)
	{
		animation_->Stop(ResourceManager::SRC::ANIME_EN_JUMP, 0);

		if (velocity_.XZ().LengthSquare() > 0.0f)
		{
			animation_->Play(ResourceManager::SRC::ANIME_EN_MOVE, 0);
		}
		else
		{
			animation_->Stop(ResourceManager::SRC::ANIME_EN_MOVE, 0);
		}
	}
	else
	{
		animation_->Play(ResourceManager::SRC::ANIME_EN_JUMP, 0, false, 1.0f, 1.0f, false);

		animation_->Stop(ResourceManager::SRC::ANIME_EN_MOVE, 0);
	}
}

void EnemyBase::CollisionMove()
{
	hitWall_ = true;
}

void EnemyBase::Dead()
{
	float totalDmg = 0.0f;

	for (auto& hitData : hitLog_)
	{
		totalDmg += hitData.second;
	}

	if (totalDmg == 0.0f) return;

	for (auto& hitData : hitLog_)
	{
		hitData.first->AddScore(baseStats_.bounty * hitData.second / totalDmg);
	}
}

void EnemyBase::TurnVisual()
{
	if (velocity_.XZ().LengthSquare() == 0.0f) return;

	auto player = enmMng_.GetPlayerPtr();
	Vector3 moveDir = velocity_.Normalized();
	moveDir.y = 0.0f;

	Quaternion qRot = LookRotation(moveDir);

	transform_.rotation.y = qRot.ToEuler().y;

	transform_.Update();
}

void EnemyBase::AttackPlayer()
{
	if ((enmMng_.GetPlayerPtr()->GetTransform().position.XZ() - transform_.position.XZ()).LengthSquare() <=
		ATTACK_RANGE * ATTACK_RANGE &&
		chasing_ && !animation_->IsPlaying(ResourceManager::SRC::ANIME_EN_PUNCH, 0))
	{
		animation_->Play(ResourceManager::SRC::ANIME_EN_PUNCH, 0, false);

		isCanHit_ = true;
	}

	if (isCanHit_)
	{
		Position3 armPos = VECToVec3(MV1GetFramePosition(transform_.modelId,
			MV1SearchFrame(transform_.modelId, "mixamorig:RightHand")));

		auto cols = enmMng_.GetPlayerPtr()->GetTypedColliders(Collider3D::TYPE::PLAYER);

		for (auto& col : cols)
		{
			auto hit = MV1CollCheck_Sphere(
				col->GetColliderData().modelId, -1,
				Vec3ToVEC(armPos), ATTACK_HIT_RADIUS);

			if (hit.HitNum)
			{
				enmMng_.GetPlayerPtr()->CalcDamage(baseStats_.damage);

				isCanHit_ = false;

				break;
			}

			MV1CollResultPolyDimTerminate(hit);
		}
	}
}
