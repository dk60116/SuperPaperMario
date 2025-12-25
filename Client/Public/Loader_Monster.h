#pragma once
#include "Loader_Personal.h"

BEGIN(Client)

class CLoader_Monster final :
    public CLoader_Personal
{
public:
    CLoader_Monster() = default;
    virtual ~CLoader_Monster() = default;

public:
    virtual HRESULT Loading_Resource(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance) override;
};

END

