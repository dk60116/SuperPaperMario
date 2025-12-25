#include "PlayerCoinFont.h"

CPlayerCoinFont::CPlayerCoinFont(LPDIRECT3DDEVICE9 pGraphic_Device)
    : CUIObject { pGraphic_Device }
{
}

CPlayerCoinFont::CPlayerCoinFont(const CPlayerCoinFont& Prototype)
    : CUIObject( Prototype )
{
}

void CPlayerCoinFont::Set_Coin(_uint iCoin)
{
    iCoin = iCoin > 999 ? 999 : iCoin;
    m_iCoin = iCoin;

    _wstring zero = L"0";
    _wstring strHp{};

    _uint iNumDigit = 2;
    _uint iZeroCnt = 2; // 앞에 붙일 zero

    for (_uint i = 0; i < iNumDigit; i++)
    {
        iCoin /= 10;
        if (iCoin > 0)
            iZeroCnt--;
        else
            break;
    }

    for (_uint i = 0; i < iZeroCnt; i++)
        strHp += zero;

    strHp += to_wstring(m_iCoin);

    for (_uint i = 1; i < iNumDigit + 2; i++)
    {
        m_iNumbers[i] = strHp[i - 1] - '0';
    }
}

HRESULT CPlayerCoinFont::Initialize(void* pArg)
{
    PLAYERCOINFONT_DESC* pDesc = static_cast<PLAYERCOINFONT_DESC*>(pArg);

    if (FAILED(Ready_Static_Components()))
        return E_FAIL;

    if (FAILED(Ready_Components(pDesc)))
        return E_FAIL;

    m_fSizeX = 50.f;
    m_fSizeY = 50.f;
    m_fX = m_fSizeX * 0.5f + 1050.f;
    m_fY = m_fSizeY * 0.5f + 30.f;

    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;
    
    m_pPlayer = pDesc->pPlayer;
    Safe_AddRef(m_pPlayer);

    m_iNumbers[0] = 11;
    Set_Coin(m_pPlayer->Get_Coin());

    return S_OK;
}

HRESULT CPlayerCoinFont::Initialize_Prototype()
{
    return S_OK;
}

void CPlayerCoinFont::Priority_Update(_float fTimeDelta)
{
    m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_UI, this);
}

void CPlayerCoinFont::Update(_float fTimeDelta)
{
}

void CPlayerCoinFont::Late_Update(_float fTimeDelta)
{
    Set_Coin(m_pPlayer->Get_Coin());
}

HRESULT CPlayerCoinFont::Render()
{
    
    OnRenderState();

    _float fIntervalX = 35.f;
    _float fOriginX = m_fX;
    
    for (_uint i = 0; i < 4; i++)
    {

        /* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
        m_pVIBufferCom->Bind_Buffers();

        if (FAILED(m_pTextureCom->Bind_Texture(m_iNumbers[i])))
            return E_FAIL;
        
        m_fX += fIntervalX;
        __super::Begin(m_pTransformCom);
        m_pVIBufferCom->Render();
        __super::End();
    }

    m_fX = fOriginX;

    OffRenderState();

    return S_OK;
}

HRESULT CPlayerCoinFont::Ready_Components(PLAYERCOINFONT_DESC* pFontDesc)
{

    return S_OK;
}

HRESULT CPlayerCoinFont::Ready_Static_Components()
{
    /* For.Com_Texture */
    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_Texture_NumberFont")
        , TEXT("Com_Texture")
        , reinterpret_cast<CComponent**>(&m_pTextureCom)
    )))
        return E_FAIL;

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

void CPlayerCoinFont::OnRenderState()
{
    m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    m_pGraphic_Device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
}

void CPlayerCoinFont::OffRenderState()
{
    m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
}

CPlayerCoinFont* CPlayerCoinFont::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
    CPlayerCoinFont* pInstance = new CPlayerCoinFont(pGraphic_Device);
    if (FAILED(pInstance->Initialize_Prototype()))
    {
        Safe_Release(pInstance);
        MSG_BOX(TEXT("Create Failed : CPlayerCoinFont"));
    }
    return pInstance;
}

CGameObject* CPlayerCoinFont::Clone(void* pArg)
{
    CPlayerCoinFont* pInstance = new CPlayerCoinFont(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX(TEXT("Failed to Cloned : CPlayerCoinFont"));
        Safe_Release(pInstance);
    }

    return pInstance;
}

void CPlayerCoinFont::Free()
{
    __super::Free();
    Safe_Release(m_pTransformCom);
    Safe_Release(m_pVIBufferCom);
    Safe_Release(m_pTextureCom);
    Safe_Release(m_pPlayer);
    
}
