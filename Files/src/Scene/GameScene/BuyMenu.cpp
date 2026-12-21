#include <DxLib.h>
#include "../../Common/DxLibUtil.h"
#include "../../Manager/AudioManager.h"
#include "../../Manager/FPSManager.h"
#include "../../Manager/InputManager.h"
#include "../../Object/Actor/Character/Player.h"
#include "BuyMenu.h"

BuyMenu::BuyMenu(std::weak_ptr<Player> player)
	:
	player_(player)
{
	_Init();

	_ChangeSlot(buySlot_);
}

BuyMenu::~BuyMenu()
{
	DeleteGraph(statusScreenId_);
}

void BuyMenu::Update()
{
	if (!isActive_) return;

	auto& input = InputManager::GetInstance();
	auto dt = FPSManager::GetInstance().GetDeltaTime<float>();

	if (input.CheckDownMap(
		player_.lock()->GetInputNumber(), InputManager::TAGS::SYSTEM_NG))
	{
		InputManager::GetInstance().LockMap(player_.lock()->GetInputNumber(),
			InputManager::TAGS::SYSTEM_PAUSE, InputManager::UNLOCK::NNOW_UP);

		_Deactive();
	}

	auto mPos = input.GetMousePos();

	if (input.CheckDownMap(
		player_.lock()->GetInputNumber(), InputManager::TAGS::SYSTEM_OK))
	{
		if (slotButton_.CheckHit(mPos))
		{
			_ChangeSlot((Inventory::SLOT)(((int)buySlot_ + 1) % (int)Inventory::SLOT::MAX));

			equipData_ = player_.lock()->GetInventoryPtr()->GetSlotData(buySlot_);

			AudioManager::GetInstance().Play(ResourceManager::SRC::SE_CURSOR);
		}

		if (buyButton_.CheckHit(mPos) && !cartData_.key.empty())
		{
			if (player_.lock()->GetScore() >= cartData_.price)
			{
				player_.lock()->GetInventoryPtr()->Add(buySlot_, cartData_.key, true);
				player_.lock()->ConsumeScore(cartData_.price);

				equipData_ = player_.lock()->GetInventoryPtr()->GetSlotData(buySlot_);

				cartData_.key.clear();
				cartData_.name.clear();

				AudioManager::GetInstance().Play(ResourceManager::SRC::SE_CONFIRM);
			}
			else
			{
				AudioManager::GetInstance().Play(ResourceManager::SRC::SE_CANCEL);
			}
		}

		if (cancelButton_.CheckHit(mPos))
		{
			InputManager::GetInstance().LockMap(player_.lock()->GetInputNumber(),
				InputManager::TAGS::ATTACK_MAIN, InputManager::UNLOCK::NNOW_UP);

			_Deactive();
		}

		float yOffset = lineUpOffset_;
		for (const auto& elem : buyList_)
		{
			if (elem.CheckHit(mPos, { 0.0f, yOffset }))
			{
				cartData_ = ItemManager::GetInstance().GetItemData(elem.id);

				AudioManager::GetInstance().Play(ResourceManager::SRC::SE_CURSOR);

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

			lineUpOffset_ += input.CheckNowMap(1, InputManager::TAGS::VIEW_UP) /
				Gamepad::DINPUT_STICK_MAX * InputManager::PAD_POINTER_REEL_SPEED * dt;
			lineUpOffset_ -= input.CheckNowMap(1, InputManager::TAGS::VIEW_DOWN) /
				Gamepad::DINPUT_STICK_MAX * InputManager::PAD_POINTER_REEL_SPEED * dt;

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

	slotButton_.label = std::string("購入先スロット: ") + INV_SLOT_NAME[(int)buySlot_];
	slotButton_.text = "押してスロットを切り替え\n　" + equipData_.name + "\n　　　　↓\n　" + cartData_.name;
	slotButton_.Draw();

	std::string credit = "現在のクレジット: $ " + std::to_string(player_.lock()->GetScore()) + "\n";
	buyButton_.label = "購入不可";
	buyButton_.text = credit + "　アイテムを選択して下さい";
	if (!cartData_.key.empty())
	{
		if (player_.lock()->GetScore() >= cartData_.price)
		{
			buyButton_.label = "購入";
			buyButton_.text = credit + "　" + cartData_.name + "\n　　　を購入します";
		}
		else
		{
			buyButton_.text = credit + "　クレジットが足りません";
		}
	}
	buyButton_.Draw();

	cancelButton_.label = "閉じる";
	cancelButton_.Draw();

	lineupFrame_.Draw();

	float yOffset = lineUpOffset_;
	for (auto& elem : buyList_)
	{
		elem.Draw({ 0.0f, yOffset });

		yOffset += LINEUP_BUTTON_SIZE.y + 20.0f;
	}
	lineUpMax_ = yOffset - lineUpOffset_ - Application::RESOLUTION_HEIGHT + 20.0f;

	DrawStatScreen();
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
	auto font = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME).handleId_;
	auto fontS = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME_S).handleId_;

	cartData_.key.clear();
	cartData_.name.clear();

	slotButton_.pos = INVENTORY_BUTTON_POS;
	slotButton_.size = STANDARD_BUTTON_SIZE;
	slotButton_.font = font;
	slotButton_.subFont = fontS;

	buyButton_.pos = BUY_BUTTON_POS;
	buyButton_.size = STANDARD_BUTTON_SIZE;
	buyButton_.font = font;
	buyButton_.subFont = fontS;

	cancelButton_.pos = CANCEL_BUTTON_POS;
	cancelButton_.size = CANCEL_BUTTON_SIZE;
	cancelButton_.font = font;
	cancelButton_.subFont = fontS;
	cancelButton_.ChangeDrawPattern(Button::DRAW_PATT::CENTER);

	lineupFrame_.pos = LINEUP_FRAME_OFFSET;
	lineupFrame_.size = LINEUP_FRAME_SIZE;
	lineupFrame_.alpha = 0u;

	statScreen_.pos = STATUS_SCREEN_POS + STATUS_SCREEN_SIZE / 2.0f;
	statScreen_.size = STATUS_SCREEN_SIZE;

	statusScreenId_ = MakeScreen(
		int(STATUS_SCREEN_SIZE.x), int(STATUS_SCREEN_SIZE.y), TRUE);
}

void BuyMenu::_ChangeSlot(Inventory::SLOT slot)
{
	buySlot_ = slot;
	equipData_ = player_.lock()->GetInventoryPtr()->GetSlotData(buySlot_);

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
		cartData_.key.clear();
		cartData_.name.clear();
	}
	prevItemSlot_ = slotType;

	auto font = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME).handleId_;
	auto fontS = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME_S).handleId_;
	auto& items = ItemManager::GetInstance().GetSlotItemsData(slotType);
	buyList_.clear();
	
	for (const auto& [key, value] : items)
	{
		auto& elem = buyList_.emplace_back();

		elem.id = value->key;
		elem.label = value->name;
		elem.text = value->viewCategory + " - $ " + std::to_string(value->price);

		elem.pos = LINEUP_BUTTON_OFFSET;
		elem.size = LINEUP_BUTTON_SIZE;
		elem.font = font;
		elem.subFont = fontS;
	}
}

void BuyMenu::DrawStatScreen()
{
	statScreen_.Draw();

	if (cartData_.key == "") return;

	SetDrawScreen(statusScreenId_);
	ClearDrawScreen();

	auto font = ResourceManager::GetInstance().Load(ResourceManager::SRC::FONT_GAME).handleId_;

	std::vector<std::vector<float>> base =
	{
		std::vector<float>(STATUS_NAME_SIZE, 0.25f),
		std::vector<float>(STATUS_NAME_SIZE, 0.5f),
		std::vector<float>(STATUS_NAME_SIZE, 0.75f),
		std::vector<float>(STATUS_NAME_SIZE, 1.0f),
	};

	// ステータスグラフの基準値
	std::vector<float> arr =
	{
		cartData_.damage * cartData_.shots * 2.0f / 300.0f,
		cartData_.penetration / 4.0f,
		60.0f / cartData_.fireRate[0] / 1200.0f,
		(cartData_.chambering + cartData_.clipSize + cartData_.reserve) / 400.0f,
		1.2f - cartData_.reloadTime / 4.0f,
		(cartData_.movement - 0.75f) * 2.0f,
	};

	// ステータスグラフの描画点
	std::vector<std::vector<std::pair<int, int>>> baseRet;

	// ステータスグラフのガイド線
	for (auto& b : base)
	{
		baseRet.emplace_back(
			GetPolygonalCorners(
				int(STATUS_GRAPH_POS_C.x), int(STATUS_GRAPH_POS_C.y),
				STATUS_GRAPH_RADIUS, b));
	}
	for (auto& b : baseRet)
	{
		for (int i = 0; i < b.size() - 1; ++i)
		{
			DrawLine(b[i].first, b[i].second,
				b[i + 1].first, b[i + 1].second, 0x808080u);
		}
		DrawLine(b.front().first, b.front().second,
			b.back().first, b.back().second, 0x808080u);
	}
	for (int i = 0; i < baseRet.back().size(); ++i)
	{
		auto& b = baseRet.back()[i];

		DrawLine(int(STATUS_GRAPH_POS_C.x), int(STATUS_GRAPH_POS_C.y),
			b.first, b.second, 0x808080u);
	}

	// 実ステータス値グラフ
	std::string rel = std::to_string(cartData_.reloadTime);
	rel.resize(4);

	std::string statNum[STATUS_NAME_SIZE] =
	{
		std::to_string(MathUtil::Round(cartData_.damage) * cartData_.shots),
		std::to_string(cartData_.penetration),
		std::to_string(MathUtil::Round(60.0f / cartData_.fireRate[0])) + " 発/秒",
		std::to_string(cartData_.chambering + cartData_.clipSize) + "/" + std::to_string(cartData_.reserve),
		rel + " 秒",
		std::to_string(MathUtil::Round(cartData_.movement * 100.0f)) + " %",
	};

	auto ret = GetPolygonalCorners(
		int(STATUS_GRAPH_POS_C.x), int(STATUS_GRAPH_POS_C.y),
		STATUS_GRAPH_RADIUS, arr);

	for (int i = 0; i < ret.size(); ++i)
	{
		if (ret[i] == (*(--ret.end())))
		{
			DrawLine(ret.back().first, ret.back().second,
				ret.front().first, ret.front().second, 0xffffffu, 3);
		}
		else
		{
			DrawLine(ret[i].first, ret[i].second,
				ret[i + 1].first, ret[i + 1].second, 0xffffffu, 3);
		}
	}

	float angle = 0.0f, angleAdd = 2.0f * MathUtil::PI_F / baseRet.back().size();
	for (int i = 0; i < baseRet.back().size(); ++i)
	{
		float offY = -std::cos(angle) * 32.0f;
		float offX = std::sin(angle) * 32.0f;

		DrawStringC(baseRet.back()[i].first + MathUtil::Round(offX),
			baseRet.back()[i].second + MathUtil::Round(offY),
			(std::string(STATUS_NAME[i]) + "\n" + statNum[i]).c_str(), 0xffffffu, font);

		angle += angleAdd;
	}

	DrawStringToHandle(10, 10, cartData_.description.c_str(), 0xffffffu, font);

	// 最終描画処理
	SetDrawScreen(Application::GetInstance().GetPreDrawScreen());
	DrawGraph(int(STATUS_SCREEN_POS.x), int(STATUS_SCREEN_POS.y), statusScreenId_, TRUE);
}

void BuyMenu::_Deactive()
{
	isActive_ = false;
	player_.lock()->SetStop(false);

	InputManager::GetInstance().SetMousePointerMode(
		InputManager::MOUSE_POINTER::LOCK);

	AudioManager::GetInstance().Play(ResourceManager::SRC::SE_CANCEL);
}
