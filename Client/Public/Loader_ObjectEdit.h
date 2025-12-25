#pragma once
#include "Loader_Personal.h"

BEGIN(Client)

class CLoader_ObjectEdit final :
    public CLoader_Personal
{
public:
    CLoader_ObjectEdit() = default;
    virtual ~CLoader_ObjectEdit() = default;

public:
    virtual HRESULT Loading_Resource(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance) override;

    LEVEL m_eCur_Level = LEVEL::LEVEL_OBJECTEDIT;

private:
    HRESULT Add_Prototype_Block(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance);
    HRESULT Add_Prototype_Platform(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance);
    HRESULT Add_Prototype_Component(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance);
    HRESULT Add_Prototype_GameObject(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance);
};

END

