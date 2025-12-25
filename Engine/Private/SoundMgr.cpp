#include "SoundMgr.h"



CSoundMgr::CSoundMgr()
{
}

HRESULT CSoundMgr::Initialize()
{
	// 사운드를 담당하는 대표객체를 생성하는 함수
	FMOD::System_Create(&m_pSystem);

	// 1. 시스템 포인터, 2. 사용할 가상채널 수 , 초기화 방식) 
	m_pSystem->init(32, FMOD_INIT_NORMAL, NULL);

	LoadSoundFile();

	return S_OK;
}
void CSoundMgr::Free()
{
	__super::Free();
	// 모든 사운드 리소스 해제
	for (auto& pair : m_mapSound)
	{
		pair.second->release(); // FMOD 사운드 해제
	}
	m_mapSound.clear();

	// 모든 채널 정리
	for (int i = 0; i < ENUM_CLASS(CHANNELID::SOUND_END); ++i)
	{
		if (m_pChannelArr[i])
		{
			m_pChannelArr[i]->stop();
			m_pChannelArr[i] = nullptr;
		}
	}

	// FMOD 시스템 정리
	if (m_pSystem)
	{
		m_pSystem->close();   // 시스템 종료
		m_pSystem->release(); // 시스템 해제
		m_pSystem = nullptr;
	}
}

void CSoundMgr::PlaySound(const TCHAR* pSoundKey, CHANNELID eID, float fVolume)
{
	std::wstring soundKey(pSoundKey); // TCHAR* → std::wstring 변환

	auto iter = m_mapSound.find(soundKey); // std::map에서 직접 검색 가능

	if (iter == m_mapSound.end())
		return;

	bool bPlay = false;
	if (m_pChannelArr[ENUM_CLASS(eID)] && m_pChannelArr[ENUM_CLASS(eID)]->isPlaying(&bPlay), bPlay)
	{
		return; // 이미 재생 중이면 중복 실행 방지
	}

	// 사운드 재생
	FMOD_RESULT result = m_pSystem->playSound(iter->second, nullptr, false, &m_pChannelArr[ENUM_CLASS(eID)]);
	if (result != FMOD_OK)
	{
		return; // 오류 발생 시 재생 중단
	}

	// 볼륨 설정 (채널이 유효할 경우만)
	if (m_pChannelArr[ENUM_CLASS(eID)])
	{
		m_pChannelArr[ENUM_CLASS(eID)]->setVolume(fVolume);
	}

	m_pSystem->update();
}

void CSoundMgr::PlayBGM(const TCHAR* pSoundKey, float fVolume)
{
	FMOD::Sound* foundSound = nullptr;
	std::wstring keyToFind(pSoundKey); // TCHAR* → std::wstring 변환

	for (const auto& pair : m_mapSound)
	{
		if (keyToFind == pair.first) // std::wstring 간 비교
		{
			foundSound = pair.second;
			break;
		}
	}

	if (!foundSound)
		return;

	if (m_pChannelArr[ENUM_CLASS(CHANNELID::SOUND_BGM)]) // 채널이 유효한지 확인
	{
		bool bPlay = false;
		m_pChannelArr[ENUM_CLASS(CHANNELID::SOUND_BGM)]->isPlaying(&bPlay);
		if (!bPlay)
		{
			m_pSystem->playSound(foundSound, nullptr, false, &m_pChannelArr[ENUM_CLASS(CHANNELID::SOUND_BGM)]);
		}
	}
	else
	{
		m_pSystem->playSound(foundSound, nullptr, false, &m_pChannelArr[ENUM_CLASS(CHANNELID::SOUND_BGM)]);
	}

	if (m_pChannelArr[ENUM_CLASS(CHANNELID::SOUND_BGM)]) // 채널이 다시 유효한지 확인
	{
		m_pChannelArr[ENUM_CLASS(CHANNELID::SOUND_BGM)]->setMode(FMOD_LOOP_NORMAL);
		m_pChannelArr[ENUM_CLASS(CHANNELID::SOUND_BGM)]->setVolume(fVolume);
	}

	m_pSystem->update();
}

void CSoundMgr::StopSound(CHANNELID eID)
{
	if (m_pChannelArr[ENUM_CLASS(eID)]) // 채널이 유효한지 확인
	{
		m_pChannelArr[ENUM_CLASS(eID)]->stop();
		m_pChannelArr[ENUM_CLASS(eID)] = nullptr; // 채널 해제
	}
}

void CSoundMgr::StopAll()
{
	for (int i = 0; i < ENUM_CLASS(CHANNELID::SOUND_END); ++i)
	{
		if (m_pChannelArr[i]) // 채널이 유효한지 확인
		{
			m_pChannelArr[i]->stop();
			m_pChannelArr[i] = nullptr; // 채널 해제
		}
	}
}

void CSoundMgr::SetChannelVolume(CHANNELID eID, float fVolume)
{
	if (m_pChannelArr[ENUM_CLASS(eID)]) // 채널이 유효한지 확인
	{
		m_pChannelArr[ENUM_CLASS(eID)]->setVolume(fVolume);
	}
	m_pSystem->update();
}

void CSoundMgr::LoadSoundFile()
{
	_finddatai64_t fd;
	intptr_t handle = _findfirsti64("../Resources/Sound/*.*", &fd);

	if (handle == -1)
		return;

	do
	{
		std::string fullPath = "../Resources/Sound/" + std::string(fd.name);

		FMOD::Sound* pSound = nullptr;
		FMOD_RESULT eRes = m_pSystem->createSound(fullPath.c_str(), FMOD_DEFAULT | FMOD_CREATESAMPLE, nullptr, &pSound);

		if (eRes == FMOD_OK)
		{
			std::wstring soundKey;
			int length = MultiByteToWideChar(CP_ACP, 0, fd.name, -1, nullptr, 0);
			if (length > 0)
			{
				soundKey.resize(length - 1); // 널문자 제외
				MultiByteToWideChar(CP_ACP, 0, fd.name, -1, &soundKey[0], length);
			}

			m_mapSound.emplace(soundKey, pSound);
		}
	} while (_findnexti64(handle, &fd) == 0);

	_findclose(handle);
	m_pSystem->update();
}

CSoundMgr* CSoundMgr::Create()
{
	CSoundMgr* pInstance = new CSoundMgr();
	if (FAILED(pInstance->Initialize()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("ㅋㅋ 실패 불가능 : SoundMgr"));

	}
	return pInstance;
}
