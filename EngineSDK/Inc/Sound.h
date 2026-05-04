#pragma once

#include "Base.h"

BEGIN(Engine)

#define SOUND_MAX 1.0f
#define SOUND_MIN 0.0f
#define SOUND_DEFAULT 0.5f
#define SOUND_WEIGHT 0.1f

class ENGINE_DLL CSound final : public CBase
{
public:
	enum CHANNELID {
		BGM, WEAPON, PLAYER, PLAYER_HIT,
		EFFECT, EFFECT_DOOR, EFFECT_COIN,
		UI,
		BOSS,
		MONSTER_BULLET,
		MONSTER_GOLEM_HIT, MONSTER_GOLEM_WEAPON,
		MONSTER_TREANT_HIT, MONSTER_TREANT_WEAPON,
		MONSTER_HIT,
		MONSTER_TREANT,
		ROTATE_START, ROTATE_END, MAXCHANNEL
	};

private:
	CSound();
	virtual ~CSound() = default;

public:
	HRESULT Initialize();

public:
	int  VolumeUp(CHANNELID eID, _float _vol);
	int  VolumeDown(CHANNELID eID, _float _vol);
	int  BGMVolumeUp(_float _vol);
	int  BGMVolumeDown(_float _vol);
	int  Pause(CHANNELID eID);
	void PlaySound(TCHAR* pSoundKey, CHANNELID eID, _float _vol);
	void PlayBGM(TCHAR* pSoundKey);
	void StopSound(CHANNELID eID);
	void StopAll();

private:
	float m_volume = SOUND_DEFAULT;
	float m_BGMvolume = SOUND_DEFAULT;
	FMOD_BOOL m_bool;

private:
	void LoadSoundFile();

private:
	// 사운드 리소스 정보를 갖는 객체 
	map<TCHAR*, FMOD_SOUND*> m_mapSound;
	// FMOD_CHANNEL : 재생하고 있는 사운드를 관리할 객체 
	FMOD_CHANNEL* m_pChannelArr[MAXCHANNEL];
	// 사운드 ,채널 객체 및 장치를 관리하는 객체 
	FMOD_SYSTEM* m_pSystem = { nullptr };
	_bool		m_bPause = false;

public:
	static	CSound* Create();
	virtual void Free() override;
};

END