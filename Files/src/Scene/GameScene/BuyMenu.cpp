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
	Vector2 lineupOffset = { Application::RESOLUTION_WIDTH / 2.0f, 0.0f };
	auto& items = ItemManager::GetInstance().GetItemsData();

	for (const auto& [key, value] : items)
	{
		auto& elem = buyList_.emplace_back();

		elem.id = key;
		elem.label = value.name + "\n$ " + std::to_string(value.price) + "\n\n" + value.description;

		elem.min = lineupOffset + LINEUP_BUTTON_OFFSET;
		elem.max = lineupOffset + LINEUP_BUTTON_OFFSET + LINEUP_BUTTON_SIZE;
		elem.textPos = elem.min + LINEUP_TEXT_OFFSET;
	}

	slotButton_.min = INV_SLOT_BUTTON_MIN;
	slotButton_.max = INV_SLOT_BUTTON_MAX;
	slotButton_.textPos = slotButton_.min + LINEUP_TEXT_OFFSET;

	_Init();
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
		if (slotButton_.CheckHit(InputManager::GetInstance().GetMousePos()))
		{
			isActive_ = false;

			InputManager::GetInstance().SetMouseVisibility(false);
		}
	}

	slotData_ = player_.lock()->GetInventoryPtr()->GetSlotData(buySlot_);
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
	buySlot_ = Inventory::SLOT::SLOT_PRIMARY1;

	Activate();
}

bool BuyMenu::Button::CheckHit(Vector2 point, Vector2 offset) const
{
	Vector2 minOffset = min + offset;
	Vector2 maxOffset = max + offset;

	return (point.x >= minOffset.x && point.x <= maxOffset.x &&
		point.y >= minOffset.y && point.y <= maxOffset.y);
}

void BuyMenu::Button::Draw(Vector2 offset) const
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
