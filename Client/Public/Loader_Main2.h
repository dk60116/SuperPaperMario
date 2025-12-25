#pragma once

#include "Loader_Personal.h"

BEGIN(Client)

class CLoader_Main2 final :
	public CLoader_Personal
{
public:
	CLoader_Main2() = default;
	virtual ~CLoader_Main2() = default;

public:
	virtual HRESULT Loading_Resource(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance) override;

private:
	HRESULT Add_Prototype_Component(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance);
	HRESULT Add_Prototype_GameObject(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance);

	// 블록용
	HRESULT Add_Prototype_Block(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance);
	HRESULT Add_Prototype_Cube(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance);

	// 플랫폼 용
	HRESULT Add_Prototype_Platform(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance);


	//이펙트용
	HRESULT Add_Prototype_Effect(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance);
	LEVEL m_eCur_Level = LEVEL::LEVEL_MAIN2;
};

END

