#include <algorithm>
#include <cmath>
#include <DxLib.h>
#include "../Common/DxLibUtil.h"
#include "../Common/MathUtil.h"
#include "AudioManager.h"

AudioManager* AudioManager::instance_ = nullptr;

AudioManager::AudioManager()
{
	volumeBGM_ = 1.0f;
	volumeSE_ = 1.0f;
}

AudioManager::~AudioManager()
{
	// サウンドハンドルのメモリ管理は ResourceManager に完全移行したため、
	// ここでの DeleteSoundMem は行わずリストの初期化のみにします。
	soundMap_.clear();
}

void AudioManager::Register(ResourceManager::SRC src)
{
	auto& map = ResourceManager::GetInstance().GetLoadedMap();
	auto it = map.find(src);

	// ロードされていない場合はロード
	if (it == map.end())
	{
		ResourceManager::GetInstance().Load(src);

		it = map.find(src);
		if (it == map.end()) return;
	}

	// リソースが音楽以外の場合は処理しない
	if ((*it).second.type_ != Resource::TYPE::MUSIC &&
		(*it).second.type_ != Resource::TYPE::SE) return;

	// サウンドデータ作成
	SOUND_DATA data = {};
	data.handle = (*it).second.handleId_;
	data.type = (*it).second.type_;
	data.volMult = (*it).second.volumeMult_;
	data.playType = (*it).second.playType_;
	
	// 登録する前に、現在の設定音量を反映させる
	switch ((*it).second.type_)
	{
	case Resource::TYPE::MUSIC:
		ChangeVolumeSoundMem(SoundVolumeMult(volumeBGM_ * data.volMult), data.handle);
		break;
	case Resource::TYPE::SE:
		ChangeVolumeSoundMem(SoundVolumeMult(volumeSE_ * data.volMult), data.handle);
		break;
	}

	// 登録
	soundMap_[(*it).first] = data;
}

void AudioManager::RegisterAll()
{
	auto& map = ResourceManager::GetInstance().GetLoadedMap();

	for (auto& [key, value] : map)
	{
		// リソースが音楽以外の場合は処理しない
		if (value.type_ == Resource::TYPE::MUSIC ||
			value.type_ == Resource::TYPE::SE)
		{
			// サウンドデータ作成
			SOUND_DATA data = {};
			data.handle = value.handleId_;
			data.type = value.type_;
			data.volMult = value.volumeMult_;
			data.playType = value.playType_;

			soundMap_[key] = data;
		}
	}

	// 一括登録が終わった直後に、現在の設定音量を適用する
	ApplyBGMVolume();
	ApplySEVolume();
}

void AudioManager::Set3DListenerPos(const Vector3& pos, const Vector3& front, const Vector3& up)
{
	Set3DSoundListenerPosAndFrontPosAndUpVec(Vec3ToVEC(pos), Vec3ToVEC(front), Vec3ToVEC(up));

	listenerPos_ = pos;
	listenerFront_ = front;
	listenerUp_ = up;
}

void AudioManager::Update()
{
	for (auto& sound : soundMap_)
	{
		if (sound.second.use3d)
		{
			if (CheckSoundMem(sound.second.handle))
			{
				bool isLeft = false;

				auto right = Cross(listenerFront_, listenerUp_);

				auto vec = (sound.second.pos - listenerPos_).Normalized();

				auto pan = MathUtil::Round(Dot(vec, right) * 255.0f);

				ChangePanSoundMem(sound.second.handle, pan);

				auto len = (sound.second.pos - listenerPos_).Length();

				auto vol = (std::max)((sound.second.range - len) / sound.second.range, 0.0f);

				ChangeVolumeSoundMem(SoundVolumeMult(volumeBGM_ * sound.second.volMult * vol), sound.second.handle);
			}
			else
			{
				ChangePanSoundMem(sound.second.handle, 0);

				sound.second.use3d = false;
				sound.second.pos = Vector3();
				sound.second.range = 0.0f;
			}
		}
	}
}

void AudioManager::Play(ResourceManager::SRC src, int play_from_top, float play_speed)
{
	if (play_speed < 0.0f) return;

	auto it = soundMap_.find(src);
	if (it == soundMap_.end()) return;

	_Play(it, play_speed, play_from_top);
}

void AudioManager::Play3D(ResourceManager::SRC src, const Vector3& pos, float range, int play_from_top, float play_speed)
{
	if (play_speed < 0.0f) return;

	auto it = soundMap_.find(src);
	if (it == soundMap_.end()) return;

	(*it).second.use3d = true;
	(*it).second.pos = pos;
	(*it).second.range = range;

	_Play(it, play_speed, play_from_top);
}

void AudioManager::Stop(ResourceManager::SRC src)
{
	auto it = soundMap_.find(src);
	if (it == soundMap_.end()) return;

	if (CheckSoundMem((*it).second.handle))
	{
		StopSoundMem((*it).second.handle);
	}
}

float AudioManager::GetBGMVolume() const
{
	return volumeBGM_;
}

void AudioManager::SetBGMVolume(float value)
{
	volumeBGM_ = value;
	ApplyBGMVolume();
}

float AudioManager::GetSEVolume() const
{
	return volumeSE_;
}

void AudioManager::SetSEVolume(float value)
{
	volumeSE_ = value;
	ApplySEVolume();
}

int AudioManager::GetBGMVolumeLevel() const
{
	return ValueToLevel(volumeBGM_);
}

void AudioManager::SetBGMVolumeLevel(int level)
{
	volumeBGM_ = LevelToValue(level);
	ApplyBGMVolume();
}

int AudioManager::GetSEVolumeLevel() const
{
	return ValueToLevel(volumeSE_);
}

void AudioManager::SetSEVolumeLevel(int level)
{
	volumeSE_ = LevelToValue(level);
	ApplySEVolume();
}

void AudioManager::_Play(std::map<ResourceManager::SRC, SOUND_DATA>::iterator it,
	float play_speed, int play_from_top)
{
	if (play_speed != 1.0f)
	{
		ResetFrequencySoundMem((*it).second.handle);
		auto freq = GetFrequencySoundMem((*it).second.handle);
		SetFrequencySoundMem((*it).second.handle, int(freq * play_speed));
	}

	if ((*it).second.playType & DX_PLAYTYPE_LOOPBIT)
	{
		if (CheckSoundMem((*it).second.handle))
		{
			PlaySoundMem((*it).second.handle, (*it).second.playType, FALSE);
		}
		else
		{
			PlaySoundMem((*it).second.handle, (*it).second.playType, play_from_top);
		}
	}
	else
	{
		PlaySoundMem((*it).second.handle, (*it).second.playType);
	}
}

int AudioManager::SoundVolumeMult(float f)
{
	return int(VOLUME_MULT * f);
}

void AudioManager::ApplyBGMVolume()
{
	for (auto& pair : soundMap_)
	{
		if (pair.second.type == Resource::TYPE::MUSIC)
		{
			ChangeVolumeSoundMem(SoundVolumeMult(volumeBGM_ * pair.second.volMult), pair.second.handle);
		}
	}
}

void AudioManager::ApplySEVolume()
{
	for (auto& pair : soundMap_)
	{
		if (pair.second.type == Resource::TYPE::SE)
		{
			ChangeVolumeSoundMem(SoundVolumeMult(volumeSE_ * pair.second.volMult), pair.second.handle);
		}
	}
}

int AudioManager::ValueToLevel(float value) const
{
	return MathUtil::Round(value / VOLUME_LEVEL_MULT);
}

float AudioManager::LevelToValue(int level) const
{
	return level * VOLUME_LEVEL_MULT;
}
