#include "PlayerUIGroup.h"


CPlayerUIGroup::CPlayerUIGroup(LPDIRECT3DDEVICE9 pGraphic_Device)
    : CUIObject { pGraphic_Device }
{
}

CPlayerUIGroup::CPlayerUIGroup(const CPlayerUIGroup& Prototype)
    : CUIObject( Prototype )
{
}

HRESULT CPlayerUIGroup::Initialize(void* pArg)
{
    PLAYERUIGROUP_DESC* pDesc = static_cast<PLAYERUIGROUP_DESC*>(pArg);

    if (FAILED(Ready_Static_Components()))
        return E_FAIL;

    if (FAILED(Ready_Components()))
        return E_FAIL;

    m_fSizeX = 300.f;
    m_fSizeY = 100.f;
    // Size 기준 중점 에 위치하기.
    m_fX = m_fSizeX * 0.5f;
    m_fY = m_fSizeY * 0.5f;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(Ready_Child_Objects(pDesc)))
        return E_FAIL;

    return S_OK;
}

HRESULT CPlayerUIGroup::Initialize_Prototype()
{
    return S_OK;
}

void CPlayerUIGroup::Priority_Update(_float fTimeDelta)
{
    m_pPlayerHPUI->Priority_Update(fTimeDelta);
    m_pPlayerScoreUI->Priority_Update(fTimeDelta);
    m_pPlayerCoinUI->Priority_Update(fTimeDelta);
}

void CPlayerUIGroup::Update(_float fTimeDelta)
{
    m_pPlayerHPUI->Update(fTimeDelta);
    m_pPlayerScoreUI->Update(fTimeDelta);
    m_pPlayerCoinUI->Update(fTimeDelta);
}

void CPlayerUIGroup::Late_Update(_float fTimeDelta)
{
    m_pPlayerHPUI->Late_Update(fTimeDelta);
    m_pPlayerScoreUI->Late_Update(fTimeDelta);
    m_pPlayerCoinUI->Late_Update(fTimeDelta);
}

HRESULT CPlayerUIGroup::Render()
{
    return S_OK;
}

HRESULT CPlayerUIGroup::Ready_Components()
{

    return S_OK;
}

HRESULT CPlayerUIGroup::Ready_Child_Objects(PLAYERUIGROUP_DESC* pDesc)
{
    CPlayerHPUI::PLAYERHPUI_DESC eHpDesc{};
    CPlayerScoreUI::PLAYERSCOREUI_DESC eScoreDesc{};
    CPlayerCoinUI::PLAYERCOINUI_DESC eCoinDesc{};
    eHpDesc.eLevel = pDesc->eLevel;

    CBase* pClone{ nullptr };
    pClone = m_pGameInstance
        ->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(pDesc->eLevel)
            , TEXT("Prototype_GameObject_PlayerHPUI"), &eHpDesc);

    if (nullptr == pClone)
        return E_FAIL;

    m_pPlayerHPUI = static_cast<CPlayerHPUI*>(pClone);


    eScoreDesc.eLevel = pDesc->eLevel;
    pClone = m_pGameInstance
        ->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(pDesc->eLevel)
            , TEXT("Prototype_GameObject_PlayerScoreUI"), &eScoreDesc);

    if (nullptr == pClone)
        return E_FAIL;

    m_pPlayerScoreUI = static_cast<CPlayerScoreUI*>(pClone);
    
    eCoinDesc.eLevel = pDesc->eLevel;
    pClone = m_pGameInstance
        ->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(pDesc->eLevel)
            , TEXT("Prototype_GameObject_PlayerCoinUI"), &eCoinDesc);

    if (nullptr == pClone)
        return E_FAIL;

    m_pPlayerCoinUI = static_cast<CPlayerCoinUI*>(pClone);

    return S_OK;
}

HRESULT CPlayerUIGroup::Ready_Static_Components()
{
    return S_OK;
}

CPlayerUIGroup* CPlayerUIGroup::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
    CPlayerUIGroup* pInstance = new CPlayerUIGroup(pGraphic_Device);
    if (FAILED(pInstance->Initialize_Prototype()))
    {
        Safe_Release(pInstance);
        MSG_BOX(TEXT("Create Failed : CPlayerUIGroup"));
    }
    return pInstance;
}

CGameObject* CPlayerUIGroup::Clone(void* pArg)
{
    CPlayerUIGroup* pInstance = new CPlayerUIGroup(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX(TEXT("Failed to Cloned : CPlayerUIGroup"));
        Safe_Release(pInstance);
    }

    return pInstance;
}

void CPlayerUIGroup::Free()
{
    __super::Free();
    Safe_Release(m_pPlayerHPUI);
    Safe_Release(m_pPlayerScoreUI);
    Safe_Release(m_pPlayerCoinUI);
    
}
