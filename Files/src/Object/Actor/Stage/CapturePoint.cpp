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

	// オーバーレイ表示
	if (inRange_ && activeTimer_ <= 0.0f)
	{
		DrawStringFToHandle(Stage::INTERACTIVE_UI_POS.x, Stage::INTERACTIVE_UI_POS.y,
			"Eキー/右ボタン: 長押しで発電機を起動する", 0xffffffu, font);
	}

	auto pos = transform_.position + Vector3(0, 20, 0);
	auto& cPos = scnMng_.GetCameraPtr().GetPosition();
	auto vec = (pos - cPos).Normalized();

	VECTOR scPos = ConvWorldPosToScreenPos(Vec3ToVEC(cPos + vec * 10.0f));

	if (!scnMng_.GetCameraPtr().IsInCameraBounds(VECToVec3(scPos))) return;

	auto col = activeTimer_ > 0.0f ? COLOR_ACTIVE : COLOR_STANDBY;

	DrawStringToCenterPos(MathUtil::Round(scPos.x), MathUtil::Round(scPos.y), "G", col, font);
}

void CapturePoint::Activate()
{
	if (activeTimer_ <= 0.0f)
	{
		activeTimer_ = ACTIVE_TIME_MIN + GetRand(int(ACTIVE_TIME_MAX - ACTIVE_TIME_MIN));
	}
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

	auto plPos = stage_.GetPlayerPtr()->GetTransform().position;

	if (activeTimer_ > 0.0f)
	{
		activeTimer_ = (std::max)(activeTimer_ - scnMng_.GetDeltaTime(), 0.0f);

		auto src = (ResourceManager::SRC)((int)(ResourceManager::SRC::IGM_CP_ACTIVATE_0)+INDEX);

		if (activeTimer_ > 0.0f)
		{
			AudioManager::GetInstance().Play3D(src, transform_.position);
		}
		else
		{
			AudioManager::GetInstance().Stop(src);
		}
	}
	else
	{
		if ((plPos - transform_.position).LengthSquare() <= 55.0f * 55.0f)
		{
			inRange_ = true;

			if (!interactTimer_ &&
				InputManager::GetInstance().CheckDownMap(
					stage_.GetPlayerPtr()->GetInputNumber(), InputManager::TAGS::INTERACT))
			{
				interactTimer_ += dt;
			}
			else if (interactTimer_ &&
				InputManager::GetInstance().CheckNowMap(
					stage_.GetPlayerPtr()->GetInputNumber(), InputManager::TAGS::INTERACT))
			{
				interactTimer_ += dt;
			}
			else
			{
				interactTimer_ = 0.0f;
			}
		}
		else
		{
			inRange_ = false;
			interactTimer_ = 0.0f;
		}

		if (interactTimer_ >= INTERACT_TIME)
		{
			Activate();
			inRange_ = false;
			interactTimer_ = 0.0f;
		}
	}

	// 本移動
	transform_.position += velocity_;
}
