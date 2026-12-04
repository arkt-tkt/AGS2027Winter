#pragma once
#include <list>
#include <memory>
#include <string>
#include "../../Common/Geometry.h"
#include "../../Object/Actor/Item/ItemBase.h"
#include "../../Object/Actor/Character/Inventory.h"

struct ButtonOld
{
	std::string id;
	std::string label;
	std::string text;
	Vector2 min;
	Vector2 max;
	Vector2 textPos;

	bool CheckHit(Vector2 point, Vector2 offset = { 0.0f, 0.0f }) const;
	void Draw(Vector2 offset = { 0.0f, 0.0f }) const;
};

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

	static constexpr Vector2 INVENTORY_BUTTON_MIN = { 60, 440 };
	static constexpr Vector2 INVENTORY_BUTTON_MAX = { INVENTORY_BUTTON_MIN.x + 480, INVENTORY_BUTTON_MIN.y + 100 };

	static constexpr Vector2 BASKET_BUTTON_MIN = { 60, 540 };
	static constexpr Vector2 BASKET_BUTTON_MAX = { BASKET_BUTTON_MIN.x + 480, BASKET_BUTTON_MIN.y + 100 };

	static constexpr Vector2 BUY_BUTTON_MIN = { 1380, 440 };
	static constexpr Vector2 BUY_BUTTON_MAX = { BUY_BUTTON_MIN.x + 480, BUY_BUTTON_MIN.y + 100 };

	static constexpr Vector2 CANCEL_BUTTON_MIN = { 1380, 540 };
	static constexpr Vector2 CANCEL_BUTTON_MAX = { CANCEL_BUTTON_MIN.x + 480, CANCEL_BUTTON_MIN.y + 100 };

	static constexpr float LINEUP_BUTTON_OFFSET_MIN_Y = 40;
	static constexpr Vector2 LINEUP_BUTTON_SIZE = { 800, 180 };
	static constexpr Vector2 LINEUP_BUTTON_OFFSET = { -LINEUP_BUTTON_SIZE.x * 0.5f, 40 };

	std::weak_ptr<Player> player_;

	Inventory::SLOT buySlot_ = Inventory::SLOT::SLOT_PRIMARY1;
	ItemBase::ItemData slotData_;
	
	ButtonOld slotButton_;
	ButtonOld basketButton_;
	ButtonOld buyButton_;
	ButtonOld cancelButton_;

	std::string buyItemId_;
	std::string buyItemName_;

	bool isActive_ = false;
	Vector2 lineUpOffset_;

	std::list<ButtonOld> buyList_;

	void _Init();
	void _ChangeSlot(Inventory::SLOT slot);
	void _Deactive();

};