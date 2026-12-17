#pragma once
#include <array>
#include <map>
#include <memory>
#include <vector>
#include <DxLib.h>
#include "../Common/Geometry.h"
#include "Gamepad.h"

class InputManager
{
public:
	/// シングルトン
	static void CreateInstance(int pad_max) { if (instance_ == nullptr) instance_ = new InputManager(pad_max); }
	static InputManager& GetInstance() { return *instance_; }
	static void DeleteInstance() { if (instance_ != nullptr) delete instance_; instance_ = nullptr; }

private:
	/// シングルトン
	static InputManager* instance_;

	InputManager(int pad_max);
	~InputManager() {}

	InputManager(const InputManager&) = delete;
	InputManager& operator=(const InputManager&) = delete;
	InputManager(InputManager&&) = delete;
	InputManager& operator=(InputManager&&) = delete;

public:
	static constexpr float MOUSE_SENSITIVITY = 0.07f;
	static constexpr float PAD_POINTER_SENSITIVITY = 320.0f;
	static constexpr float PAD_POINTER_REEL_SPEED = PAD_POINTER_SENSITIVITY * 1.5f;

	enum class TAGS
	{
		NONE,

		DEBUG,

		SYSTEM_OK,
		SYSTEM_NG,
		SYSTEM_PAUSE,

		INTERACT,

		MOVE_BACK,
		MOVE_DOWN,
		MOVE_FRONT,
		MOVE_LEFT,
		MOVE_RIGHT,
		MOVE_UP,

		VIEW_UP,
		VIEW_DOWN,
		VIEW_LEFT,
		VIEW_RIGHT,
		VIEW_CHANGE_MODE,
		VIEW_SWITCH_SIDE,

		JUMP,
		SPRINT,

		ATTACK_MAIN,
		ATTACK_SUB,
		ATTACK_SPECIAL,

		RELOAD,
		ATTACK_CHANGE,
		WEAPON_SWITCH_F,
		WEAPON_SWITCH_R,

		END
	};

	enum class UNLOCK
	{
		DOWN,
		UP,
		NNOW_UP,
		MAX
	};

	enum class MOUSE_POINTER
	{
		FREE,
		PADCTRL,
		LOCK,
		MAX
	};

	using KEY_STATE_ARRAY = std::array<char, 256ULL>;
	// 欠番 + Dxライブラリの8ボタン + マウスホイール上下 = 11スロット
	using MOUSE_STATE_ARRAY = std::array<int, 11ULL>;

	using PAD_MAP_ARRAY = std::array<Gamepad::PAD_INPUT, 2ULL>;
	using KEY_MAP_ARRAY = std::array<int, 2ULL>;

	struct INPUT_MAP
	{
		PAD_MAP_ARRAY padMap;
		KEY_MAP_ARRAY keyMap;
		int mouse;
	};

	void Update();
	bool Release();

	const bool GetMouseVisibility() const;
	MOUSE_POINTER GetMousePointerMode() const { return mousePtrMode_; }
	void SetMousePointerMode(MOUSE_POINTER mode);

	void AddorReplaceMap(int padNum, TAGS tag, INPUT_MAP map);
	void AddMap(int padNum, TAGS tag, INPUT_MAP map);
	void ReplaceMap(int padNum, TAGS tag, INPUT_MAP map);

	void ReplacePadMap(int padNum, TAGS tag, PAD_MAP_ARRAY replace);
	void ReplacePadMap(int padNum, TAGS tag, Gamepad::PAD_INPUT replace, size_t index);

	void ReplaceKeyMap(int padNum, TAGS tag, KEY_MAP_ARRAY replace);
	void ReplaceKeyMap(int padNum, TAGS tag, int replace, size_t index);

	int CheckNowMap(int padNum, TAGS tag, bool include_mouse = true, bool lock_cond = true) const;
	int CheckPrevMap(int padNum, TAGS tag, bool include_mouse = true, bool lock_cond = true) const;
	bool CheckDownMap(int padNum, TAGS tag, bool include_mouse = true, bool lock_cond = true) const;
	bool CheckUpMap(int padNum, TAGS tag, bool include_mouse = true, bool lock_cond = true) const;

	bool CheckNowKey(int DxLib_KEYcode) const;
	bool CheckPrevKey(int DxLib_KEYcode) const;
	bool CheckDownKey(int DxLib_KEYcode) const;
	bool CheckUpKey(int DxLib_KEYcode) const;

	float GetStickMult(int num) const { return gamepads_[num]->GetStickMult(); }

	// マウス系関数
	Vector2 GetMousePos() const; // マウスポインタの座標を取得
	float GetMouseSensitivity() const { return mouseSense_; }
	Vector2 GetMouseMoveLength() const; // マウスポインタの移動距離(画面中央からの距離)を取得
	bool IsMouseMoved() const; // マウスポインタが移動したかどうか

	bool CheckNowMouse(int mouse_button_num) const;
	bool CheckPrevMouse(int mouse_button_num) const;
	bool CheckDownMouse(int mouse_button_num) const;
	bool CheckUpMouse(int mouse_button_num) const;
	
	int CheckNowMapMouse(int padNum, TAGS tag) const;
	int CheckPrevMapMouse(int padNum, TAGS tag) const;
	bool CheckDownMapMouse(int padNum, TAGS tag) const;
	bool CheckUpMapMouse(int padNum, TAGS tag) const;

	// 指定した番号のゲームパッドの接続状態を返す
	bool IsExistPad(int pad_num) const;
	// 指定されたタグのマップで入力取得を一時停止、unlock_condの条件を満たすと自動的に解除
	void LockMap(int padNum, TAGS tag, UNLOCK unlock_cond);

private:
	static constexpr int KEYBOARD_NUM = 0; // キーボード入力を割り当てる番号（添字）
	static constexpr int PAD_NUM_MIN = 1; // パッド番号の最低値
	static constexpr int KEY_MOUSE_POWER = 1000;

	const int PAD_NUM_MAX; // パッド番号の最大値

	std::vector<std::map<TAGS, INPUT_MAP>> inputMap_; // タグと入力マップの対応表
	std::vector<std::unique_ptr<Gamepad>> gamepads_; // Gamepad クラスのポインタ配列

	std::vector<std::map<TAGS, UNLOCK>> lockMap_;

	KEY_STATE_ARRAY nowKey_; // 現在のキー情報
	KEY_STATE_ARRAY prevKey_; // 直前のキー情報

	MOUSE_POINTER mousePtrMode_ = MOUSE_POINTER::FREE;
	float mouseSense_ = MOUSE_SENSITIVITY;

	Vector2 prevMousePos_; // マウスポインタの座標
	Vector2 nowMousePos_; // マウスポインタの座標

	MOUSE_STATE_ARRAY nowMouse_; // 現在のマウスボタン情報
	MOUSE_STATE_ARRAY prevMouse_; // 直前のマウスボタン情報

	void InitInputMap(); // 入力マップの初期設定

	void UpdateKey(); // キーボード更新
	void UpdateMouse(); // マウス更新
	void UpdatePad(); // ジョイパッド更新
	void UpdateMapLock(); // ジョイパッド更新
	
	bool InputBoundCheck(int padNum) const;

};
