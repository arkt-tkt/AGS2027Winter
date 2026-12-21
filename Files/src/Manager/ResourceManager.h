#pragma once
#include <list>
#include <map>
#include <memory>
#include <string>
#include "Resource.h"

class ResourceManager
{

public:
	// 明示的にインステンスを生成する
	static void CreateInstance() { if (instance_ == nullptr) { instance_ = new ResourceManager(); } }
	// 静的インスタンスの取得
	static ResourceManager& GetInstance() { return *instance_; }
	// 静的インスタンスの破棄
	static void DeleteInstance();

private:
	// 静的インスタンス
	static ResourceManager* instance_;

	// デフォルトコンストラクタをprivateにして、
	// 外部から生成できない様にする
	ResourceManager();
	~ResourceManager() = default;

	ResourceManager(const ResourceManager&) = delete;
	ResourceManager& operator=(const ResourceManager&) = delete;
	ResourceManager(ResourceManager&&) = delete;
	ResourceManager& operator=(ResourceManager&&) = delete;

public:
	// リソース名
	enum class SRC
	{
		NONE = -1,

		FONT_SYSTEM,
		FONT_GAME,
		FONT_GAME_S,

		IMAGE_LOGO = 10,
		IMAGE_TITLE,
		IMAGE_RING_T,
		IMAGE_RING_N,
		IMAGE_HEALTH,
		IMAGE_SHIELD,
		IMAGE_CREDIT,
		IMAGE_BALANCE,

		MODEL_STAGE = 20,
		MODEL_SKYDOME,
		MODEL_AMMO_CRATE,
		MODEL_GENERATOR,
		MODEL_VENDOR,
		MODEL_PLAYER,
		MODEL_ENEMY_RUSH,
		MODEL_ENEMY_ARMOR,
		MODEL_ENEMY_PUNCH,

		ANIME_UN_DEATH = 40,
		ANIME_PL_RF_IDLE,
		ANIME_PL_RF_DOWN,
		ANIME_PL_DRAW_WEAPON,

		ANIME_PL_RF_WALK_F,
		ANIME_PL_RF_WALK_FL,
		ANIME_PL_RF_WALK_FR,
		ANIME_PL_RF_WALK_L,
		ANIME_PL_RF_WALK_R,
		ANIME_PL_RF_WALK_B,
		ANIME_PL_RF_WALK_BL,
		ANIME_PL_RF_WALK_BR,

		ANIME_PL_RF_RUN_UPPER,
		ANIME_PL_RF_RUN_F,
		ANIME_PL_RF_RUN_FL,
		ANIME_PL_RF_RUN_FR,
		ANIME_PL_RF_RUN_L,
		ANIME_PL_RF_RUN_R,
		ANIME_PL_RF_RUN_B,
		ANIME_PL_RF_RUN_BL,
		ANIME_PL_RF_RUN_BR,
		ANIME_PL_RF_JUMP,
		ANIME_PL_RF_RELOAD,

		ANIME_PL_HG_IDLE,
		ANIME_PL_HG_DOWN,

		ANIME_EN_IDLE,
		ANIME_EN_MOVE,
		ANIME_EN_JUMP,
		ANIME_EN_PUNCH,
		
		BGM_GAME = 80,
		IGM_CP_ACTIVATE_0,
		IGM_CP_ACTIVATE_1,
		IGM_CP_ACTIVATE_2,
		IGM_CP_ACTIVATE_3,
		IGM_CP_ACTIVATE_4,

		SE_WINDOW_OPEN = 90,
		SE_WINDOW_CLOSE,
		SE_CONFIRM,
		SE_CANCEL,
		SE_CURSOR,
		SE_FOOTSTEP,
		SE_ENEMY_GROWL,
		SE_DRAW_START,
		SE_DRAW_END,
		SE_SWITCH_FIREMODE,
		SE_ATTACK_HIT,
		SE_BOLT_ACTION,
		SE_AMMO_OUT,
		SE_USE_RF,
		SE_USE_HG,
		SE_USE_AMR,
		SE_USE_SUPRESSED,
		
		SHADER_GAUSS = 110,
		SHADER_SCREEN,

		EFFEKSEER_BULLET = 115,
		EFFEKSEER_MUZZLE,

		JSON_SETTINGS = 120,
		JSON_ENEMIES,
		JSON_ITEMS,
		JSON_ITEMDESCS,
		JSON_PATHFIND,

		MODEL_WEAP_AR_SG553 = 130,
		MODEL_WEAP_AR_QBZ95,
		MODEL_WEAP_AR_MCX,
		MODEL_WEAP_SMG_COLT9MM = 130 + 10,
		MODEL_WEAP_SMG_MP5K,
		MODEL_WEAP_SG_GL06 = 130 + 20,
		MODEL_WEAP_SR_SCOUT = 130 + 30,
		MODEL_WEAP_SR_GM6,
		MODEL_WEAP_MG_M249 = 130 + 40,
		MODEL_WEAP_MG_MG3,
		MODEL_WEAP_HG_G17 = 130 + 50,
		MODEL_WEAP_HG_M1911,

		MODEL_BATT_STANDARD = 130 + 60,
		MODEL_AUXI_SHOT,

		MAX
	};

	// リソースファイルパス
	static const std::string PATH_RESOURCE;
	static const std::string PATH_SOUND;

	static const std::string PATH_FONT;
	static const std::string PATH_IMAGE;
	static const std::string PATH_MODEL;
	static const std::string PATH_MUSIC;
	static const std::string PATH_SE;
	static const std::string PATH_SHADER;
	static const std::string PATH_TEXT;
	static const std::string PATH_VE;

	// 初期化
	void Init();

	// 解放
	void UnLoad();

	// リソースのロード
	const Resource& Load(SRC src);

	// リソースの再ロード
	const Resource& Reload(SRC src);

	// リソースの複製ロード(モデル用)
	// @return 複製したモデルのハンドルID
	int LoadModelDuplicate(SRC src);

	// 全リソースの一括非同期ロード
	void LoadAllResourcesAsync();
	// 同期ロード専用リソースの一括ロード
	void LoadAllResourcesSyncOnly();

	// 読み込み済みのリソース表を返す
	const std::map<SRC, Resource&>& GetLoadedMap();

private:
	// リソース管理の対象
	std::map<SRC, std::unique_ptr<Resource>> resourcesMap_;

	// 読み込み済みリソース
	std::map<SRC, Resource&> loadedMap_;

	// フォント
	std::list<std::string> externalFontList_;

	// 読み込み失敗時用のダミー
	Resource dummy_;

	// 内部ロード
	Resource& _Load(SRC src);
	// OSに対するフォントの一時的読み込み
	void _LoadFontRes(Resource& res);

};