#pragma once
#include <map>
#include <string>
#include "../Object/Actor/Item/ItemBase.h"
#include "../Object/Actor/Character/CharacterBase3D.h"

class ItemManager
{
public:
	// シングルトン
	static void CreateInstance()
	{
		if (instance_ == nullptr)
			instance_ = new ItemManager();
	}

	static ItemManager& GetInstance()
	{
		if (instance_ == nullptr)
			instance_ = new ItemManager();
		return *instance_;
	}

	static void DeleteInstance()
	{
		if (instance_ != nullptr)
			delete instance_;
		instance_ = nullptr;
	}

private:
	// インスタンス
	static ItemManager* instance_;

	// シングルトン
	ItemManager(const ItemManager&) = delete;
	ItemManager& operator=(const ItemManager&) = delete;
	ItemManager(ItemManager&&) = delete;
	ItemManager& operator=(ItemManager&&) = delete;

	// コンストラクタ
	ItemManager() {}
	// デストラクタ
	virtual ~ItemManager() {}

public:
	enum class TYPE : int
	{
		WEAP = 0,
		THRO,
		BATT,
		AUXI,
	};

	static constexpr const char* TYPE_NAME[] =
	{
		"Weap_", "Thro_", "Batt_", "Auxi_"
	};

	static constexpr const char* CATEGORY_NAME[] =
	{
		"AR", "SMG", "SG", "SR", "MG", "HG", "Other"
	};
	static constexpr const char* CATEGORY_NAME_JP[] =
	{
		"アサルトライフル", "サブマシンガン", "ショットガン",
		"スナイパーライフル", "マシンガン", "ハンドガン", "その他"
	};

	enum class SLOT : int
	{
		NONE = -1,
		PRIMARY,
		SECONDARY,
		BATTERY,
		AUXILIARY,
	};

	static constexpr const char* SLOT_NAME[] =
	{
		"Primary", "Secondary", "Battery", "Auxiliary"
	};

	void LoadItemData();
	const std::map<int, ItemBase::ItemData>& GetItemsData() const { return data_; }
	ItemBase::ItemData GetItemData(const std::string& name) const;
	const std::map<int, ItemBase::ItemData*>& GetSlotItemsData(SLOT slot) const;

	const CharacterBase3D::StatEffects& GetScriptData(int num) const;

private:
	std::map<int, ItemBase::ItemData> data_;
	std::map<SLOT, std::map<int, ItemBase::ItemData*>> slotData_;

	// 効果スクリプト(添え字アクセス必須のため、listは禁止)
	std::vector<CharacterBase3D::StatEffects> script_;

	// スクリプト(ハードコード)
	void _LoadScript();
	// 数値
	void _LoadValue();
	// 名称および説明文
	void _LoadDesc();

};