#pragma once
#include"Base.h"

BEGIN(Engine)
class CSoundMgr final : public CBase
{
private:
	explicit CSoundMgr();
	virtual ~CSoundMgr() = default;

public:
	HRESULT Initialize(); 
public:
	void PlaySound(const TCHAR* pSoundKey, CHANNELID eID, float fVolume);
	void PlayBGM(const TCHAR* pSoundKey, float fVolume);
	void StopSound(CHANNELID eID);
	void StopAll();
	void SetChannelVolume(CHANNELID eID, float fVolume);

private:
	void LoadSoundFile(); 

private:
	// 사운드 리소스 정보를 갖는 객체 
	map<std::wstring, FMOD::Sound*> m_mapSound;
	
	// FMOD_CHANNEL : 재생하고 있는 사운드를 관리할 객체 
	FMOD::Channel* m_pChannelArr[ENUM_CLASS(CHANNELID::SOUND_END)] = {nullptr};
	// 사운드 ,채널 객체 및 장치를 관리하는 객체 
	FMOD::System* m_pSystem = { nullptr };
public:
	static CSoundMgr* Create();
	virtual void Free() override;
};

END