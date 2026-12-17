#pragma once
#include <memory>
#include <vector>
#include "../../../Common/Geometry.h"

class CapturePoint;
class Collider3D;
class GameScene;
class PathFind;
class Platform;
class Player;
class Resupply;
class Vendor;

class Stage
{
public:
	static constexpr Vector2 INTERACTIVE_UI_POS = { 1140, 900 };

	Stage(GameScene* ptr);

	void Init();
	void Update();
	void DrawStatic();
	void Draw();
	void DrawUI();
	void Release();

	std::vector<std::shared_ptr<Collider3D>> GetColliders() const;
	std::vector<std::weak_ptr<Collider3D>> GetWeakColliders() const;
	int GetCaptureCount();
	float GetProgress() const { return progress_; }
	float GetSpStability() const { return stability_; }
	void SetSpStability(float stability) { stability_ = stability; }
	float GetSpStabChangeRate() const { return stabChangeRate_; }

	void SetPlayerPtr(std::weak_ptr<Player> player) { player_ = player; }
	Player* GetPlayerPtr() const { return player_.lock().get(); }
	std::shared_ptr<PathFind> GetPathFindPtr() const { return pathFind_; }
	GameScene* GetGameScenePtr() const { return gameScene_; }

private:
	static constexpr int CAPTURE_POINT_NUM = 5;
	static constexpr float LOSS_STABILITY_PER_SECOND = -0.667f;
	static constexpr float GAIN_STABILITY_PER_SECOND = 0.24f;
	static constexpr float MAX_STABILITY = 100.0f;

	static constexpr float PROGRESS_TIME = 180.0f;
	static constexpr float PROGRESS_MIN_MULT = 0.5f;
	static constexpr float PROGRESS_MAX_MULT = 1.0f;
	static constexpr float PROGRESS_MAX_BONUS = 2.0f;

	static constexpr Vector3 CAPTURE_POINT_POS[CAPTURE_POINT_NUM] = 
	{
		{ -1850, 0, 350 },
		{ -1950, 0, 700 },
		{ -700, 0, -2400 },
		{ 1050, 0, -600 },
		{ 150, 0, 900 }
	};

	GameScene* gameScene_;
	std::weak_ptr<Player> player_;

	std::shared_ptr<Platform> platform_;
	std::shared_ptr<PathFind> pathFind_;
	std::shared_ptr<Resupply> resupply_;
	std::shared_ptr<Vendor> vendor_;
	std::vector<std::shared_ptr<CapturePoint>> capturePoints_;

	float stability_ = MAX_STABILITY; // タイマー
	float stabChangeRate_ = 0.0f; // タイマーの秒間変動量
	float progress_; // ゲームの進行度

};