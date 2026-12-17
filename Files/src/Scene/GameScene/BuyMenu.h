#pragma once
#include <list>
#include <memory>
#include <string>
#include "../../Common/Geometry.h"
#include "../../Manager/ItemManager.h"
#include "../../Object/Actor/Item/ItemBase.h"
#include "../../Object/Actor/Character/Inventory.h"
#include "../../Application.h"
#include "../Button.h"

class Player;

class BuyMenu
{
public:
	BuyMenu(std::weak_ptr<Player> player);
	~BuyMenu();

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

	static constexpr Vector2 STANDARD_BUTTON_SIZE = { 480, 100 };
	static constexpr Vector2 INVENTORY_BUTTON_POS = { 1100, 120 };
	static constexpr Vector2 BASKET_BUTTON_POS = { 1100, 220 };
	static constexpr Vector2 BUY_BUTTON_POS = { 1580, 120 };
	static constexpr Vector2 CANCEL_BUTTON_POS = { 1580, 220 };

	static constexpr Vector2 LINEUP_FRAME_SIZE = { 580, 1080 };
	static constexpr Vector2 LINEUP_FRAME_OFFSET = {
		LINEUP_FRAME_SIZE.x / 2, Application::RESOLUTION_HEIGHT / 2 };

	static constexpr Vector2 LINEUP_BUTTON_SIZE = { LINEUP_FRAME_SIZE.x - 20 * 2, 130 };
	static constexpr Vector2 LINEUP_BUTTON_OFFSET = { LINEUP_FRAME_SIZE.x / 2, LINEUP_BUTTON_SIZE.y / 2 + 20 };

	static constexpr Vector2 STATUS_SCREEN_POS = {
		LINEUP_FRAME_SIZE.x, 290 };
	static constexpr Vector2 STATUS_SCREEN_SIZE = {
		Application::RESOLUTION_WIDTH - STATUS_SCREEN_POS.x - 20,
		Application::RESOLUTION_HEIGHT - STATUS_SCREEN_POS.y - 20 };

	std::weak_ptr<Player> player_;

	int lineupReelId_;
	int statusScreenId_;

	Inventory::SLOT buySlot_ = Inventory::SLOT::SLOT_PRIMARY1;
	ItemManager::SLOT prevItemSlot_ = ItemManager::SLOT::PRIMARY;

	ItemBase::ItemData equipData_;
	ItemBase::ItemData cartData_;
	
	Button slotButton_;
	Button basketButton_;
	Button buyButton_;
	Button cancelButton_;

	Button lineupFrame_;
	Button statScreen_;

	bool isActive_ = false;
	float lineUpOffset_;
	float lineUpMax_;

	std::list<Button> buyList_;

	void _Init();
	void _ChangeSlot(Inventory::SLOT slot);
	void DrawStatScreen();
	void _Deactive();

};