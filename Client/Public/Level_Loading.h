#pragma once

#include "Level.h"

BEGIN(Engine)
class CGameInstance;
END

BEGIN(Client)
class CLevel_Loading final : public CLevel
{
private:
	explicit CLevel_Loading(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual ~CLevel_Loading() = default;

public:
	HRESULT Initialize(LEVEL eNextLevelID);
	virtual void Update(_float fTimeDelta);
	virtual HRESULT Render();
	
private:
	class CLoader* m_pLoader = { nullptr };
	LEVEL m_eNextLevelID = { LEVEL::LEVEL_END };

private:
	HRESULT Ready_GameObjects();
	HRESULT Ready_LoadingThread();

public:
	static CLevel_Loading* Create(LPDIRECT3DDEVICE9 pGraphic_Device, LEVEL eNextLevelID);
	virtual void Free() override;
};
END

