#include "PlayerCoinUI.h"

CPlayerCoinUI::CPlayerCoinUI(LPDIRECT3DDEVICE9 pGraphic_Device)
    : CUIObject { pGraphic_Device }
{
}

CPlayerCoinUI::CPlayerCoinUI(const CPlayerCoinUI& Prototype)
    : CUIObject( Prototype )
{
}

HRESULT CPlayerCoinUI::Initialize(void* pArg)
{
    PLAYERCOINUI_DESC* pDesc = static_cast<PLAYERCOINUI_DESC*>(pArg);

    if (FAILED(Ready_Static_Components()))
        return E_FAIL;

    if (FAILED(Ready_Components(pDesc)))
        return E_FAIL;

    m_fSizeX = 300.f;
    m_fSizeY = 100.f;
    m_fX = m_fSizeX * 0.5f + 950.f;
    m_fY = m_fSizeY * 0.5f;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(Ready_Child_Objects(pDesc)))
        return E_FAIL;
    
    return S_OK;
}

HRESULT CPlayerCoinUI::Initialize_Prototype()
{
    
    return S_OK;
}

void CPlayerCoinUI::Priority_Update(_float fTimeDelta)
{
    m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_UI, this);
    
    m_pPlayerCoinFont->Priority_Update(fTimeDelta);
}

void CPlayerCoinUI::Update(_float fTimeDelta)
{
}

void CPlayerCoinUI::Late_Update(_float fTimeDelta)
{
    m_pPlayerCoinFont->Late_Update(fTimeDelta);
}

HRESULT CPlayerCoinUI::Render()
{
    OnRenderState();
    // 정점에 월드 Matrix 적용.
    m_pTransformCom->Bind_Matrix();

    if (FAILED(m_pTextureCom->Bind_Texture(0)))
        return E_FAIL;

    /* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
    m_pVIBufferCom->Bind_Buffers();

    __super::Begin(m_pTransformCom);
    m_pVIBufferCom->Render();
    __super::End();

    OffRenderState();

    return S_OK;
}

HRESULT CPlayerCoinUI::Ready_Components(PLAYERCOINUI_DESC* pDesc)
{
    /* For.Com_Texture */
    if (FAILED(__super::Add_Component(ENUM_CLASS(pDesc->eLevel)
        , TEXT("Prototype_Component_Texture_PlayerCoin")
        , TEXT("Com_Texture")
        , reinterpret_cast<CComponent**>(&m_pTextureCom)
    )))
        return E_FAIL;

    return S_OK;
}

HRESULT CPlayerCoinUI::Ready_Child_Objects(PLAYERCOINUI_DESC* pDesc)
{
    CMario* pMario = dynamic_cast<CMario*>(
        m_pGameInstance->Get_GameObject(ENUM_CLASS(pDesc->eLevel), L"Layer_Mario", 0)
        );

    if (nullptr == pMario)
        return E_FAIL;

    CPlayerCoinFont::PLAYERCOINFONT_DESC eDesc{};
    eDesc.eLevel = pDesc->eLevel;
    eDesc.pPlayer = pMario;
    eDesc.iCoin = 0;

    CBase* pClone{ nullptr };
    pClone = m_pGameInstance
        ->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(pDesc->eLevel)
            , TEXT("Prototype_GameObject_PlayerCoinFontUI"), &eDesc);

    if (nullptr == pClone)
        return E_FAIL;

    m_pPlayerCoinFont = static_cast<CPlayerCoinFont*>(pClone);

    return S_OK;
}


HRESULT CPlayerCoinUI::Ready_Static_Components()
{
    /* For.Com_VIBuffer_Rect */
    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_VIBuffer_Rect")
        , TEXT("Com_VIBuffer")
        , reinterpret_cast<CComponent**>(&m_pVIBufferCom)
    )))
        return E_FAIL;

    CTransform::TRANSFORM_DESC transformDESC;
    transformDESC.fSpeedPerSec = 5.f;
    transformDESC.fRotationPerSec = D3DXToRadian(90.0f);

    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_Transform")
        , TEXT("Com_Transform")
        , reinterpret_cast<CComponent**>(&m_pTransformCom), &transformDESC
    )))
        return E_FAIL;

    return S_OK;
}

void CPlayerCoinUI::OnRenderState()
{
    //m_pGraphic_Device->SetRenderState(D3DRS_LIGHTING, FALSE);
    m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    m_pGraphic_Device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
}

void CPlayerCoinUI::OffRenderState()
{
    //m_pGraphic_Device->SetRenderState(D3DRS_LIGHTING, TRUE);
    m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
}

CPlayerCoinUI* CPlayerCoinUI::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
    CPlayerCoinUI* pInstance = new CPlayerCoinUI(pGraphic_Device);
    if (FAILED(pInstance->Initialize_Prototype()))
    {
        Safe_Release(pInstance);
        MSG_BOX(TEXT("Create Failed : CPlayerHPUI"));
    }
    return pInstance;
}

CGameObject* CPlayerCoinUI::Clone(void* pArg)
{
    CPlayerCoinUI* pInstance = new CPlayerCoinUI(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX(TEXT("Failed to Cloned : CPlayerHPUI"));
        Safe_Release(pInstance);
    }

    return pInstance;
}

void CPlayerCoinUI::Free()
{
    __super::Free();
    Safe_Release(m_pTransformCom);
    Safe_Release(m_pVIBufferCom);
    Safe_Release(m_pTextureCom);
    Safe_Release(m_pPlayerCoinFont);
}
