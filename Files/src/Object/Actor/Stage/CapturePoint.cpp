#include "../../../Common/DxLibUtil.h"
#include "../../../Common/MathUtil.h"
#include "../../../Manager/AudioManager.h"
#include "../../../Manager/EnemyManager.h"
#include "../../../Manager/InputManager.h"
#include "../../../Manager/SceneManager.h"
#include "../Character/Player.h"
#include "Stage.h"
#include "CapturePoint.h"

CapturePoint::CapturePoint(Stage* ptr, int index)
	:
	stage_(*ptr),
	INDEX(index),
	CharacterBase3D()
{
}

CapturePoint::~CapturePoint()
{
	auto src = (ResourceManager::SRC)((int)(ResourceManager::SRC::IGM_CP_ACTIVATE_0) + INDEX);

	AudioManager::GetInstance().Stop(src);
}

void CapturePoint::Draw()
{
	// モデル
	MV1DrawModel(transform_.modelId);
}

void CapturePoint::DrawUI()
{
	auto& font = resMng_.Load(ResourceManager::SRC::FONT_GAME).handleId_;

	auto pos = transform_.position + Vector3(0, 20, 0);
	auto& cPos = scnMng_.GetCameraPtr().GetPosition();
	auto vec = (pos - cPos).Normalized();

	VECTOR scPos = ConvWorldPosToScreenPos(Vec3ToVEC(cPos + vec * 10.0f));

	if (!scnMng_.GetCameraPtr().IsInCameraBounds(VECToVec3(scPos))) return;

	auto col = activeTimer_ > 0.0f ? COLOR_ACTIVE : COLOR_STANDBY;

	DrawStringToCenterPos(MathUtil::Round(scPos.x), MathUtil::Round(scPos.y),
		CP_IDENTIFIER[INDEX], col, font);
}

void CapturePoint::Activate()
{
	activeTimer_ = ACTIVE_TIME_MIN + GetRand(int(ACTIVE_TIME_MAX - ACTIVE_TIME_MIN));
}

void CapturePoint::InitModel()
{
	transform_.modelId = resMng_.LoadModelDuplicate(ResourceManager::SRC::MODEL_GENERATOR);
	transform_.scale = Vector3(SCALE, SCALE, SCALE);
	int frames = MV1GetFrameNum(transform_.modelId);
	for (int i = 0; i < frames; ++i)
	{
		COLOR_F emi = MV1GetMaterialDifColor(transform_.modelId, i);
		emi.r *= 0.25f;
		emi.g *= 0.25f;
		emi.b *= 0.25f;
		MV1SetMaterialEmiColor(transform_.modelId, i, emi);
	}

	// コライダ
	colliders_.emplace_back(std::make_shared<Collider3D>(Collider3D::TYPE::STAGE, transform_.modelId));

	lineCollider_ = { Vector3(0, -4, 0), Vector3(0, 24, 0) };
}

void CapturePoint::Move()
{
	auto dt = scnMng_.GetDeltaTime();
	auto pl = stage_.GetPlayerPtr();

	auto plPos = pl->GetTransform().position;
	auto srcI = (Player::INTERACT_TYPE)((int)(Player::INTERACT_TYPE::CAPTURE_POINT_A) + INDEX);
	auto srcS = (ResourceManager::SRC)((int)(ResourceManager::SRC::IGM_CP_ACTIVATE_0) + INDEX);

	if (activeTimer_ <= 0.0f)
	{
		AudioManager::GetInstance().Stop(srcS);

		if ((plPos - transform_.position).LengthSquare() <= 55.0f * 55.0f)
		{
			auto i = pl->GetInteract(srcI);

			if (i >= 1.0f)
			{
				Activate();
			}
			else if (i == -1.0f)
			{
				pl->SetInteract(srcI,
					INTERACT_TIME, "発電機を起動");
			}
		}
	}
	else
	{
		AudioManager::GetInstance().Play3D(srcS, transform_.position);

		pl->DeleteInteract(srcI);
	}

	if (activeTimer_ > 0.0f)
	{
	}
	else
	{
	}

	// 本移動
	transform_.position += velocity_;
}
