#include "PlayerScoreUI.h"
//#include "Mario.h"

CPlayerScoreUI::CPlayerScoreUI(LPDIRECT3DDEVICE9 pGraphic_Device)
    : CUIObject { pGraphic_Device }
{
}

CPlayerScoreUI::CPlayerScoreUI(const CPlayerScoreUI& Prototype)
    : CUIObject( Prototype )
{
}

HRESULT CPlayerScoreUI::Initialize(void* pArg)
{
    PLAYERSCOREUI_DESC* pDesc = static_cast<PLAYERSCOREUI_DESC*>(pArg);

    if (FAILED(Ready_Static_Components()))
        return E_FAIL;

    if (FAILED(Ready_Components(pDesc)))
        return E_FAIL;

    m_fSizeX = 500.f;
    m_fSizeY = 100.f;
    // Size 기준 중점 에 위치하기. 현재 중점. (600, 50.f)
    m_fX = m_fSizeX * 0.5f + m_fSizeX * 0.8f;
    m_fY = m_fSizeY * 0.5f;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(Ready_Child_Objects(pDesc)))
        return E_FAIL;

    return S_OK;
}

HRESULT CPlayerScoreUI::Initialize_Prototype()
{
    return S_OK;
}

void CPlayerScoreUI::Priority_Update(_float fTimeDelta)
{
    m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_UI, this);
    m_pPlayerScoreFont->Priority_Update(fTimeDelta);
}

void CPlayerScoreUI::Update(_float fTimeDelta)
{
    m_pPlayerScoreFont->Update(fTimeDelta);
}

void CPlayerScoreUI::Late_Update(_float fTimeDelta)
{
    m_pPlayerScoreFont->Late_Update(fTimeDelta);
}

HRESULT CPlayerScoreUI::Render()
{
    OnRenderState();
    // 정점에 월드 Matrix 적용.
    //m_pTransformCom->Bind_Matrix();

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

HRESULT CPlayerScoreUI::Ready_Static_Components()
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

HRESULT CPlayerScoreUI::Ready_Components(PLAYERSCOREUI_DESC* pDesc)
{
    /* For.Com_Texture */
    if (FAILED(__super::Add_Component(ENUM_CLASS(pDesc->eLevel)
        , TEXT("Prototype_Component_Texture_PlayerScore")
        , TEXT("Com_Texture")
        , reinterpret_cast<CComponent**>(&m_pTextureCom)
    )))
        return E_FAIL;

    return S_OK;
}

HRESULT CPlayerScoreUI::Ready_Child_Objects(PLAYERSCOREUI_DESC* pDesc)
{
    CMario* pMario = dynamic_cast<CMario*>(
        m_pGameInstance->Get_GameObject(ENUM_CLASS(pDesc->eLevel), L"Layer_Mario", 0));

    if (nullptr == pMario)
        return E_FAIL;

    CPlayerScoreFont::PLAYERSCOREFONT_DESC eDesc{};
    eDesc.eLevel = pDesc->eLevel;
    eDesc.iScore = pMario->Get_Score();
    eDesc.pPlayer = pMario;

    CBase* pClone{ nullptr };
    pClone = m_pGameInstance
        ->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(pDesc->eLevel)
            , TEXT("Prototype_GameObject_PlayerScoreFontUI"), &eDesc);

    if (nullptr == pClone)
        return E_FAIL;

    m_pPlayerScoreFont = static_cast<CPlayerScoreFont*>(pClone);

    return S_OK;
}

void CPlayerScoreUI::OnRenderState()
{
    m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    m_pGraphic_Device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
}

void CPlayerScoreUI::OffRenderState()
{
    m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
}

CPlayerScoreUI* CPlayerScoreUI::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
    CPlayerScoreUI* pInstance = new CPlayerScoreUI(pGraphic_Device);
    if (FAILED(pInstance->Initialize_Prototype()))
    {
        Safe_Release(pInstance);
        MSG_BOX(TEXT("Create Failed : CPlayerScoreUI"));
    }
    return pInstance;
}

CGameObject* CPlayerScoreUI::Clone(void* pArg)
{
    CPlayerScoreUI* pInstance = new CPlayerScoreUI(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX(TEXT("Failed to Cloned : CPlayerScoreUI"));
        Safe_Release(pInstance);
    }

    return pInstance;
}

void CPlayerScoreUI::Free()
{
    __super::Free();
    Safe_Release(m_pTransformCom);
    Safe_Release(m_pVIBufferCom);
    Safe_Release(m_pTextureCom);
    Safe_Release(m_pPlayerScoreFont);
}
