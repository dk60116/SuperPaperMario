#pragma once
#include "Base.h"


/* 로고, 게임플레이 -> 객체, 리소스들, 사운드, 쉐이더 ->자원준비를 거치는 과정 => 로딩 */

BEGIN(Engine)
class CGameInstance;
END

BEGIN(Client)
class CLoader final : public CBase
{
private:
	explicit CLoader(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual ~CLoader() = default;

	/* 세마포어 , 뮤텍스, 크리티컬섹션 */

public:
	HRESULT Initailize(LEVEL eLevelID);
	HRESULT Loading();

public:
	_bool IsFinished() { return m_bFinished; }
	void Show_LoadingText()
	{
		SetWindowText(g_hWnd, m_szLoadingText);
	}

private:
	LPDIRECT3DDEVICE9 m_pGraphic_Device = { nullptr };
	LEVEL m_eNextLevelID = { LEVEL::LEVEL_END };
	HANDLE m_hThread = {};
	_tchar m_szLoadingText[MAX_PATH] = {};
	_bool m_bFinished = { false };
	CGameInstance* m_pGameInstance = { nullptr };
	CRITICAL_SECTION m_CriticalSection = {};


private:
	HRESULT Loading_For_Logo_Level();
	HRESULT Loading_For_GamePlay_Level();
	HRESULT Loading_For_MapEdit_Level();
	HRESULT Loading_For_Monster_Level();
	HRESULT Loading_For_ObjectEdit_Level();
	HRESULT Loading_For_Main_Level();
	HRESULT Loading_For_Main2_Level();
	HRESULT Loading_For_Main3_Level();

public:
	static CLoader* Create(LPDIRECT3DDEVICE9 pGraphic_Device, LEVEL eNextLevelID);
	virtual void Free() override;

private:
	CLoader_GamePlay m_cLoader_GamePlay;
	CLoader_MapEdit m_cLoader_MapEdit;
	CLoader_ObjectEdit m_cLoader_ObjectEdit;
	CLoader_Monster m_cLoader_Monster;
	CLoader_Main m_cLoader_Main;
	CLoader_Main2 m_cLoader_Main2;
	CLoader_Main3 m_cLoader_Main3;
};

END
