#include <DxLib.h>
#include "ResourceManager.h"

ResourceManager* ResourceManager::instance_ = nullptr;

const std::string ResourceManager::PATH_RESOURCE = "Data/";
const std::string ResourceManager::PATH_SOUND = PATH_RESOURCE + "Sound/";

const std::string ResourceManager::PATH_FONT = ResourceManager::PATH_RESOURCE + "Font/";
const std::string ResourceManager::PATH_IMAGE = ResourceManager::PATH_RESOURCE + "Image/";
const std::string ResourceManager::PATH_MODEL = ResourceManager::PATH_RESOURCE + "Model/";
const std::string ResourceManager::PATH_MUSIC = ResourceManager::PATH_SOUND + "Music/";
const std::string ResourceManager::PATH_SE = ResourceManager::PATH_SOUND + "SE/";
const std::string ResourceManager::PATH_SHADER = ResourceManager::PATH_RESOURCE + "Shader/";
const std::string ResourceManager::PATH_TEXT = ResourceManager::PATH_RESOURCE + "Text/";
const std::string ResourceManager::PATH_VE = ResourceManager::PATH_RESOURCE + "VE/";

ResourceManager::ResourceManager()
{
}

void ResourceManager::DeleteInstance()
{
	if (instance_ == nullptr) return;

	instance_->UnLoad();

	for (auto& res : instance_->resourcesMap_)
	{
		res.second->Release();
	}
	instance_->resourcesMap_.clear();

	delete instance_;
	instance_ = nullptr;
}

void ResourceManager::Init()
{
	// 推奨しませんが、どうしても使いたい方は
	using RES = Resource;
	using RES_T = RES::TYPE;

	std::unique_ptr<Resource> res;

	// 記述例
	//res = std::make_unique<RES>(RES_T::IMAGE, "Image.png");
	//resourcesMap_.emplace(SRC::IMAGE, std::move(res));

	// フォント
	res = std::make_unique<RES>(RES_T::DXFONT, "851ゴチカクット_50px_t5_AA.dft", 1);
	resourcesMap_.emplace(SRC::FONT_SYSTEM, std::move(res));
	res = std::make_unique<RES>(RES_T::DXFONT, "851ゴチカクット_32px_t5_AA.dft", 1);
	resourcesMap_.emplace(SRC::FONT_GAME, std::move(res));
	res = std::make_unique<RES>(RES_T::DXFONT, "851ゴチカクット_24px_t5_AA.dft", 1);
	resourcesMap_.emplace(SRC::FONT_GAME_S, std::move(res));
	
	// 画像
	res = std::make_unique<RES>(RES_T::IMAGE, "RingT.png");
	resourcesMap_.emplace(SRC::IMAGE_RING_T, std::move(res));
	res = std::make_unique<RES>(RES_T::IMAGE, "RingN.png");
	resourcesMap_.emplace(SRC::IMAGE_RING_N, std::move(res));
	res = std::make_unique<RES>(RES_T::IMAGE, "ハートの心電図のアイコン素材 1.png");
	resourcesMap_.emplace(SRC::IMAGE_HEALTH, std::move(res));
	res = std::make_unique<RES>(RES_T::IMAGE, "盾の線画アイコン.png");
	resourcesMap_.emplace(SRC::IMAGE_SHIELD, std::move(res));
	res = std::make_unique<RES>(RES_T::IMAGE, "コインの無料アイコン.png");
	resourcesMap_.emplace(SRC::IMAGE_CREDIT, std::move(res));
	res = std::make_unique<RES>(RES_T::IMAGE, "天秤アイコン1.png");
	resourcesMap_.emplace(SRC::IMAGE_BALANCE, std::move(res));
	
	// モデル
	res = std::make_unique<RES>(RES_T::MODEL, "Stage/fruzer-city/city.mv1");
	resourcesMap_.emplace(SRC::MODEL_STAGE, std::move(res));

	res = std::make_unique<RES>(RES_T::MODEL, "Stage/SkyDome/Skydome.mv1");
	resourcesMap_.emplace(SRC::MODEL_SKYDOME, std::move(res));

	res = std::make_unique<RES>(RES_T::MODEL, "Object/low-poly-ammo-can/source/ammo_can.mv1");
	resourcesMap_.emplace(SRC::MODEL_AMMO_CRATE, std::move(res));

	res = std::make_unique<RES>(RES_T::MODEL, "Object/low-poly-generator-v1.1/Generator.mv1");
	resourcesMap_.emplace(SRC::MODEL_GENERATOR, std::move(res));

	res = std::make_unique<RES>(RES_T::MODEL, "Object/terminal/source/Terminal_01.mv1");
	resourcesMap_.emplace(SRC::MODEL_VENDOR, std::move(res));
	
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Player/character.mv1");
	resourcesMap_.emplace(SRC::MODEL_PLAYER, std::move(res));

	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Enemy/Maynard/character.mv1");
	resourcesMap_.emplace(SRC::MODEL_ENEMY_RUSH, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Enemy/Parasite_L_Starkie/character.mv1");
	resourcesMap_.emplace(SRC::MODEL_ENEMY_ARMOR, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Enemy/Mutant/character.mv1");
	resourcesMap_.emplace(SRC::MODEL_ENEMY_PUNCH, std::move(res));

	// アニメーション
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/Falling_Back_Death.mv1");
	resourcesMap_.emplace(SRC::ANIME_UN_DEATH, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/rifle_aiming_idle.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_IDLE, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/rifle/Rifle Idle.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_DOWN, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/rifle/Rifle Pull Out.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_DRAW_WEAPON, std::move(res));

	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/walking.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_WALK_F, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/Walk_Forward_Left.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_WALK_FL, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/Walk_Forward_Right.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_WALK_FR, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/Strafe_Left.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_WALK_L, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/Strafe_Right.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_WALK_R, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/Walk_Backward.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_WALK_B, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/Walk_Backward_Left.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_WALK_BL, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/Walk_Backward_Right.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_WALK_BR, std::move(res));

	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/rifle/run/Rifle Run.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_RUN_UPPER, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/rifle/run/Run Forward.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_RUN_F, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/rifle/run/Run Forward Left.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_RUN_FL, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/rifle/run/Run Forward Right.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_RUN_FR, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/rifle/run/Run Left.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_RUN_L, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/rifle/run/Run Right.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_RUN_R, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/rifle/run/Run Backward.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_RUN_B, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/rifle/run/Run Backward Left.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_RUN_BL, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/rifle/run/Run Backward Right.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_RUN_BR, std::move(res));

	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/Rifle_Jump.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_JUMP, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/reloading.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_RF_RELOAD, std::move(res));

	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/Pistol Aim Idle.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_HG_IDLE, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/Pistol Idle.mv1");
	resourcesMap_.emplace(SRC::ANIME_PL_HG_DOWN, std::move(res));

	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/standing_idle.mv1");
	resourcesMap_.emplace(SRC::ANIME_EN_IDLE, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/Drunk_Run_Forward.mv1");
	resourcesMap_.emplace(SRC::ANIME_EN_MOVE, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/Jumping_Up.mv1");
	resourcesMap_.emplace(SRC::ANIME_EN_JUMP, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Chara/Animation/Mutant_Punch.mv1");
	resourcesMap_.emplace(SRC::ANIME_EN_PUNCH, std::move(res));

	// 背景音楽
	res = std::make_unique<RES>(RES_T::MUSIC, "異次元空間.ogg", 0.8f, true);
	resourcesMap_.emplace(SRC::BGM_GAME, std::move(res));

	// ゲーム内音楽
	const char* capPoint = "パソコンの電源を入れる.ogg";
	res = std::make_unique<RES>(RES_T::MUSIC, capPoint, 1.0f, true);
	resourcesMap_.emplace(SRC::IGM_CP_ACTIVATE_0, std::move(res));
	res = std::make_unique<RES>(RES_T::MUSIC, capPoint, 1.0f, true);
	resourcesMap_.emplace(SRC::IGM_CP_ACTIVATE_1, std::move(res));
	res = std::make_unique<RES>(RES_T::MUSIC, capPoint, 1.0f, true);
	resourcesMap_.emplace(SRC::IGM_CP_ACTIVATE_2, std::move(res));
	res = std::make_unique<RES>(RES_T::MUSIC, capPoint, 1.0f, true);
	resourcesMap_.emplace(SRC::IGM_CP_ACTIVATE_3, std::move(res));
	res = std::make_unique<RES>(RES_T::MUSIC, capPoint, 1.0f, true);
	resourcesMap_.emplace(SRC::IGM_CP_ACTIVATE_4, std::move(res));

	// 効果音
	res = std::make_unique<RES>(RES_T::SE, "メニューを開く4.mp3", 1.0f, false);
	resourcesMap_.emplace(SRC::SE_WINDOW_OPEN, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "メニューを開く2.mp3", 1.0f, false);
	resourcesMap_.emplace(SRC::SE_WINDOW_CLOSE, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "カーソル移動11.mp3", 1.0f, false);
	resourcesMap_.emplace(SRC::SE_CONFIRM, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "キャンセル2.mp3", 1.0f, false);
	resourcesMap_.emplace(SRC::SE_CANCEL, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "カーソル移動5.mp3", 1.0f, false);
	resourcesMap_.emplace(SRC::SE_CURSOR, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "革靴で歩く.mp3", 1.0f, true);
	resourcesMap_.emplace(SRC::SE_FOOTSTEP, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "ゾンビの声3.mp3", 1.2f, false);
	resourcesMap_.emplace(SRC::SE_ENEMY_GROWL, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "衣擦れ2.mp3", 1.0f, false);
	resourcesMap_.emplace(SRC::SE_DRAW_START, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "拳銃をチャッと構える.mp3", 0.6f, false);
	resourcesMap_.emplace(SRC::SE_DRAW_END, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "カーソル移動2.mp3", 1.0f, false);
	resourcesMap_.emplace(SRC::SE_SWITCH_FIREMODE, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "決定ボタンを押す38.mp3", 1.2f, false);
	resourcesMap_.emplace(SRC::SE_ATTACK_HIT, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "狙撃銃のボルトアクション.mp3", 1.0f, false);
	resourcesMap_.emplace(SRC::SE_BOLT_ACTION, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "拳銃の弾切れ.mp3", 0.7f, false);
	resourcesMap_.emplace(SRC::SE_AMMO_OUT, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "拳銃を撃つ.mp3", 1.0f, false);
	resourcesMap_.emplace(SRC::SE_USE_HG, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "狙撃銃発射.mp3", 1.0f, false);
	resourcesMap_.emplace(SRC::SE_USE_RF, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "大型狙撃銃を発射.mp3", 1.0f, false);
	resourcesMap_.emplace(SRC::SE_USE_AMR, std::move(res));
	res = std::make_unique<RES>(RES_T::SE, "ElevenLabs_MP5SD.mp3", 0.675f, false);
	resourcesMap_.emplace(SRC::SE_USE_SUPRESSED, std::move(res));
	
	// シェーダ
	res = std::make_unique<RES>(RES_T::PIXEL_SHADER, "GaussianCustom.pso", 2u);
	resourcesMap_.emplace(SRC::SHADER_GAUSS, std::move(res));
	res = std::make_unique<RES>(RES_T::PIXEL_SHADER, "ScreenEffect.pso", 3u);
	resourcesMap_.emplace(SRC::SHADER_SCREEN, std::move(res));

	// Effekseer
	res = std::make_unique<RES>(RES_T::EFFEKSEER, "BulletTrail/BulletTrail.efk");
	resourcesMap_.emplace(SRC::EFFEKSEER_BULLET, std::move(res));
	res = std::make_unique<RES>(RES_T::EFFEKSEER, "MuzzleFlash/MuzzleFlash.efk");
	resourcesMap_.emplace(SRC::EFFEKSEER_MUZZLE, std::move(res));
	
	// JSONファイル
	res = std::make_unique<RES>(RES_T::JSON, "Enemies.json");
	resourcesMap_.emplace(SRC::JSON_ENEMIES, std::move(res));
	res = std::make_unique<RES>(RES_T::JSON, "Items.json");
	resourcesMap_.emplace(SRC::JSON_ITEMS, std::move(res));
	res = std::make_unique<RES>(RES_T::JSON, "ItemDescs.json");
	resourcesMap_.emplace(SRC::JSON_ITEMDESCS, std::move(res));
	res = std::make_unique<RES>(RES_T::JSON, "PathFind.json");
	resourcesMap_.emplace(SRC::JSON_PATHFIND, std::move(res));
	
	// 武器モデル
	res = std::make_unique<RES>(RES_T::MODEL, "Weapon/sg553-assault-rifle/source/sg553.mv1");
	resourcesMap_.emplace(SRC::MODEL_WEAP_AR_SG553, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Weapon/qbz-95-low-poly/QBZ-95.mv1");
	resourcesMap_.emplace(SRC::MODEL_WEAP_AR_QBZ95, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Weapon/mcx-rattler-lt/mcx kitbash publish.mv1");
	resourcesMap_.emplace(SRC::MODEL_WEAP_AR_MCX, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Weapon/low-poly-colt-9mm/Colt 9mm.mv1");
	resourcesMap_.emplace(SRC::MODEL_WEAP_SMG_COLT9MM, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Weapon/low-poly-mp5k/mp5k.mv1");
	resourcesMap_.emplace(SRC::MODEL_WEAP_SMG_MP5K, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Weapon/low-poly-gl06/gl06.mv1");
	resourcesMap_.emplace(SRC::MODEL_WEAP_SG_GL06, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Weapon/low-poly_steyr_scout/steyr_scout.mv1");
	resourcesMap_.emplace(SRC::MODEL_WEAP_SR_SCOUT, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Weapon/gm6-lynx-low-poly/GM6 Lynx.mv1");
	resourcesMap_.emplace(SRC::MODEL_WEAP_SR_GM6, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Weapon/low-poly-m249-saw/m249.mv1");
	resourcesMap_.emplace(SRC::MODEL_WEAP_MG_M249, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Weapon/mg-3-low-poly/MG3.mv1");
	resourcesMap_.emplace(SRC::MODEL_WEAP_MG_MG3, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Weapon/low-poly-g17/G17.mv1");
	resourcesMap_.emplace(SRC::MODEL_WEAP_HG_G17, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Weapon/low-poly-m1911/M1911.mv1");
	resourcesMap_.emplace(SRC::MODEL_WEAP_HG_M1911, std::move(res));

	res = std::make_unique<RES>(RES_T::MODEL, "Weapon/low-poly-battery-unit/source/BatteryLP.mv1");
	resourcesMap_.emplace(SRC::MODEL_BATT_STANDARD, std::move(res));
	res = std::make_unique<RES>(RES_T::MODEL, "Weapon/syringe-gun/syringe_gun_low.mv1");
	resourcesMap_.emplace(SRC::MODEL_AUXI_SHOT, std::move(res));
}

void ResourceManager::UnLoad()
{
	for (auto& p : loadedMap_)
	{
		p.second.Release();
	}

	loadedMap_.clear();

	for (auto& str : externalFontList_)
	{
		RemoveFontResourceExA(str.c_str(), FR_PRIVATE, NULL);
	}

	externalFontList_.clear();
}

const Resource& ResourceManager::Load(SRC src)
{
	Resource& res = _Load(src);
	if (res.type_ == Resource::TYPE::NONE)
	{
		return dummy_;
	}
	return res;
}

const Resource& ResourceManager::Reload(SRC src)
{
	const auto& lPair = resourcesMap_.find(src);
	if (lPair == resourcesMap_.end())
	{
		return dummy_;
	}

	const auto& rPair = loadedMap_.find(src);
	if (rPair != loadedMap_.end())
	{
		rPair->second.Release();
		loadedMap_.erase(rPair);
	}

	const Resource& res = Load(src);
	return res;
}

int ResourceManager::LoadModelDuplicate(SRC src)
{
	Resource& res = _Load(src);
	if (res.type_ != Resource::TYPE::MODEL)
	{
		return -1;
	}

	int duId = MV1DuplicateModel(res.handleId_);
	res.duplicateModelIds_.push_back(duId);

	return duId;
}

void ResourceManager::LoadAllResourcesAsync()
{
	// 登録されている全リソースに対してロード処理を実行
	// (_Load 内部で実際にロード処理が走り、loadedMap_に格納されます)
	for (auto& pair : resourcesMap_)
	{
		if (pair.second->type_ == Resource::TYPE::DXFONT ||
			pair.second->type_ == Resource::TYPE::EFFEKSEER ||
			pair.second->type_ == Resource::TYPE::FONT ||
			pair.second->type_ == Resource::TYPE::JSON) continue;

		_Load(pair.first);
	}
}

void ResourceManager::LoadAllResourcesSyncOnly()
{
	for (auto& pair : resourcesMap_)
	{
		if (pair.second->type_ == Resource::TYPE::DXFONT ||
			pair.second->type_ == Resource::TYPE::EFFEKSEER ||
			pair.second->type_ == Resource::TYPE::FONT ||
			pair.second->type_ == Resource::TYPE::JSON) _Load(pair.first);
	}
}

const std::map<ResourceManager::SRC, Resource&>& ResourceManager::GetLoadedMap()
{
	return loadedMap_;
}

Resource& ResourceManager::_Load(SRC src)
{
	// ロード済みチェック
	const auto& lPair = loadedMap_.find(src);
	if (lPair != loadedMap_.end())
	{
		return *resourcesMap_.find(src)->second;
	}

	// リソース登録チェック
	const auto& rPair = resourcesMap_.find(src);
	if (rPair == resourcesMap_.end())
	{
		// 登録されていない
		return dummy_;
	}

	Resource& res = *rPair->second;

	// フォントデータ専用処理
	if (res.type_ == Resource::TYPE::FONT)
	{
		// フォントを一時的にOSへ読み込む
		_LoadFontRes(res);
	}

	// ロード処理
	res.Load();

	// 念のためコピーコンストラクタ
	loadedMap_.emplace(src, res);

	return res;
}

void ResourceManager::_LoadFontRes(Resource& res)
{
	bool osLoad = false;

	for (auto& str : externalFontList_)
	{
		if (str == res.path_)
		{
			osLoad = true;
			break;
		}
	}

	if (!osLoad)
	{
		std::string path = res.path_;

		// 一時的にフォントデータを追加する
		AddFontResourceExA(path.c_str(), FR_PRIVATE, NULL);

		externalFontList_.emplace_back(path);
	}
}
