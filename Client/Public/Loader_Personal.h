#pragma once

#include "Base.h"
#include "Client_Defines.h"
#include "GameInstance.h"

BEGIN(Client)

class CLoader_Personal abstract :
    public CBase
{
public:
    CLoader_Personal() = default;
    virtual ~CLoader_Personal() = default;

public:
    virtual HRESULT Loading_Resource(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance) PURE;
};

END

