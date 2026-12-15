#include "../Common/MathUtil.h"
#include "../Object/Actor/Character/Inventory.h"
#include "../Utility/Utility.h"
#include "ResourceManager.h"
#include "ItemManager.h"

ItemManager* ItemManager::instance_ = nullptr;

void ItemManager::LoadItemData()
{
	_LoadScript();

	_LoadValue();

	_LoadDesc();
}

ItemBase::ItemData ItemManager::GetItemData(const std::string& name) const
{
	for (auto& [key, value] : data_)
	{
		if (value.key == name) return value;
	}

	return ItemBase::ItemData();
}

const std::map<int, ItemBase::ItemData*>&
ItemManager::GetSlotItemsData(SLOT slot) const
{
	auto it = slotData_.find(slot);

	if (it != slotData_.end())
	{
		return it->second;
	}

	static const std::map<int, ItemBase::ItemData*> EMPTY_MAP;
	return EMPTY_MAP;
}

const CharacterBase3D::StatEffects& ItemManager::GetScriptData(int num) const
{
	if (MathUtil::Within(num, 0, static_cast<int>(script_.size()))) return script_[num];

	static const CharacterBase3D::StatEffects EMPTY_EFFECT;
	return EMPTY_EFFECT;
}

void ItemManager::_LoadScript()
{
	script_.reserve(2);

	{ // [0]
		auto& script = script_.emplace_back();

		script.duration = 2.0f;
		script.color = 0xff8000u;
		script.healAdd = 25.0f;
	}
	{ // [1]
		auto& script = script_.emplace_back();

		script.duration = 0.1f;
		script.color = 0x4040ffu;
		script.shieldAdd = 2000.0f;
	}
}

void ItemManager::_LoadValue()
{
	auto& rawData = ResourceManager::GetInstance().Reload(ResourceManager::SRC::JSON_ITEMS).json_;

	for (auto& [key, data] : rawData.items())
	{
		ItemBase::ItemData item;
		int id, ci;

		std::string keyName = "ID";
		if (data.contains(keyName))
			id = data[keyName].get<int>();
		else if (data.contains("Model"))
			id = data["Model"].get<int>();
		else continue;

		item.key = key;

		for (ci = 0; ci < _countof(TYPE_NAME); ++ci)
		{
			if (key.find(TYPE_NAME[ci]) != std::string::npos) break;
		}
		if (ci == _countof(TYPE_NAME)) continue;
		item.type = ci;

		keyName = "Model";
		if (data.contains(keyName))
			item.model = data[keyName].get<int>();

		keyName = "Scale";
		if (data.contains(keyName))
		{
			if (data[keyName].is_array() && data[keyName].size() == 3)
			{
				item.scale = Vector3(
					data[keyName][0].get<float>(),
					data[keyName][1].get<float>(),
					data[keyName][2].get<float>());
			}
			else
			{
				item.scale = data[keyName].get<float>();
			}
		}

		keyName = "Offset";
		if (data.contains(keyName))
		{
			if (data[keyName].is_array() && data[keyName].size() == 3)
			{
				item.offset = Vector3(
					data[keyName][0].get<float>(),
					data[keyName][1].get<float>(),
					data[keyName][2].get<float>());
			}
			else
			{
				item.offset = data[keyName].get<float>();
			}
		}

		keyName = "Muzzle";
		if (data.contains(keyName))
		{
			if (data[keyName].is_array() && data[keyName].size() == 3)
			{
				item.muzzle = Vector3(
					data[keyName][0].get<float>(),
					data[keyName][1].get<float>(),
					data[keyName][2].get<float>());
			}
			else
			{
				item.muzzle = data[keyName].get<float>();
			}
		}

		keyName = "Sight";
		if (data.contains(keyName))
		{
			if (data[keyName].is_array() && data[keyName].size() == 3)
			{
				item.sight = Vector3(
					data[keyName][0].get<float>(),
					data[keyName][1].get<float>(),
					data[keyName][2].get<float>());
			}
			else
			{
				item.sight = data[keyName].get<float>();
			}
		}

		keyName = "SoundEffect";
		if (data.contains(keyName))
			item.soundEffect = data[keyName].get<int>();

		if (!data.contains("Slot")) continue;
		auto slot = data["Slot"].get<std::string>();
		for (ci = 0; ci < _countof(SLOT_NAME); ++ci)
		{
			if (slot.find(SLOT_NAME[ci]) != std::string::npos) break;
		}
		if (ci == _countof(SLOT_NAME)) continue;
		item.slot = ci;

		if (data.contains("Category"))
		{
			auto category = data["Category"].get<std::string>();
			for (ci = 0; ci < _countof(CATEGORY_NAME) - 1; ++ci)
			{
				if (category.find(CATEGORY_NAME[ci]) != std::string::npos) break;
			}
			item.category = ci;
		}
		else
		{
			ci = _countof(CATEGORY_NAME) - 1;
			item.category = ci;
		}

		keyName = "Dexterity";
		if (data.contains(keyName))
			item.dexterity = data[keyName].get<int>();

		keyName = "Price";
		if (data.contains(keyName))
			item.price = data[keyName].get<int>();

		keyName = "Movement";
		if (data.contains(keyName))
			item.movement = data[keyName].get<float>();

		keyName = "SprintTrans";
		if (data.contains(keyName))
			item.sprintTrans = data[keyName].get<float>();

		keyName = "OneHanded";
		if (data.contains(keyName))
			item.oneHanded = data[keyName].get<bool>();

		keyName = "FireMode";
		if (data.contains(keyName))
			item.fireMode = data[keyName].get<std::vector<int>>();

		keyName = "Chambering";
		if (data.contains(keyName))
			item.chambering = data[keyName].get<int>();

		keyName = "Damage";
		if (data.contains(keyName))
			item.damage = data[keyName].get<float>();

		keyName = "Penetration";
		if (data.contains(keyName))
			item.penetration = data[keyName].get<int>();

		keyName = "Shots";
		if (data.contains(keyName))
			item.shots = data[keyName].get<int>();

		keyName = "ClipSize";
		if (data.contains(keyName))
			item.clipSize = data[keyName].get<int>();

		keyName = "ReserveClip";
		if (data.contains(keyName))
			item.reserve = item.clipSize * data[keyName].get<int>();

		keyName = "DispersionRad";
		if (data.contains(keyName))
			item.dispersionRad = data[keyName].get<float>();

		keyName = "RPM";
		if (data.contains(keyName))
		{
			item.fireRate.clear();

			if (data[keyName].is_array() && data[keyName].size() <= 2)
			{
				for (auto& rpm : data[keyName])
				{
					item.fireRate.emplace_back(60.0f / rpm.get<float>());
				}
			}
			else
			{
				item.fireRate.emplace_back(60.0f / data[keyName].get<float>());
			}
		}

		keyName = "Velocity";
		if (data.contains(keyName))
			item.velocity = data[keyName].get<float>();

		keyName = "ReloadTime";
		if (data.contains(keyName))
			item.reloadTime = data[keyName].get<float>();

		keyName = "RecoilKick";
		if (data.contains(keyName))
		{
			if (data[keyName].is_array() && data[keyName].size() == 3)
			{
				item.recoilKick = Vector3(
					data[keyName][0].get<float>(),
					data[keyName][1].get<float>(),
					data[keyName][2].get<float>());
			}
		}

		keyName = "RecoilShake";
		if (data.contains(keyName))
		{
			if (data[keyName].is_array() && data[keyName].size() == 3)
			{
				item.recoilShake = Vector3(
					data[keyName][0].get<float>(),
					data[keyName][1].get<float>(),
					data[keyName][2].get<float>());
			}
		}

		keyName = "Zoom";
		if (data.contains(keyName))
			item.zoom = data[keyName].get<float>();

		keyName = "AimDown";
		if (data.contains(keyName))
			item.aimDown = data[keyName].get<float>();

		keyName = "DrawTime";
		if (data.contains(keyName))
			item.drawTime = data[keyName].get<float>();

		keyName = "Loudness";
		if (data.contains(keyName))
			item.loudness = data[keyName].get<float>();

		keyName = "Script";
		if (data.contains(keyName))
		{
			auto tmp = data[keyName].get<int>();

			if (MathUtil::Within(tmp, 0, static_cast<int>(script_.size()) - 1))
			{
				item.script = tmp;
			}
		}

		auto [it, ok] = data_.emplace(id, item);

		slotData_[(SLOT)item.slot].emplace(id, &it->second);
	}
}

void ItemManager::_LoadDesc()
{
	auto& rawData = ResourceManager::GetInstance().Reload(ResourceManager::SRC::JSON_ITEMDESCS).json_;

	for (auto& [key, value] : data_)
	{
		if (rawData.contains(value.key))
		{
			auto& data = rawData[value.key];

			if (data.contains("Name"))
				value.name = Utility::UTF8toSJIS(
					data["Name"].get<std::string>());

			if (data.contains("Description"))
				value.description = Utility::UTF8toSJIS(
					data["Description"].get<std::string>());

			value.viewCategory = CATEGORY_NAME_JP[value.category];
		}
	}
}
