#include <cmath>
#include "../../../Common/DxLibUtil.h"
#include "../../../Common/MathUtil.h"
#include "../../../Manager/AudioManager.h"
#include "../../../Manager/EnemyManager.h"
#include "../../../Manager/ItemManager.h"
#include "../../../Manager/ProjectileManager.h"
#include "../../../Manager/SceneManager.h"
#include "../Stage/Platform.h"
#include "CharacterBase3D.h"

void CharacterBase3D::Update()
{
	auto dt = scnMng_.GetDeltaTime();

	invincible_ = (std::max)(invincible_ - dt, 0.0f);

	damageTimer_ = (std::max)(damageTimer_ - dt, 0.0f);

	// 毎秒HP回復
	if (GetHP() > 0.0f)
	{
		UpdateStatEffects();

		hp_ = MathUtil::Clamp(hp_ + dt * (stats_.regen + stats_.heal), 0.0f, baseStats_.hp);

		if (GetShield() <= 0.0f)
		{
			stats_.recharge -= baseStats_.recharge;
		}
		shield_ = MathUtil::Clamp(shield_ + dt * stats_.recharge, 0.0f, baseStats_.shield);

		// 移動
		{
			if (!stop_) Move();
		}

		AfterMove();
	}

	// アニメーション
	{
		AnimationSwitch();

		if (animation_) animation_->Update();
	}

	// 衝突判定
	{
		if (CollisionStage())
		{
			CollisionMove();
		}

		CollisionGravity();

		if (GetHP() > 0.0f)
		{
			CollisionProjectile();
		}
	}

	// 更新
	{
		transform_.Update();

		UpdateColliders();
	}

	// 最終処理
	{
		LateProc();
	}
}

void CharacterBase3D::LateUpdate()
{
	TurnVisual();
}

void CharacterBase3D::Draw()
{
	transform_.Draw();

#ifdef _DEBUG
	// Collider3Dの描画
	for (auto& collider : colliders_)
		collider->DrawDebug();
#endif
}

bool CharacterBase3D::ConsumeScore(int num)
{
	if (score_ < num) return false;

	score_ -= num;
	return true;
}

void CharacterBase3D::CalcDamage(float num, bool ignore_shield, bool ignore_hp)
{
	// こんな設定にしたらダメージにならないので
	if (ignore_shield && ignore_hp) return;

	// 死亡判定用
	auto pHp = hp_;

	if (num > 0.0f)
	{
		if (IsInvincible()) return;

		if (num >= 1.0f) damageTimer_ = DAMAGE_TIMER_MAX;

		if (!ignore_shield && stats_.shield > 0.0f)
		{
			auto shieldRatio = shield_ / stats_.shield;
			auto absorve = num * MathUtil::Lerp(SHIELD_ABSORVE_MIN, SHIELD_ABSORVE_MAX, shieldRatio);

			hp_ = MathUtil::Clamp(hp_ - num + absorve, 0.0f, stats_.hp);
			shield_ -= absorve;

			if (shield_ < 0.0f)
			{
				hp_ = MathUtil::Clamp(hp_ + shield_, 0.0f, stats_.hp);
				shield_ = 0.0f;
			}
		}
		else if (ignore_hp)
		{
			shield_ = MathUtil::Clamp(shield_ - num, 0.0f, stats_.shield);
		}
		else
		{
			hp_ = MathUtil::Clamp(hp_ - num, 0.0f, stats_.hp);
		}
	}
	else
	{
		stats_.hp -= num;

		if (stats_.hp > baseStats_.hp)
		{
			stats_.shield = MathUtil::Clamp(stats_.shield + stats_.hp - baseStats_.hp, 0.0f, baseStats_.shield);

			stats_.hp = baseStats_.hp;
		}
	}

	if (pHp > 0.0f && hp_ <= 0.0f)
	{
		Dead();
	}
}

void CharacterBase3D::GainStatEffect(int num)
{
	auto& d = ItemManager::GetInstance().GetScriptData(num);

	if (d.duration == 0.0f) return;

	statEffects_[num] = d.duration;
}

void CharacterBase3D::Jump()
{
	if (!isLanding_) return;

	transform_.position.y += JUMP_OFFSET;
	velocity_.y = JUMP_POW;
	isLanding_ = false;
}

void CharacterBase3D::UpdateStatEffects()
{
	stats_ = baseStats_;

	StatEffects tmp;
	if (!statEffects_.empty())
	{
		for (auto it = statEffects_.begin(); it != statEffects_.end(); )
		{
			auto& d = ItemManager::GetInstance().GetScriptData((*it).first);

			if (d.duration > 0.0f)
			{
				tmp.healAdd += d.healAdd;
				tmp.shieldAdd += d.shieldAdd;
			}

			(*it).second -= scnMng_.GetDeltaTime();

			if ((*it).second <= 0.0f)
			{
				it = statEffects_.erase(it);
				continue;
			}

			++it;
		}

		stats_.heal += tmp.healAdd;
		stats_.recharge += tmp.shieldAdd;
	}
}

bool CharacterBase3D::CollisionStage()
{
	bool ret = false;

	for (const auto& c : awayColliders_)
	{
		auto& dat = c.lock()->GetColliderData();

		if (dat.type != Collider3D::TYPE::STAGE || dat.modelId == -1) continue;

		// コレに自分のコライダが入る
		Collider3D* col = nullptr;

		// カプセルコライダ探し
		for (auto& collider : colliders_)
		{
			if (collider->GetColliderData().type == Collider3D::TYPE::COLLIDER)
			{
				col = collider.get();
				break;
			}
		}

		// nullptrのままだと、恐らくobject3D_.collidersの中身が不足しているので返す
		if (!col) return false;

		auto hits = MV1CollCheck_Capsule(
			dat.modelId, -1,
			Vec3ToVEC(col->GetColliderData().pos1),
			Vec3ToVEC(col->GetColliderData().pos2),
			col->GetColliderData().r);

		for (int i = 0; i < hits.HitNum; i++)
		{
			ret = true;

			auto hit = hits.Dim[i];

			auto avoidHit = false;
			for (auto& val : Platform::NOHIT_FRAME_ARR)
			{
				if (hit.FrameIndex == val)
				{
					avoidHit = true;
					break;
				}
			}
			if (avoidHit) break;

			// 衝突判定後１度だけ行う分岐
			auto yDot = VDot(hit.Normal, VGet(0, -1, 0));
			if (!MathUtil::Within(yDot, -0.8f, 0.8f) || // 衝突対象が天井or床と思しき場合
				VDot(hit.Normal, Vec3ToVEC(velocity_)) >= 0.5f) // 衝突対象の法線が移動方向と近しい場合
			{
				// 無視
				continue;
			}

			// 衝突しないギリギリになるまで繰り返す
			for (int tryCnt = 0; tryCnt < 8; tryCnt++)
			{
				int pHit = HitCheck_Capsule_Triangle(
					Vec3ToVEC(col->GetColliderData().pos1),
					Vec3ToVEC(col->GetColliderData().pos2),
					col->GetColliderData().r,
					hit.Position[0], hit.Position[1], hit.Position[2]);

				if (pHit)
				{
					// ほんの少しずつ法線方向にズラす
					transform_.position += VECToVec3(hit.Normal) * 0.25f;
					UpdateColliders();
					continue;
				}

				if (!fullSpeedParallel_)
				{
					// 移動方向と法線のズレに反比例して最大移動速度を決定
					auto vec = (std::min)(Dot(velocity_, VECToVec3(hit.Normal)) + 1.0f, 1.0f);
					velocity_.x *= vec;
					velocity_.z *= vec;
				}

				// 移動方向を法線と平行にする
				velocity_ = Parallel(velocity_, VECToVec3(hit.Normal));

				break;
			}
		}

		// 検出した地面ポリゴン情報の後始末
		MV1CollResultPolyDimTerminate(hits);
	}

	// 面が細かい場所に突っ込むと、たまに nan(ind) とか出るので
	if (!std::isfinite(velocity_.x)) velocity_.x = 0.0f;
	if (!std::isfinite(velocity_.y)) velocity_.y = 0.0f;
	if (!std::isfinite(velocity_.z)) velocity_.z = 0.0f;

	return ret;
}

void CharacterBase3D::CollisionGravity()
{
	for (const auto& c : awayColliders_)
	{
		auto& dat = c.lock()->GetColliderData();

		if (dat.type != Collider3D::TYPE::STAGE) continue;

		Vector3 col1 = transform_.position + lineCollider_.first;
		Vector3 col2 = transform_.position + lineCollider_.second;

		auto hits = MV1CollCheck_LineDim(
			dat.modelId, -1,
			Vec3ToVEC(col1),
			Vec3ToVEC(col2));

		if (hits.HitNum)
		{
			bool compHit = false;
			auto retPos = Vector3(0, 1000, 0);
			auto basePos = transform_.position + Vector3(0, 20, 0);

			for (int i = 0; i < hits.HitNum; ++i)
			{
				auto hit = hits.Dim[i];

				auto avoidHit = false;
				for (auto& val : Platform::NOHIT_FRAME_ARR)
				{
					if (hit.FrameIndex == val)
					{
						avoidHit = true;
						break;
					}
				}
				if (avoidHit) continue;

				// 衝突対象が天井と思しき場合
				if (VDot(hit.Normal, VGet(0, -1, 0)) >= 0.5f)
				{
					if (!isLanding_ && velocity_.y > 0.0f)
					{
						velocity_.y = 0.0f;
					}
					continue;
				}

				if (basePos.y < hit.HitPosition.y) continue;

				auto hitPos = VECToVec3(hit.HitPosition);

				if ((hitPos - basePos).LengthSquare() < (retPos - basePos).LengthSquare())
				{
					retPos = hitPos;
					compHit = true;
				}
			}

			if (compHit)
			{
				transform_.position.y = retPos.y;
				velocity_.y = 0.0f;
				isLanding_ = true;
			}
			else
			{
				isLanding_ = false;
			}
		}

		// 検出した地面ポリゴン情報の後始末
		MV1CollResultPolyDimTerminate(hits);
	}

	velocity_.y = (std::max)(velocity_.y - GRAVITY_POW * scnMng_.GetDeltaTime(), MAX_FALL_VELOCITY);
}

void CharacterBase3D::CollisionProjectile()
{
	using C_TY = Collider3D::TYPE;

	for (auto& collider : colliders_)
	{
		auto cType = collider->GetColliderData().type;

		if (!(cType == C_TY::PLAYER || cType == C_TY::ENEMY))
		{
			continue;
		}

		auto col = collider.get();

		auto& actProj = ProjectileManager::GetInstance().GetActives();

		C_TY awayType;
		if (cType == C_TY::ENEMY)
		{
			awayType = C_TY::PROJECTILE_PLAYER;
		}
		else
		{
			awayType = C_TY::PROJECTILE_ENEMY;
		}

		for (auto& p : actProj)
		{
			auto myPtr = this;

			if (!p->IsCanHit(myPtr)) continue;

			for (auto& pCol : p->GetTypedColliders(awayType))
			{
				auto& pDat = pCol->GetColliderData();

				// 衝突判定
				auto root = MV1GetFramePosition(transform_.modelId, 0);

				// 衝突判定
				auto hits = MV1CollCheck_Capsule(
					col->GetColliderData().modelId, -1,
					Vec3ToVEC(pDat.pos1),
					Vec3ToVEC(pDat.pos2),
					pDat.r);

				if (hits.HitNum)
				{
					p->Hit(myPtr);

					// 衝突したらHPを減らす
					float dMult = 1.0f;

					// 敵専用
					if (cType == C_TY::ENEMY)
					{
						// フレーム番号5 = 頭
						auto headPos = MV1GetFramePosition(transform_.modelId, 5);

						// 弱点ヒット時の判定(後で拡張するかも)
						for (int i = 0; i < hits.HitNum; ++i)
						{
							// 頭周辺に当たった場合
							if (HitCheck_Sphere_Capsule(headPos, 6.0f,
								Vec3ToVEC(pDat.pos1), Vec3ToVEC(pDat.pos2), pDat.r))
							{
								dMult = 1.5f;
								break;
							}
						}
					}

					auto finalDmg = p->GetData().damage * dMult;

					auto logDmg = finalDmg;
					if (hp_ < finalDmg) logDmg -= hp_;
					WriteHitLog(p->GetData().parent, logDmg);
					CalcDamage(finalDmg);

					ProjectileManager::GetInstance().CreateDamagePopUp(
						VECToVec3(hits.Dim[0].Position[0]),
						finalDmg);

					AudioManager::GetInstance().Play(ResourceManager::SRC::SE_ATTACK_HIT);
				}

				MV1CollResultPolyDimTerminate(hits);

				break;
			}
		}
	}
}

bool CharacterBase3D::CheckLOS(int away_model_id)
{
	// 頭(フレーム[6])同士で線を結べるかどうか
	auto headPos = MV1GetFramePosition(transform_.modelId, 6);
	auto awayHeadPos = MV1GetFramePosition(away_model_id, 6);

	for (const auto& c : awayColliders_)
	{
		auto& dat = c.lock()->GetColliderData();

		if (dat.type != Collider3D::TYPE::STAGE) continue;

		auto hit = MV1CollCheck_Line(
			dat.modelId, -1,
			headPos, awayHeadPos, -1);

		if (hit.HitFlag)
		{
			return false;
		}
	}

	return true;
}

void CharacterBase3D::WriteHitLog(CharacterBase3D* ptr, float dmg)
{
	auto it = hitLog_.find(ptr);

	if (it == hitLog_.end())
	{
		hitLog_.emplace(ptr, dmg);
		return;
	}

	(*it).second += dmg;
}
