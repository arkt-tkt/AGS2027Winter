#include "../Common/DxLibUtil.h"
#include "../Common/MathUtil.h"
#include "../Utility/RNG.h"
#include "../Application.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "ProjectileManager.h"

ProjectileManager* ProjectileManager::instance_ = nullptr;

ProjectileManager::ProjectileManager()
{
	pool_.resize(POOL_SIZE);
	for (auto& cell : pool_) cell = std::make_unique<Projectile>(*this);

	active_.reserve(POOL_SIZE);

	popUps_.reserve(POP_UP_SIZE);
}

ProjectileManager::~ProjectileManager()
{
	for (auto& cell : damageUIs_)
	{
		DeleteGraph(cell.second);
	}
	damageUIs_.clear();

	popUps_.clear();
	active_.clear();

	for (auto& cell : pool_)
	{
		cell->Release();
	}
	pool_.clear();
}

void ProjectileManager::Update()
{
	auto dt = SceneManager::GetInstance().GetDeltaTime();

	for (auto it = active_.begin(); it != active_.end(); )
	{
		(*it)->Update();

		if ((*it)->IsCanDest())
		{
			(*it)->Release();
			it = active_.erase(it);
			continue;
		}

		++it;
	}

	for (auto it = popUps_.begin(); it != popUps_.end(); )
	{
		(*it).timer -= dt;
		if ((*it).timer <= 0.0f) it = popUps_.erase(it);
		else
		{
			auto rate = (*it).timer / POP_UP_TIMER;

			(*it).pos += (*it).vel * dt * rate;
			(*it).vel.y -= (*it).grav * dt * rate;

			++it;
		}
	}
}

void ProjectileManager::Draw()
{
	for (auto& cell : active_)
	{
		cell->Draw();
	}
}

void ProjectileManager::DrawUI()
{
	auto fId = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME).handleId_;

	for (auto& cell : popUps_)
	{
		// オーバーレイ表示
		VECTOR scPos = ConvWorldPosToScreenPos(Vec3ToVEC(cell.pos));

		if (!SceneManager::GetInstance().GetCameraPtr().IsInCameraBounds(VECToVec3(scPos))) return;

		auto it = damageUIs_.find(cell.damage);
		if (it == damageUIs_.end()) return;

		DrawRotaGraphF(scPos.x, scPos.y, 1.0, 0.0, (*it).second, TRUE);
	}
}

bool ProjectileManager::CreateProjectile(Projectile::Data dat)
{
	for (auto& cell : pool_) if (cell->IsCanDest())
	{
		cell->Release();

		cell->SetData(dat);
		cell->Init();
		active_.push_back(cell.get());
		return true;
	}

	return false;
}

void ProjectileManager::CreateDamagePopUp(const Position3& pos, float damage)
{
	auto& cell = popUps_.emplace_back();
	cell.timer = POP_UP_TIMER;
	cell.damage = static_cast<int>(damage);
	cell.pos = pos;

	auto& rng = Application::GetInstance().GetRNGPointer();
	cell.vel.x = rng.GetRandReal(-1.0f) * 32.0f;
	cell.vel.y = rng.GetRandReal(1.0f, 3.0f) * 32.0f;
	cell.vel.z = rng.GetRandReal(-1.0f) * 32.0f;

	cell.grav = 80.0f;

	if (damageUIs_.find(cell.damage) == damageUIs_.end())
	{
		int handle = MakeScreen(int(DAMAGE_RENDER_SIZE.x), int(DAMAGE_RENDER_SIZE.y), TRUE);
		SetDrawScreen(handle);
		DrawStringToCenterPos(int(DAMAGE_RENDER_SIZE.x / 2), int(DAMAGE_RENDER_SIZE.y / 2),
			std::to_string(cell.damage).c_str(), 0xffffffu,
			ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME).handleId_);

		damageUIs_.emplace(cell.damage, handle);
	}
}
