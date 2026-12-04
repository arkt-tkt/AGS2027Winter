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
	Add(SLOT::SLOT_PRIMARY2, "Weap_MP5K");
	Add(SLOT::SLOT_SECONDARY, "Weap_GL06");
	Add(SLOT::SLOT_BATTERY, "Auxi_ShotHP");
	Add(SLOT::SLOT_AUXILIARY1, "Weap_Scout");
	Add(SLOT::SLOT_AUXILIARY2, "Weap_MG3");

	Switch(SLOT::SLOT_PRIMARY1);
	LateUpdate();
}

void Inventory::Update()
{
	for (auto& [slot, item] : inv_)
	{
		if (item != nullptr) item->Update();
	}

	if (player_->GetHP() > 0.0f)
	{
		SceneManager::GetInstance().GetCameraPtr().SetSightPosFP(
			inv_[nowSlot_]->GetSightPos());

		const auto& INS = InputManager::GetInstance();
		const int INPUT_NUM = player_->GetInputNumber();

		if (INS.CheckDownMap(INPUT_NUM, InputManager::TAGS::WEAPON_SWITCH_F))
		{
			while (true)
			{
				SLOT nextSlot = static_cast<SLOT>
					((static_cast<int>(nowSlot_) + 1) % static_cast<int>(SLOT::MAX));

				if (inv_[nextSlot] != nullptr)
				{
					Switch(nextSlot);
					break;
				}

				nowSlot_ = nextSlot;
			}
		}
		else if (INS.CheckDownMap(INPUT_NUM, InputManager::TAGS::WEAPON_SWITCH_R))
		{
			while (true)
			{
				SLOT nextSlot = static_cast<SLOT>
					((static_cast<int>(SLOT::MAX) + static_cast<int>(nowSlot_) - 1) % static_cast<int>(SLOT::MAX));

				if (inv_[nextSlot] != nullptr)
				{
					Switch(nextSlot);
					break;
				}

				nowSlot_ = nextSlot;
			}
		}

		isActed_ = false;

		if (INS.CheckDownMap(INPUT_NUM, InputManager::TAGS::RELOAD))
		{
			inv_[nowSlot_]->Reload();
		}

		if (INS.CheckDownMap(INPUT_NUM, InputManager::TAGS::ATTACK_CHANGE))
		{
			inv_[nowSlot_]->CycleFiremode();
		}

		isActed_ = inv_[nowSlot_]->Sub(INPUT_NUM, InputManager::TAGS::ATTACK_SUB) ? true : isActed_;

		isActed_ = inv_[nowSlot_]->Main(INPUT_NUM, InputManager::TAGS::ATTACK_MAIN) ? true : isActed_;
	}
	else
	{
		SceneManager::GetInstance().GetCameraPtr().SetZoom();
	}
}

void Inventory::LateUpdate()
{
	inv_[nowSlot_]->LateUpdate();
}

void Inventory::Draw()
{
	inv_[nowSlot_]->Draw();
}

void Inventory::DrawUI()
{
	inv_[nowSlot_]->DrawUI();
}

void Inventory::Release()
{
	for (auto& [slot, item] : inv_)
	{
		if (item != nullptr)
		{
			item->Switch();
			item->Release();
		}
	}

	inv_.clear();
}

const ItemBase::ItemData& Inventory::GetSlotData(SLOT slot)
{
	auto it = inv_.find(slot);
	if (it == inv_.end()) return dummy_;

	return inv_[slot]->GetData();
}

void Inventory::Switch(SLOT slot)
{
	if (slot == SLOT::MAX) return;
	if (slot == nowSlot_) return;
	if (inv_[slot] == nullptr) return;
	if (inv_[slot]->IsFiring()) return;

	inv_[nowSlot_]->Switch();

	nowSlot_ = slot;
}

void Inventory::Add(SLOT slot, const std::string& name, bool replace)
{
	if (!replace)
	{
		auto it = inv_.find(slot);
		if (it != inv_.end()) return;
	}

	ItemBase::ItemData data = ItemManager::GetInstance().GetItemData(name);

	auto parent = dynamic_cast<CharacterBase3D*>(player_);
	std::unique_ptr<ItemBase> newItem = std::make_unique<ItemBase>(parent, data);
	newItem->AddAwayColliders(sharedAwayCol_);
	newItem->Init();

	if (inv_[slot] != nullptr) inv_[slot]->Release();

	inv_[slot] = std::move(newItem);
}
