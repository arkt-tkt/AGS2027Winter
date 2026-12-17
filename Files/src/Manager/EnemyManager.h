#pragma once
#include <list>
#include <memory>
#include <vector>
#include "../Object/Actor/Character/Enemy/EnemyBase.h"

class GameScene;
class PathFind;
class Player;

class EnemyManager
{
public:
	// シングルトン
	static void CreateInstance(GameScene* ptr) { if (instance_ == nullptr) instance_ = new EnemyManager(ptr); }
	static EnemyManager& GetInstance() { return *instance_; }
	static void DeleteInstance() { if (instance_ != nullptr) delete instance_; instance_ = nullptr; }

private:
	// インスタンス
	static EnemyManager* instance_;

	// シングルトン
	EnemyManager(const EnemyManager&) = delete;
	EnemyManager& operator=(const EnemyManager&) = delete;
	EnemyManager(EnemyManager&&) = delete;
	EnemyManager& operator=(EnemyManager&&) = delete;

	// コンストラクタ
	EnemyManager(GameScene* ptr);
	// デストラクタ
	virtual ~EnemyManager();

public:
	enum class SOUND_EVENT
	{
		FOOTSTEP = 75,
		CP_ACTIVATE = 2000,
		GUNFIRE = 4000,
	};

	void Update();
	void LateUpdate();
	void Draw();

	void Spawn();
	// サウンドイベントを発生、敵を誘導する
	void TriggerSoundEvent(const Position3& pos, SOUND_EVENT event);
	// サウンドイベントを発生、敵を誘導する
	void TriggerSoundEvent(const Position3& pos, float range);

	// 衝突判定を取る相手を追加
	void AddAwayCollider(std::weak_ptr<Collider3D> col) { awayColliders_.push_back(col); }
	// 衝突判定を取る相手を追加
	void AddAwayColliders(std::vector<std::shared_ptr<Collider3D>> cols);

	void SetPathFindPtr(std::weak_ptr<PathFind> pathFind) { pathFind_ = pathFind; }
	std::weak_ptr<PathFind> GetPathFindPtr() const { return pathFind_; }
	void SetPlayerPtr(std::weak_ptr<Player> player) { player_ = player; }
	Player* GetPlayerPtr() const { return player_.lock().get(); }

private:
	static constexpr int POOL_SIZE = 20;
	static constexpr float SPAWN_INTERVAL_MIN = 1.0f;
	static constexpr float SPAWN_INTERVAL_MAX = 7.0f;
	static constexpr float BASE_SIN_SPEED = 2.0f / 30; // サインの周期

	GameScene* gameScene_;
	std::weak_ptr<Player> player_;
	std::weak_ptr<PathFind> pathFind_;
	
	std::vector<std::weak_ptr<Collider3D>> awayColliders_;

	std::list<std::unique_ptr<EnemyBase>> pool_;
	std::vector<EnemyBase*> active_;

	std::vector<CharacterBase3D::Stats> data_;

	float spawnTimer_ = 0.0f;
	float sinRate_ = 0.0f;
	float sin_ = 0.0f;

	void _LoadValue();

};