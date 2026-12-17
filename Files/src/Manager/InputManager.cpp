#include <algorithm>
#include "../Application.h"
#include "../Common/Geometry.h"
#include "../Common/MathUtil.h"
#include "FPSManager.h"
#include "InputManager.h"

InputManager* InputManager::instance_ = nullptr;


InputManager::InputManager(int pad_max)
	:
	PAD_NUM_MAX(MathUtil::Clamp(pad_max, 0, DX_INPUT_PAD16) + PAD_NUM_MIN)
{
	// inputMap_[0]はキーボード操作専用としてデバッグで使う
	inputMap_.resize(PAD_NUM_MAX);

	// gamepads_[0]は未使用とする（inputMap_と数を合わせるため）
	// ゲーム側が想定している最大プレイ人数分の領域を確保しておく
	gamepads_.resize(PAD_NUM_MAX);
	lockMap_.resize(PAD_NUM_MAX);

	// キー入力の状態を初期化
	nowKey_.fill(false);
	prevKey_.fill(false);

	// DxLib上ではゲームパッドは1から始まる
	for (int i = PAD_NUM_MIN; i < gamepads_.size(); ++i)
	{
		gamepads_[i] = std::make_unique<Gamepad>(i);
	}

	SetMousePointerMode(MOUSE_POINTER::FREE);

	InitInputMap();

	Update();
}

void InputManager::Update()
{
	UpdateKey();
	
	UpdateMouse();

	UpdatePad();

	UpdateMapLock();
}

bool InputManager::Release()
{
	inputMap_.clear();
	gamepads_.clear();
	lockMap_.clear();

	return true;
}

const bool InputManager::GetMouseVisibility() const
{
	return mousePtrMode_ != MOUSE_POINTER::LOCK;
}

void InputManager::SetMousePointerMode(MOUSE_POINTER mode)
{
	switch (mode)
	{
	case MOUSE_POINTER::FREE:
	case MOUSE_POINTER::PADCTRL:
		SetMouseDispFlag(true);

		break;
	default:
		SetMouseDispFlag(false);

		nowMousePos_ = { Application::RESOLUTION_WIDTH / 2, Application::RESOLUTION_HEIGHT / 2 };
		SetMousePoint(Application::RESOLUTION_WIDTH / 2, Application::RESOLUTION_HEIGHT / 2);

		break;
	}

	mousePtrMode_ = mode;
}

void InputManager::AddorReplaceMap(int padNum, TAGS tag, INPUT_MAP map)
{
	if (!InputBoundCheck(padNum)) return;

	inputMap_[padNum][tag] = map;
}

void InputManager::AddMap(int padNum, TAGS tag, INPUT_MAP map)
{
	if (!InputBoundCheck(padNum)) return;

	if (inputMap_[padNum].find(tag) != inputMap_[padNum].end()) return;

	inputMap_[padNum].emplace(tag, map);
}

void InputManager::ReplaceMap(int padNum, TAGS tag, INPUT_MAP map)
{
	if (!InputBoundCheck(padNum)) return;

	auto it = inputMap_[padNum].find(tag);

	if (it != inputMap_[padNum].end())
		(*it).second = map;
}

void InputManager::ReplacePadMap(int padNum, TAGS tag, PAD_MAP_ARRAY replace)
{
	if (!InputBoundCheck(padNum)) return;

	auto it = inputMap_[padNum].find(tag);

	if (it != inputMap_[padNum].end())
		(*it).second.padMap = replace;
}

void InputManager::ReplacePadMap(int padNum, TAGS tag, Gamepad::PAD_INPUT replace, size_t index)
{
	if (!InputBoundCheck(padNum)) return;

	auto it = inputMap_[padNum].find(tag);

	if (it != inputMap_[padNum].end())
		(*it).second.padMap[index] = replace;
}

void InputManager::ReplaceKeyMap(int padNum, TAGS tag, KEY_MAP_ARRAY replace)
{
	if (!InputBoundCheck(padNum)) return;

	auto it = inputMap_[padNum].find(tag);

	if (it != inputMap_[padNum].end())
		(*it).second.keyMap = replace;
}

void InputManager::ReplaceKeyMap(int padNum, TAGS tag, int replace, size_t index)
{
	if (!InputBoundCheck(padNum)) return;

	auto it = inputMap_[padNum].find(tag);

	if (it != inputMap_[padNum].end())
		(*it).second.keyMap[index] = replace;
}

int InputManager::CheckNowMap(int padNum, TAGS tag, bool include_mouse, bool lock_cond) const
{
	if (!InputBoundCheck(padNum)) return false;

	if (lockMap_[padNum].find(tag) != lockMap_[padNum].end() &&
		lock_cond) return false;

	auto it = inputMap_[padNum].find(tag);

	if (it != inputMap_[padNum].end())
	{
		int p1 = 0, p2 = 0;
		if (padNum > KEYBOARD_NUM)
		{
			p1 = gamepads_[padNum]->NowButton((*it).second.padMap[0]);
			p2 = gamepads_[padNum]->NowButton((*it).second.padMap[1]);
		}
		auto k1 = CheckNowKey((*it).second.keyMap[0]) ? KEY_MOUSE_POWER : 0;
		auto k2 = CheckNowKey((*it).second.keyMap[1]) ? KEY_MOUSE_POWER : 0;

		auto m = include_mouse && CheckNowMouse((*it).second.mouse) ? KEY_MOUSE_POWER : 0;
		return (std::max)({ p1, p2, k1, k2, m });
	}

	return 0;
}

int InputManager::CheckPrevMap(int padNum, TAGS tag, bool include_mouse, bool lock_cond) const
{
	if (!InputBoundCheck(padNum)) return false;

	if (lockMap_[padNum].find(tag) != lockMap_[padNum].end() &&
		lock_cond) return false;

	auto it = inputMap_[padNum].find(tag);

	if (it != inputMap_[padNum].end())
	{
		int p1 = 0, p2 = 0;
		if (padNum > KEYBOARD_NUM)
		{
			p1 = gamepads_[padNum]->PrevButton((*it).second.padMap[0]);
			p2 = gamepads_[padNum]->PrevButton((*it).second.padMap[1]);
		}
		auto k1 = CheckPrevKey((*it).second.keyMap[0]) ? KEY_MOUSE_POWER : 0;
		auto k2 = CheckPrevKey((*it).second.keyMap[1]) ? KEY_MOUSE_POWER : 0;

		auto m = include_mouse && CheckPrevMouse((*it).second.mouse) ? KEY_MOUSE_POWER : 0;
		return (std::max)({ p1, p2, k1, k2, m });
	}

	return 0;
}

bool InputManager::CheckDownMap(int padNum, TAGS tag, bool include_mouse, bool lock_cond) const
{
	if (!InputBoundCheck(padNum)) return false;

	auto it = inputMap_[padNum].find(tag);

	if (it != inputMap_[padNum].end())
	{
		return !CheckPrevMap(padNum, tag, include_mouse, lock_cond) &&
			CheckNowMap(padNum, tag, include_mouse, lock_cond);
	}

	return false;
}

bool InputManager::CheckUpMap(int padNum, TAGS tag, bool include_mouse, bool lock_cond) const
{
	if (!InputBoundCheck(padNum)) return false;

	auto it = inputMap_[padNum].find(tag);

	if (it != inputMap_[padNum].end())
	{
		return CheckPrevMap(padNum, tag, include_mouse, lock_cond) &&
			!CheckNowMap(padNum, tag, include_mouse, lock_cond);
	}

	return false;
}

bool InputManager::CheckNowKey(int d) const
{
	return nowKey_[d];
}

bool InputManager::CheckPrevKey(int d) const
{
	return prevKey_[d];
}

bool InputManager::CheckDownKey(int d) const
{
	return CheckNowKey(d) && !CheckPrevKey(d);
}

bool InputManager::CheckUpKey(int d) const
{
	return !CheckNowKey(d) && CheckPrevKey(d);
}

Vector2 InputManager::GetMousePos() const
{
	return nowMousePos_;
}

Vector2 InputManager::GetMouseMoveLength() const
{
	return Vector2(
		nowMousePos_.x - Application::RESOLUTION_WIDTH / 2,
		nowMousePos_.y - Application::RESOLUTION_HEIGHT / 2);
}

bool InputManager::IsMouseMoved() const
{
	return nowMousePos_ != prevMousePos_;
}

bool InputManager::CheckNowMouse(int mouse_button_num) const
{
	return nowMouse_[mouse_button_num];
}

bool InputManager::CheckPrevMouse(int mouse_button_num) const
{
	return prevMouse_[mouse_button_num];
}

bool InputManager::CheckDownMouse(int mouse_button_num) const
{
	return nowMouse_[mouse_button_num] && !prevMouse_[mouse_button_num];
}

bool InputManager::CheckUpMouse(int mouse_button_num) const
{
	return !nowMouse_[mouse_button_num] && prevMouse_[mouse_button_num];
}

int InputManager::CheckNowMapMouse(int padNum, TAGS tag) const
{
	if (!InputBoundCheck(padNum)) return false;

	auto it = inputMap_[padNum].find(tag);

	if (it != inputMap_[padNum].end())
	{
		auto m = CheckNowMouse((*it).second.mouse) ? KEY_MOUSE_POWER : 0;
		return m;
	}

	return 0;
}

int InputManager::CheckPrevMapMouse(int padNum, TAGS tag) const
{
	if (!InputBoundCheck(padNum)) return false;

	auto it = inputMap_[padNum].find(tag);

	if (it != inputMap_[padNum].end())
	{
		auto m = CheckPrevMouse((*it).second.mouse) ? KEY_MOUSE_POWER : 0;
		return m;
	}

	return 0;
}

bool InputManager::CheckDownMapMouse(int padNum, TAGS tag) const
{
	if (!InputBoundCheck(padNum)) return false;

	auto it = inputMap_[padNum].find(tag);

	if (it != inputMap_[padNum].end())
	{
		return !CheckPrevMapMouse(padNum, tag) &&
			CheckNowMapMouse(padNum, tag);
	}

	return false;
}

bool InputManager::CheckUpMapMouse(int padNum, TAGS tag) const
{
	if (!InputBoundCheck(padNum)) return false;

	auto it = inputMap_[padNum].find(tag);

	if (it != inputMap_[padNum].end())
	{
		return CheckPrevMapMouse(padNum, tag) &&
			!CheckNowMapMouse(padNum, tag);
	}

	return false;
}

bool InputManager::IsExistPad(int pad_num) const
{
	// 0～9：接続あり、-1：接続なし
	return gamepads_.at(pad_num)->GetPadTypeNumber() >= 0;
}

void InputManager::LockMap(int padNum, TAGS tag, UNLOCK unlock_cond)
{
	if (lockMap_[padNum].find(tag) != lockMap_[padNum].end())
		return;

	lockMap_[padNum].emplace(tag, unlock_cond);
}

void InputManager::InitInputMap()
{
	// 入力マップの初期化はここで
	using btn = Gamepad::PAD_INPUT;

	InputManager::PAD_MAP_ARRAY nullBtns = { btn::NONE, btn::NONE };
	InputManager::KEY_MAP_ARRAY nullKeys = { 0x00, 0x00 };

	AddorReplaceMap(0, TAGS::DEBUG,
		{ nullBtns, { KEY_INPUT_INSERT, 0x00 } });

	for (int i = DX_INPUT_PAD1; i <= DX_INPUT_PAD16; ++i)
	{
		if (i > PAD_NUM_MAX) break;

		AddorReplaceMap(i, TAGS::MOVE_UP,
			{ { btn::LSTICK_U, btn::NONE }, { KEY_INPUT_W, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::MOVE_DOWN,
			{ { btn::LSTICK_D, btn::NONE }, { KEY_INPUT_S, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::MOVE_LEFT,
			{ { btn::LSTICK_L, btn::NONE }, { KEY_INPUT_A, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::MOVE_RIGHT,
			{ { btn::LSTICK_R, btn::NONE }, { KEY_INPUT_D, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::VIEW_UP,
			{ { btn::RSTICK_U, btn::NONE }, { KEY_INPUT_UP, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::VIEW_DOWN,
			{ { btn::RSTICK_D, btn::NONE }, { KEY_INPUT_DOWN, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::VIEW_LEFT,
			{ { btn::RSTICK_L, btn::NONE }, { KEY_INPUT_LEFT, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::VIEW_RIGHT,
			{ { btn::RSTICK_R, btn::NONE }, { KEY_INPUT_RIGHT, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::VIEW_CHANGE_MODE,
			{ { btn::BUTTON_R3, btn::NONE }, { KEY_INPUT_C, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::VIEW_SWITCH_SIDE,
			{ { btn::DPAD_L, btn::NONE }, { KEY_INPUT_TAB, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::SYSTEM_OK,
			{ { btn::BUTTON_START, btn::BUTTON_A }, { KEY_INPUT_RETURN, KEY_INPUT_SPACE }, 1 });

		AddorReplaceMap(i, TAGS::SYSTEM_NG,
			{ { btn::BUTTON_SELECT, btn::BUTTON_B }, { KEY_INPUT_ESCAPE, KEY_INPUT_BACK }, 2 });

		AddorReplaceMap(i, TAGS::SYSTEM_PAUSE,
			{ { btn::BUTTON_START, btn::NONE }, { KEY_INPUT_ESCAPE, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::INTERACT,
			{ { btn::BUTTON_RIGHT, btn::NONE }, { KEY_INPUT_E, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::JUMP,
			{ { btn::BUTTON_BOTTOM, btn::NONE }, { KEY_INPUT_SPACE, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::SPRINT,
			{ { btn::BUTTON_L3, btn::NONE }, { KEY_INPUT_LSHIFT, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::ATTACK_MAIN,
			{ { btn::BUTTON_R2, btn::NONE }, { KEY_INPUT_F, 0x00 }, 1 });

		AddorReplaceMap(i, TAGS::ATTACK_SUB,
			{ { btn::BUTTON_L2, btn::NONE }, { KEY_INPUT_Q, 0x00 }, 2 });

		AddorReplaceMap(i, TAGS::RELOAD,
			{ { btn::BUTTON_LEFT, btn::NONE }, { KEY_INPUT_R, 0x00 }, 0 });

		AddorReplaceMap(i, TAGS::ATTACK_CHANGE,
			{ { btn::DPAD_R, btn::NONE }, { KEY_INPUT_V, KEY_INPUT_B }, 3 });

		AddorReplaceMap(i, TAGS::WEAPON_SWITCH_F,
			{ { btn::BUTTON_R1, btn::NONE }, { KEY_INPUT_1, 0x00 }, 10 });

		AddorReplaceMap(i, TAGS::WEAPON_SWITCH_R,
			{ { btn::BUTTON_L1, btn::NONE }, { KEY_INPUT_2, 0x00 }, 9 });
	}
}

void InputManager::UpdateKey()
{
	prevKey_ = nowKey_;
	GetHitKeyStateAll(nowKey_.data());
}

void InputManager::UpdateMouse()
{
	prevMousePos_ = nowMousePos_;

	int intX, intY;
	GetMousePoint(&intX, &intY);
	nowMousePos_ = { static_cast<float>(intX), static_cast<float>(intY) };

	switch (mousePtrMode_)
	{
	case MOUSE_POINTER::PADCTRL:
	{
		Vector2 vec;
		vec.y -= CheckNowMap(1, TAGS::MOVE_UP, false);
		vec.y += CheckNowMap(1, TAGS::MOVE_DOWN, false);
		vec.x -= CheckNowMap(1, TAGS::MOVE_LEFT, false);
		vec.x += CheckNowMap(1, TAGS::MOVE_RIGHT, false);

		vec *= GetStickMult(1) * PAD_POINTER_SENSITIVITY / Gamepad::DINPUT_STICK_MAX *
			FPSManager::GetInstance().GetDeltaTime<float>();

		intX = MathUtil::Clamp(intX + static_cast<int>(vec.x), 0, Application::RESOLUTION_WIDTH);
		intY = MathUtil::Clamp(intY + static_cast<int>(vec.y), 0, Application::RESOLUTION_HEIGHT);
		SetMousePoint(intX, intY);
		break;
	}
	case MOUSE_POINTER::LOCK:
		SetMousePoint(Application::RESOLUTION_WIDTH / 2, Application::RESOLUTION_HEIGHT / 2);
		break;
	}

	prevMouse_ = nowMouse_;
	nowMouse_ = {};

	// マウスボタンの入力状態を取得（各ビット毎に入力情報が入る）
	auto mb = GetMouseInput();
	
	int index = 0;
	nowMouse_[index] = false;
	for (int digit = MOUSE_INPUT_LEFT; digit <= MOUSE_INPUT_8; digit *= 2)
	{
		nowMouse_[++index] = mb & digit;
	}

	int mr = GetMouseWheelRotVol();
	if (mr > 0)
	{
		nowMouse_[++index] = mr;
		nowMouse_[++index] = 0;
	}
	else if (mr < 0)
	{
		nowMouse_[++index] = 0;
		nowMouse_[++index] = -mr;
	}
}

void InputManager::UpdatePad()
{
	// ゲームパッドの状態を更新
	// ※gamepads_[0]はnullptrなので接触しないように注意
	for (int i = PAD_NUM_MIN; i < gamepads_.size(); ++i)
	{
		gamepads_[i]->Update();
	}
}

void InputManager::UpdateMapLock()
{
	// マップロック解除処理
	for (int i = 0; i < lockMap_.size(); ++i)
	{
		auto& pad = lockMap_[i];

		for (auto it = pad.begin(); it != pad.end(); )
		{
			auto& [map, cond] = (*it);

			switch (cond)
			{
			case UNLOCK::DOWN:
				if (InputManager::CheckDownMap(i, map, true, false))
				{
					it = pad.erase(it);
					continue;
				}
				break;
			case UNLOCK::UP:
				if (InputManager::CheckUpMap(i, map, true, false))
				{
					it = pad.erase(it);
					continue;
				}
				break;
			case UNLOCK::NNOW_UP:
				if (!InputManager::CheckNowMap(i, map, true, false) ||
					InputManager::CheckUpMap(i, map, true, false))
				{
					it = pad.erase(it);
					continue;
				}
			}

			++it;
		}
	}
}

bool InputManager::InputBoundCheck(int padNum) const
{
	return padNum >= KEYBOARD_NUM && padNum < PAD_NUM_MAX;
}
