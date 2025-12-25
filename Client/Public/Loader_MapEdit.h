#pragma once
#include "Loader_Personal.h"

BEGIN(Client)

class CLoader_MapEdit final :
	public CLoader_Personal
{
public:
	CLoader_MapEdit() = default;
	virtual ~CLoader_MapEdit() = default;

public:
	HRESULT Add_Prototype_BackGround(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance);
	HRESULT Add_Prototype_Block(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance);
	HRESULT Add_Prototype_Cube(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance);

	LEVEL m_eCur_Level = LEVEL::LEVEL_MAPEDIT;
public:
	virtual HRESULT Loading_Resource(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance) override;
};

END

