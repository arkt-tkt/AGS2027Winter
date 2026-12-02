#include <DxLib.h>
#include "../../Manager/InputManager.h"
#include "../../Manager/ItemManager.h"
#include "../../Object/Actor/Character/Player.h"
#include "../../Application.h"
#include "BuyMenu.h"

BuyMenu::BuyMenu(std::weak_ptr<Player> player)
	:
	player_(player)
{
	_Init();

	_ChangeSlot(buySlot_);

	slotButton_.min = INVENTORY_BUTTON_MIN;
	slotButton_.max = INVENTORY_BUTTON_MAX;
	slotButton_.textPos = slotButton_.min + TEXT_OFFSET;

	cancelButton_.min = CANCEL_BUTTON_MIN;
	cancelButton_.max = CANCEL_BUTTON_MAX;
	cancelButton_.textPos = cancelButton_.min + TEXT_OFFSET;
}

void BuyMenu::Update()
{
	if (!isActive_) return;

	if (InputManager::GetInstance().CheckDownMap(
		player_.lock()->GetInputNumber(), InputManager::TAGS::SYSTEM_NG))
	{
		isActive_ = false;

		InputManager::GetInstance().SetMouseVisibility(false);
	}

	if (InputManager::GetInstance().CheckDownMap(
		player_.lock()->GetInputNumber(), InputManager::TAGS::SYSTEM_OK))
	{
		auto mPos = InputManager::GetInstance().GetMousePos();

		if (slotButton_.CheckHit(mPos))
		{
			_ChangeSlot((Inventory::SLOT)(((int)buySlot_ + 1) % (int)Inventory::SLOT::MAX));

			slotData_ = player_.lock()->GetInventoryPtr()->GetSlotData(buySlot_);
		}

		if (cancelButton_.CheckHit(mPos))
		{
			isActive_ = false;

			InputManager::GetInstance().SetMouseVisibility(false);
		}
	}
}

void BuyMenu::Draw()
{
	if (!isActive_) return;

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 0x80);
	DrawBoxAA(0, 0, Application::RESOLUTION_WIDTH, Application::RESOLUTION_HEIGHT,
		0x202020u, TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0x0);

	slotButton_.label = std::string("w“üæ: ") + INV_SLOT_NAME[(int)buySlot_] + "\n\n  " + slotData_.name;
	slotButton_.Draw();

	cancelButton_.label = "ƒLƒƒƒ“ƒZƒ‹";
	cancelButton_.Draw();
	
	float yOffset = LINEUP_BUTTON_OFFSET_MIN_Y;
	for (Button elem : buyList_)
	{
		elem.Draw({ 0.0f, yOffset });

		yOffset += LINEUP_BUTTON_SIZE.y + 20.0f;
	}
}

void BuyMenu::Activate()
{
	isActive_ = true;

	InputManager::GetInstance().SetMouseVisibility(true);
}

void BuyMenu::_Init()
{
	Activate();
}

void BuyMenu::_ChangeSlot(Inventory::SLOT slot)
{
	buySlot_ = slot;
	slotData_ = player_.lock()->GetInventoryPtr()->GetSlotData(buySlot_);

	ItemManager::SLOT slotType = ItemManager::SLOT::NONE;
	switch (buySlot_)
	{
	case Inventory::SLOT::SLOT_PRIMARY1:
	case Inventory::SLOT::SLOT_PRIMARY2:
		slotType = ItemManager::SLOT::PRIMARY;
		break;
	case Inventory::SLOT::SLOT_SECONDARY:
		slotType = ItemManager::SLOT::SECONDARY;
		break;
	case Inventory::SLOT::SLOT_BATTERY:
		slotType = ItemManager::SLOT::BATTERY;
		break;
	case Inventory::SLOT::SLOT_AUXILIARY1:
	case Inventory::SLOT::SLOT_AUXILIARY2:
		slotType = ItemManager::SLOT::AUXILIARY;
		break;
	}

	Vector2 lineupOffset = { Application::RESOLUTION_WIDTH / 2.0f, 0.0f };
	auto& items = ItemManager::GetInstance().GetSlotItemsData(slotType);
	buyList_.clear();

	for (const auto& [key, value] : items)
	{
		auto& elem = buyList_.emplace_back();

		elem.id = key;
		elem.label = value->name + "\n$ " + std::to_string(value->price) + "\n\n" + value->description;

		elem.min = lineupOffset + LINEUP_BUTTON_OFFSET;
		elem.max = lineupOffset + LINEUP_BUTTON_OFFSET + LINEUP_BUTTON_SIZE;
		elem.textPos = elem.min + TEXT_OFFSET;
	}
}

bool Button::CheckHit(Vector2 point, Vector2 offset) const
{
	Vector2 minOffset = min + offset;
	Vector2 maxOffset = max + offset;

	return (point.x >= minOffset.x && point.x <= maxOffset.x &&
		point.y >= minOffset.y && point.y <= maxOffset.y);
}

void Button::Draw(Vector2 offset) const
{
	Vector2 minOffset = min + offset;
	Vector2 maxOffset = max + offset;

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 0x80);
	DrawBoxAA(minOffset.x, minOffset.y,
		maxOffset.x, maxOffset.y, 0x000000u, TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0x0);

	DrawBoxAA(minOffset.x, minOffset.y,
		maxOffset.x, maxOffset.y, 0xffffffu, FALSE);

	DrawFormatStringF(textPos.x + offset.x, textPos.y + offset.y,
		0xffffffu, label.c_str());
}
