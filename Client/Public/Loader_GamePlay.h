#pragma once
#include "Loader_Personal.h"

BEGIN(Client)

class CLoader_GamePlay final :
    public CLoader_Personal
{
public:
    CLoader_GamePlay() = default;
    virtual ~CLoader_GamePlay() = default;

public:
    virtual HRESULT Loading_Resource(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance) override; 
};

END

