#include "Level.h"
#include "GameInstance.h"

CLevel::CLevel(LPDIRECT3DDEVICE9 pGraphicDev)
    : m_pGraphic_Device{ pGraphicDev }
    , m_pGameInstance{ CGameInstance::GetInstance() }
{
    Safe_AddRef(m_pGraphic_Device);
    Safe_AddRef(m_pGameInstance);
}

HRESULT CLevel::Initialize()
{
    return S_OK;
}

void CLevel::Update(_float fTimeDelta)
{
}

HRESULT CLevel::Render()
{
    return S_OK;
}

void CLevel::Free()
{
    __super::Free();
    Safe_Release(m_pGameInstance);
    Safe_Release(m_pGraphic_Device);
}
