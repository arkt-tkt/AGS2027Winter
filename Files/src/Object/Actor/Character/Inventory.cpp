#include "../../../Manager/AudioManager.h"
#include "../../../Manager/ItemManager.h"
#include "../../../Manager/SceneManager.h"
#include "../../../Object/Camera.h"
#include "Player.h"
#include "Inventory.h"

Inventory::Inventory(Player* player)
	:
	player_(player)
{
}

Inventory::~Inventory()
{
	Release();
}

void Inventory::Init()
{
	Add(SLOT::SLOT_PRIMARY1, "Weap_SG553");
	Add(SLOT::SLOT_SECONDARY, "Weap_Glock17");
	Add(SLOT::SLOT_BATTERY, "Batt_Standard");
	Add(SLOT::SLOT_AUXILIARY1, "Auxi_ShotHP");

	Switch(SLOT::SLOT_PRIMARY1);
	LateUpdate();
}

void Inventory::Update()
{
	isActed_ = false;

	if (player_->GetHP() > 0.0f)
	{
		const auto& INS = InputManager::GetInstance();
		const int INPUT_NUM = player_->GetInputNumber();

#ifdef _DEBUG
		if (INS.CheckNowKey(KEY_INPUT_LCONTROL) && INS.CheckDownKey(KEY_INPUT_R))
		{
			ItemManager::GetInstance().LoadItemData();

			for (int i = 0; i < int(SLOT::MAX); ++i)
			{
				SLOT slot = SLOT(int(SLOT::SLOT_PRIMARY1) + i);

				if (inv_.find(slot) == inv_.end()) continue;

				Add(slot, inv_[slot].first, true);
			}
		}
#endif
		inv_[nowSlot_].second->Update();

		if (player_->IsStop()) return;

		if (INS.CheckDownMap(INPUT_NUM, InputManager::TAGS::WEAPON_SWITCH_F))
		{
			auto tempSlot = nowSlot_;

			while (true)
			{
				SLOT nextSlot = static_cast<SLOT>
					((static_cast<int>(tempSlot) + 1) % static_cast<int>(SLOT::MAX));

				if (inv_.find(nextSlot) != inv_.end())
				{
					Switch(nextSlot);
					break;
				}

				tempSlot = nextSlot;
			}
		}
		else if (INS.CheckDownMap(INPUT_NUM, InputManager::TAGS::WEAPON_SWITCH_R))
		{
			auto tempSlot = nowSlot_;

			while (true)
			{
				SLOT nextSlot = static_cast<SLOT>
					((static_cast<int>(SLOT::MAX) + static_cast<int>(tempSlot) - 1) % static_cast<int>(SLOT::MAX));

				if (inv_.find(nextSlot) != inv_.end())
				{
					Switch(nextSlot);
					break;
				}

				tempSlot = nextSlot;
			}
		}

		if (INS.CheckDownMap(INPUT_NUM, InputManager::TAGS::ATTACK_CHANGE))
		{
			inv_[nowSlot_].second->CycleFiremode();
		}

		inv_[nowSlot_].second->Reload(INPUT_NUM, InputManager::TAGS::RELOAD);

		inv_[nowSlot_].second->Sub(INPUT_NUM, InputManager::TAGS::ATTACK_SUB);

		inv_[nowSlot_].second->Main(INPUT_NUM, InputManager::TAGS::ATTACK_MAIN);

		isActed_ = inv_[nowSlot_].second->IsActed();
	}
	else
	{
		SceneManager::GetInstance().GetCameraPtr().SetZoom();
	}
}

void Inventory::LateUpdate()
{
	SceneManager::GetInstance().GetCameraPtr().
		CalcCameraRotation();

	inv_[nowSlot_].second->LateUpdate();

	SceneManager::GetInstance().GetCameraPtr().
		SetSightPosFP(inv_[nowSlot_].second->GetSightPos());
}

void Inventory::Draw()
{
	inv_[nowSlot_].second->Draw();
}

void Inventory::DrawUI()
{
	inv_[nowSlot_].second->DrawUI();
}

void Inventory::Release()
{
	for (auto& [slot, item] : inv_)
	{
		if (item.second != nullptr)
		{
			item.second->Switch();
			item.second->Release();
		}
	}

	inv_.clear();
}

const ItemBase::ItemData& Inventory::GetSlotData(SLOT slot)
{
	auto it = inv_.find(slot);
	if (it == inv_.end()) return dummy_;

	return inv_[slot].second->GetData();
}

void Inventory::Switch(SLOT slot)
{
	if (slot == SLOT::MAX) return;
	if (slot == nowSlot_) return;
	if (inv_[slot].second->IsFiring()) return;

	inv_[nowSlot_].second->Switch();
	player_->GetAnimControl()->ForceStop(ResourceManager::SRC::ANIME_PL_DRAW_WEAPON, 0);

	AudioManager::GetInstance().Play(ResourceManager::SRC::SE_DRAW_START);

	nowSlot_ = slot;
}

void Inventory::Add(SLOT slot, const std::string& name, bool replace)
{
	if (inv_.find(slot) != inv_.end())
	{
		if (!replace)
			return;
		else
			inv_[slot].second->Release();
	}

	ItemBase::ItemData data = ItemManager::GetInstance().GetItemData(name);

	auto parent = dynamic_cast<CharacterBase3D*>(player_);
	std::unique_ptr<ItemBase> newItem = std::make_unique<ItemBase>(parent, data);
	newItem->AddAwayColliders(sharedAwayCol_);
	newItem->Init();

	inv_[slot].first = name;
	inv_[slot].second = std::move(newItem);
}
