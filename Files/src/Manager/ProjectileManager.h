#pragma once
#include <memory>
#include <vector>
#include "../Object/Actor/Projectile/Projectile.h"

class Projectile;

class ProjectileManager
{
public:
	// シングルトン
	static void CreateInstance() { if (instance_ == nullptr) instance_ = new ProjectileManager(); }
	static ProjectileManager& GetInstance() { return *instance_; }
	static void DeleteInstance() { if (instance_ != nullptr) delete instance_; instance_ = nullptr; }

private:
	// インスタンス
	static ProjectileManager* instance_;

	// シングルトン
	ProjectileManager(const ProjectileManager&) = delete;
	ProjectileManager& operator=(const ProjectileManager&) = delete;
	ProjectileManager(ProjectileManager&&) = delete;
	ProjectileManager& operator=(ProjectileManager&&) = delete;

	// コンストラクタ
	ProjectileManager();
	// デストラクタ
	virtual ~ProjectileManager();

public:
	void Update();
	void Draw();
	void DrawUI();

	// プール内に投射物を生成する
	// @return 生成に成功したか(falseの場合、空き領域が無い)
	bool CreateProjectile(Projectile::Data);

	void CreateDamagePopUp(const Position3& pos, float damage);

	const std::vector<Projectile*>& GetActives() { return active_; }

private:
	static constexpr Vector2 DAMAGE_RENDER_SIZE = { 100.0f, 100.0f };
	static constexpr float POP_UP_TIMER = 2.0f;

	struct PopUpData
	{
		float timer;
		int damage;
		Position3 pos;
		Position3 vel;
		float grav;
	};

	static constexpr size_t POOL_SIZE = 150;
	static constexpr size_t POP_UP_SIZE = 200;

	std::vector<std::unique_ptr<Projectile>> pool_;
	std::vector<Projectile*> active_;

	std::vector<PopUpData> popUps_;
	std::map<int, int> damageUIs_;

};