#pragma once
#include <list>
#include <string>
#include <vector>
#include "../../../Common/Geometry.h"
#include "../../../Manager/InputManager.h"
#include "../../../Manager/ResourceManager.h"
#include "../ActorBase3D.h"

class CharacterBase3D;
class Inventory;

class ItemBase : public ActorBase3D
{
public:
	struct ItemData
	{
		std::string key = "";
		std::string name = "[アイテム無し]";
		std::string description = "";
		std::string viewCategory = "";

		int dexterity = 0; // タイプ内カテゴリ
		int model = 0; // モデルのリソース番号
		Vector3 scale = { 1.0f, 1.0f, 1.0f };
		Vector3 offset = { 0.0f, 0.0f, 0.0f };
		Vector3 muzzle = { 0.0f, 0.0f, 0.0f };
		Vector3 sight = { 0.0f, 0.0f, 0.0f };
		int soundEffect = -1; // 使用音のリソース番号

		int type = 0; // アイテムタイプ
		int category = 0; // タイプ内カテゴリ
		int slot = 0; // 対応するスロット
		int price = 200;
		float movement = 1.0f;
		float sprintTrans = 1.0f;
		bool oneHanded = false;

		std::vector<int> fireMode = { 1 };
		int chambering = 0;
		float damage = 0;
		int penetration = 0;
		int shots = 1;
		int clipSize = 40;
		int reserve = 200;
		float dispersionRad = 0.01f;
		std::vector<float> fireRate = { 60.0f / 800.0f };
		float velocity = 4000.0f;
		float reloadTime = 2.0f;
		Vector3 recoilKick = { 0.0f, 0.0f, 0.0f };
		Vector3 recoilShake = { 0.0f, 0.0f, 0.0f };
		float zoom = 1.5f;
		float aimDown = 0.2f;
		float drawTime = 0.5f;
		float loudness = 2000.0f;

		int script = -1;
	};

	ItemBase(CharacterBase3D* parent, ItemData data) :
		parent_(*parent), baseData_(data) {}

	void Update() override;
	void LateUpdate() override;
	void Draw() override;

	virtual void Main(int pad_num, InputManager::TAGS tag);
	virtual void Sub(int pad_num, InputManager::TAGS tag);
	virtual void Alt();
	virtual void Reload(int pad_num, InputManager::TAGS tag);
	virtual void CycleFiremode();

	void Refill();
	void Switch();

	const std::pair<const int&, const int&> GetAmmo() const { return { ammoClip_, ammoReserve_ }; }
	const std::string& GetFiremodeLabel() const { return firemodeLabel_; }
	const ItemData& GetData() const { return baseData_; }
	const Vector3& GetSightPos() const { return sightPos_; }
	bool IsDrawing() const { return drawTimer_ > 0.0f; }
	bool IsFiring() const { return shotTimer_ > 0.0f; }
	const bool& IsActed() const { return isActed_; }
	float GetReloadProg() const;

protected:
	static constexpr const char* FIREMODE_LABEL_AUTO = "フルオート";
	static constexpr const char* FIREMODE_LABEL_AUTO_ALT = "高速フルオート";
	static constexpr const char* FIREMODE_LABEL_BURST = "点バースト";
	static constexpr const char* FIREMODE_LABEL_SEMI = "セミオート";
	static constexpr Position3 HAND_OFFSET = { 3.5f, 22.5f, -8.0f };

	CharacterBase3D& parent_;

	Vector3 muzzlePos_;
	Vector3 muzzleFrontPos_;
	Vector3 sightPos_;

	ItemData baseData_;

	std::list<int> muzzleFlash_;

	ResourceManager::SRC fireSoundSrc_ = ResourceManager::SRC::NONE;
	int ammoClip_ = 0;
	int ammoReserve_ = 0;
	float shotTimer_ = 0.0f;
	float reloadProg_ = 0.0f;
	float drawTimer_ = 0.0f;
	bool isActed_ = false;

	bool muzzleLock_ = false;
	unsigned int firemode_ = 0u;
	std::string firemodeLabel_ = "";
	int fireCountTarget_ = -1;
	int fireCount_ = -1;

	void InitParam() override;
	void InitModel() override;
	void InitAnim() override {}

	void Collision() override;

	void TurnVisual() override;

	void ActUpdate(bool);

	void _Shoot();

	void _SetFiremodeLabel();

	float _FireRate();

};