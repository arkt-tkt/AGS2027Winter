#pragma once
#include <map>
#include <memory>
#include "../Item/ItemBase.h"

class Player;

class Inventory
{
public:
	enum class SLOT
	{
		SLOT_PRIMARY1,
		SLOT_PRIMARY2,
		SLOT_SECONDARY,
		SLOT_BATTERY,
		SLOT_AUXILIARY1,
		SLOT_AUXILIARY2,
		MAX
	};

	using InventoryMap =
		std::map<SLOT, std::pair<std::string, std::unique_ptr<ItemBase>>>;

	Inventory(Player* player);
	~Inventory();

	void Init();
	void Update();
	void LateUpdate();
	void Draw();
	void DrawUI();
	void Release();

	void RefillEquipped() { inv_[nowSlot_].second->Refill(); }
	float GetReloadProg() { return inv_[nowSlot_].second->GetReloadProg(); }
	bool IsDrawing() { return inv_[nowSlot_].second->IsDrawing(); }
	bool IsActed() const { return isActed_; }

	const InventoryMap& GetInventory() const { return inv_; }

	void SetSharedAwayColliders(std::vector<std::weak_ptr<Collider3D>> cols) { sharedAwayCol_ = cols; }
	const std::pair<const int&, const int&> GetAmmo() { return inv_[nowSlot_].second->GetAmmo(); }
	const std::string& GetFiremodeLabel() { return inv_[nowSlot_].second->GetFiremodeLabel(); }
	const ItemBase::ItemData& GetData() { return inv_[nowSlot_].second->GetData(); }
	const ItemBase::ItemData& GetSlotData(SLOT slot);
	std::pair<float&, float&> GetZoom() { return { zoomMult_, zoomLerp_ }; }

	void Switch(SLOT slot);
	void Add(SLOT slot, const std::string& name, bool replace = false);

private:
	Player* const player_;
	InventoryMap inv_;
	ItemBase::ItemData dummy_;

	std::vector<std::weak_ptr<Collider3D>> sharedAwayCol_;

	SLOT nowSlot_;
	bool isActed_ = false;
	float zoomMult_ = 1.0f;
	float zoomLerp_ = 0.0f;

};