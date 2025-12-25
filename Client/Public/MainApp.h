#pragma once
//#include "Client_Defines.h"
#include "Base.h"

BEGIN(Engine)
class CGameInstance;
END

BEGIN(Client)
class CImgui_Manager;

class CMainApp final : public CBase
{
public:
	explicit CMainApp();
	virtual ~CMainApp() = default;


public:
	HRESULT Initialize();
	void Update(_float fTimeDelta);
	HRESULT Render();


private:
	CGameInstance* m_pGameInstance = { nullptr };
	LPDIRECT3DDEVICE9 m_pGraphic_Device = { nullptr };

private:
	HRESULT Ready_DefaultSetting();
	HRESULT Ready_Prototype_ForStatic();
	HRESULT Ready_Client_Data();
	HRESULT Start_Level(LEVEL eStartLevelID);
	HRESULT Ready_ImguiManager(LPDIRECT3DDEVICE9 pOut);
	HRESULT Ready_Effects();
	HRESULT REady_FadeInOutSystem();

public:
	void Set_Next_Level(void* pArg);
private:
	CClientInstance* m_pClientInstance = { nullptr };
	weak_ptr<CImgui_Manager> m_pImgui_Manager;
	LEVEL NEXT_LEVEL = LEVEL::LEVEL_END;
	

public:
	static CMainApp* Create();
	virtual void Free();
};

END
