#include "BackGround.h"

CBackGround::CBackGround(LPDIRECT3DDEVICE9 pGraphic_Device)
    : Engine::CGameObject{ pGraphic_Device }
{
}

CBackGround::CBackGround(const CBackGround& Prototype)
    : Engine::CGameObject(Prototype)
{
}

HRESULT CBackGround::Initialize(void* pArg)
{
    if (FAILED(Ready_Components()))
        return E_FAIL;

    return S_OK;
}

HRESULT CBackGround::Initialize_Prototype()
{
    return S_OK;
}

void CBackGround::Priority_Update(_float fTimeDelta)
{
}

void CBackGround::Update(_float fTimeDelta)
{
    if (GetKeyState(VK_UP) < 0)
    {
        m_pTransformCom->Go_Straight(fTimeDelta);
    }

    if (GetKeyState(VK_DOWN) < 0)
    {
        m_pTransformCom->Go_Backward(fTimeDelta);
    }

    if (GetKeyState(VK_LEFT) < 0)
    {
        m_pTransformCom->Turn(_float3(0.f, 1.f, 0.f), fTimeDelta * -1.f);
    }

    if (GetKeyState(VK_RIGHT) < 0)
    {
        m_pTransformCom->Turn(_float3(0.f, 1.f, 0.f), fTimeDelta);
    }
}

void CBackGround::Late_Update(_float fTimeDelta)
{
    m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_PRIORITY, this);
}

HRESULT CBackGround::Render()
{
    m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    
    // 정점에 월드 Matrix 적용.
    m_pTransformCom->Bind_Matrix();

    /* 임시 View, Projection 만들기. */
    _float4x4 ViewMatrix, ProjMatrix;
    _float3 vEye{ 0.f, 0.f, -1.f }, vAt{ 0.f, 0.f, 0.f }, vUpDir{ 0.f, 1.f, 0.f };
    m_pGraphic_Device->SetTransform(D3DTS_VIEW, D3DXMatrixLookAtLH(
        &ViewMatrix, &vEye, &vAt, &vUpDir
    ));

    m_pGraphic_Device->SetTransform(D3DTS_PROJECTION, D3DXMatrixPerspectiveFovLH(
        &ProjMatrix, D3DXToRadian(60.0f), static_cast<_float>(g_iWinSizeX) / g_iWinSizeY, 0.1f, 1000.f
    ));

    m_pTextureCom->Bind_Texture(0);
    /* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
    m_pVIBufferCom->Bind_Buffers();
    m_pVIBufferCom->Render();



    return S_OK;
}

HRESULT CBackGround::Ready_Components()
{
    /* For.Com_VIBuffer_Rect */
    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_VIBuffer_Rect")
        , TEXT("Com_VIBuffer")
        , reinterpret_cast<CComponent**>(&m_pVIBufferCom)
        )))
        return E_FAIL;

   
    /* For.Com_Texture */
    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_LOGO)
        , TEXT("Prototype_Component_Texture_BackGround")
        , TEXT("Com_Texture")
        , reinterpret_cast<CComponent**>(&m_pTextureCom)
    )))
        return E_FAIL;

    CTransform::TRANSFORM_DESC transformDESC;
    transformDESC.fSpeedPerSec = 5.f;
    transformDESC.fRotationPerSec = D3DXToRadian(90.0f);

    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_Transform")
        , TEXT("Com_Transform")
        , reinterpret_cast<CComponent**>(&m_pTransformCom),  &transformDESC
    )))
        return E_FAIL;

    return S_OK;
}

CBackGround* CBackGround::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
    CBackGround* pInstance = new CBackGround(pGraphic_Device);
    if (FAILED(pInstance->Initialize_Prototype()))
    {
        Safe_Release(pInstance);
        MSG_BOX(TEXT("Create Failed : CBackGround"));
    }
    return pInstance;
}

CGameObject* CBackGround::Clone(void* pArg)
{
    CBackGround* pInstance = new CBackGround(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX(TEXT("Failed to Cloned : CBackGround"));
        Safe_Release(pInstance);
    }

    return pInstance;
}

void CBackGround::Free()
{
    __super::Free();
    Safe_Release(m_pTransformCom);
    Safe_Release(m_pVIBufferCom);
    Safe_Release(m_pTextureCom);
}
