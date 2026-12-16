#include <DxLib.h>
#include "../../Manager/InputManager.h"
#include "../../Object/Actor/Character/Player.h"
#include "BuyMenu.h"

BuyMenu::BuyMenu(std::weak_ptr<Player> player)
	:
	player_(player)
{
	_Init();

	_ChangeSlot(buySlot_);

	auto font = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME).handleId_;

	slotButton_.pos = INVENTORY_BUTTON_POS;
	slotButton_.size = STANDARD_BUTTON_SIZE;
	slotButton_.font = font;

	basketButton_.pos = BASKET_BUTTON_POS;
	basketButton_.size = STANDARD_BUTTON_SIZE;
	basketButton_.font = font;

	buyButton_.pos = BUY_BUTTON_POS;
	buyButton_.size = STANDARD_BUTTON_SIZE;
	buyButton_.font = font;

	cancelButton_.pos = CANCEL_BUTTON_POS;
	cancelButton_.size = STANDARD_BUTTON_SIZE;
	cancelButton_.font = font;

	lineupFrame_.pos = LINEUP_FRAME_OFFSET;
	lineupFrame_.size = LINEUP_FRAME_SIZE;
	lineupFrame_.alpha = 0u;
}

void BuyMenu::Update()
{
	if (!isActive_) return;

	auto& input = InputManager::GetInstance();

	if (input.CheckDownMap(
		player_.lock()->GetInputNumber(), InputManager::TAGS::SYSTEM_NG))
	{
		InputManager::GetInstance().LockMap(player_.lock()->GetInputNumber(),
			InputManager::TAGS::SYSTEM_PAUSE, InputManager::UNLOCK::UP);

		_Deactive();
	}

	auto mPos = input.GetMousePos();

	if (input.CheckDownMap(
		player_.lock()->GetInputNumber(), InputManager::TAGS::SYSTEM_OK))
	{
		if (slotButton_.CheckHit(mPos))
		{
			_ChangeSlot((Inventory::SLOT)(((int)buySlot_ + 1) % (int)Inventory::SLOT::MAX));

			slotData_ = player_.lock()->GetInventoryPtr()->GetSlotData(buySlot_);
		}

		if (buyButton_.CheckHit(mPos) && !buyItemId_.empty())
		{
			player_.lock()->GetInventoryPtr()->Add(buySlot_, buyItemId_, true);

			buyItemId_.clear();
			buyItemName_.clear();
		}

		if (cancelButton_.CheckHit(mPos))
		{
			InputManager::GetInstance().LockMap(player_.lock()->GetInputNumber(),
				InputManager::TAGS::ATTACK_MAIN, InputManager::UNLOCK::UP);

			_Deactive();
		}

		float yOffset = lineUpOffset_;
		for (const auto& elem : buyList_)
		{
			if (elem.CheckHit(mPos, { 0.0f, yOffset }))
			{
				buyItemId_ = elem.id;
				buyItemName_ = elem.label;
				break;
			}

			yOffset += LINEUP_BUTTON_SIZE.y + 20.0f;
		}
	}

	if (-lineUpMax_ < 0.0f)
	{
		if (lineupFrame_.CheckHit(mPos))
		{
			lineUpOffset_ += input.CheckNowMouse(9) * 50.0f;
			lineUpOffset_ -= input.CheckNowMouse(10) * 50.0f;

			lineUpOffset_ = MathUtil::Clamp(lineUpOffset_, -lineUpMax_, 0.0f);
		}
	}
	else
	{
		lineUpOffset_ = 0.0f;
	}
}

void BuyMenu::Draw()
{
	if (!isActive_) return;

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, 0x80);
	DrawBoxAA(0, 0, Application::RESOLUTION_WIDTH, Application::RESOLUTION_HEIGHT,
		0x202020u, TRUE);
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0x0);

	slotButton_.label = std::string("w“üæ: ") + INV_SLOT_NAME[(int)buySlot_];
	slotButton_.text = "  " + slotData_.name;
	slotButton_.Draw();

	basketButton_.label = std::string("w“ü•i: ");
	basketButton_.text = "  " + buyItemName_;
	basketButton_.Draw();
	
	buyButton_.label = buyItemId_.empty() ? "ƒAƒCƒeƒ€‚ð‘I‘ð‚µ‚Ä‰º‚³‚¢" : "w“ü";
	buyButton_.Draw();

	cancelButton_.label = "•Â‚¶‚é";
	cancelButton_.Draw();

	lineupFrame_.Draw();
	
	float yOffset = lineUpOffset_;
	for (auto& elem : buyList_)
	{
		elem.Draw({ 0.0f, yOffset });

		yOffset += LINEUP_BUTTON_SIZE.y + 20.0f;
	}

	lineUpMax_ = yOffset - lineUpOffset_ - Application::RESOLUTION_HEIGHT + 20.0f;
}

void BuyMenu::Activate()
{
	isActive_ = true;
	player_.lock()->SetStop(true);

	InputManager::GetInstance().SetMousePointerMode(
		InputManager::MOUSE_POINTER::PADCTRL);
}

void BuyMenu::_Init()
{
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

	if (prevItemSlot_ != slotType)
	{
		buyItemId_.clear();
		buyItemName_.clear();
	}
	prevItemSlot_ = slotType;

	auto font = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME).handleId_;
	auto& items = ItemManager::GetInstance().GetSlotItemsData(slotType);
	buyList_.clear();

	for (const auto& [key, value] : items)
	{
		auto& elem = buyList_.emplace_back();

		elem.id = value->key;
		elem.label = value->name;
		elem.text = value->viewCategory + "\n$ " + std::to_string(value->price);
		//elem.text = "$ " + std::to_string(value->price) + "\n\n" + value->description;

		elem.pos = LINEUP_BUTTON_OFFSET;
		elem.size = LINEUP_BUTTON_SIZE;
		elem.font = font;
	}
}

void BuyMenu::_Deactive()
{
	isActive_ = false;
	player_.lock()->SetStop(false);

	InputManager::GetInstance().SetMousePointerMode(
		InputManager::MOUSE_POINTER::LOCK);
}
