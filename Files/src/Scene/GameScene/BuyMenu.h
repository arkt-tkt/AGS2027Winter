#pragma once
#include <list>
#include <memory>
#include <string>
#include "../../Common/Geometry.h"
#include "../../Manager/ItemManager.h"
#include "../../Object/Actor/Item/ItemBase.h"
#include "../../Object/Actor/Character/Inventory.h"
#include "../Button.h"

class Player;

class BuyMenu
{
public:
	BuyMenu(std::weak_ptr<Player> player);

	void Update();
	void Draw();

	void Activate();
	bool IsActive() const { return isActive_; }

private:
	static constexpr const char* INV_SLOT_NAME[(int)Inventory::SLOT::MAX] = {
		"メイン武器 1",
		"メイン武器 2",
		"サブ武器",
		"バッテリー",
		"補助装備 1",
		"補助装備 2",
	};

	static constexpr Vector2 TEXT_OFFSET = { 8, 8 };

	static constexpr Vector2 INVENTORY_BUTTON_POS = { 300, 490 };
	static constexpr Vector2 BASKET_BUTTON_POS = { 300, 590 };
	static constexpr Vector2 BUY_BUTTON_POS = { 1620, 490 };
	static constexpr Vector2 CANCEL_BUTTON_POS = { 1620, 590 };

	static constexpr Vector2 STANDARD_BUTTON_SIZE = { 480, 100 };

	static constexpr Vector2 LINEUP_BUTTON_OFFSET = { 1920 / 2, 110 };
	static constexpr Vector2 LINEUP_BUTTON_SIZE = { 800, 180 };

	static constexpr Vector2 LINEUP_FRAME_OFFSET = { 1920 / 2, 1080 / 2 };
	static constexpr Vector2 LINEUP_FRAME_SIZE = { 820, 1080 };

	std::weak_ptr<Player> player_;

	Inventory::SLOT buySlot_ = Inventory::SLOT::SLOT_PRIMARY1;
	ItemManager::SLOT prevItemSlot_ = ItemManager::SLOT::PRIMARY;
	ItemBase::ItemData slotData_;
	
	Button slotButton_;
	Button basketButton_;
	Button buyButton_;
	Button cancelButton_;
	Button lineupFrame_;

	std::string buyItemId_;
	std::string buyItemName_;

	bool isActive_ = false;
	float lineUpOffset_;
	float lineUpMax_;

	std::list<Button> buyList_;

	void _Init();
	void _ChangeSlot(Inventory::SLOT slot);
	void _Deactive();

};