#pragma once
#include <list>
#include <memory>
#include <string>
#include "../../Common/Geometry.h"
#include "../../Object/Actor/Item/ItemBase.h"
#include "../../Object/Actor/Character/Inventory.h"

class Player;

class BuyMenu
{
public:
	BuyMenu(std::weak_ptr<Player> player);

	void Update();
	void Draw();

	void Activate();

private:
	static constexpr const char* INV_SLOT_NAME[(int)Inventory::SLOT::MAX] = {
		"メイン武器 1",
		"メイン武器 2",
		"サブ武器",
		"バッテリー",
		"補助装備 1",
		"補助装備 2",
	};

	static constexpr Vector2 INV_SLOT_BUTTON_MIN = { 60, 500 };
	static constexpr Vector2 INV_SLOT_BUTTON_MAX = { INV_SLOT_BUTTON_MIN.x + 480, INV_SLOT_BUTTON_MIN.y + 100 };

	static constexpr float LINEUP_BUTTON_OFFSET_MIN_Y = 40;
	static constexpr Vector2 LINEUP_BUTTON_SIZE = { 800, 180 };
	static constexpr Vector2 LINEUP_BUTTON_OFFSET = { -LINEUP_BUTTON_SIZE.x * 0.5f, 40 };
	static constexpr Vector2 LINEUP_TEXT_OFFSET = { 8, 8 };

	struct Button
	{
		std::string id;
		std::string label;
		Vector2 min;
		Vector2 max;
		Vector2 textPos;

		bool CheckHit(Vector2 point, Vector2 offset = { 0.0f, 0.0f }) const;
		void Draw(Vector2 offset = { 0.0f, 0.0f }) const;
	};

	std::weak_ptr<Player> player_;

	Inventory::SLOT buySlot_ = Inventory::SLOT::SLOT_PRIMARY1;
	ItemBase::ItemData slotData_;
	Button slotButton_;
	bool isActive_ = false;
	Vector2 lineUpOffset_;

	std::list<Button> buyList_;

	void _Init();

};