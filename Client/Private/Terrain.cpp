#include "Terrain.h"
#include "GameInstance.h"


CTerrain::CTerrain(LPDIRECT3DDEVICE9 pGraphic_Device)
    : Engine::CGameObject{ pGraphic_Device }
{
}

CTerrain::CTerrain(const CTerrain& Prototype)
    : Engine::CGameObject(Prototype)
{
}

HRESULT CTerrain::Initialize(void* pArg)
{
    if (FAILED(Ready_Components()))
        return E_FAIL;

    return S_OK;
}

HRESULT CTerrain::Initialize_Prototype()
{
    return S_OK;
}

void CTerrain::Priority_Update(_float fTimeDelta)
{
}

void CTerrain::Update(_float fTimeDelta)
{

}

void CTerrain::Late_Update(_float fTimeDelta)
{
    m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_NONBLEND, this);
}

HRESULT CTerrain::Render()
{
    m_pTransformCom->Bind_Matrix();


    if (FAILED(m_pTextureCom->Bind_Texture(0)))
        return E_FAIL;

    /* 그리기위해 이용할 자원과 설정들을 장치에 바인딩한다. */
    m_pVIBufferCom->Bind_Buffers();

    m_pVIBufferCom->Render();


    return S_OK;
}

HRESULT CTerrain::Ready_Components()
{
    /* For.Com_VIBuffer_Rect */
    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_VIBuffer_Terrain")
        , TEXT("Com_VIBuffer")
        , reinterpret_cast<CComponent**>(&m_pVIBufferCom)
    )))
        return E_FAIL;


    /* For.Com_Texture */
    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_Texture_Terrain")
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
        , reinterpret_cast<CComponent**>(&m_pTransformCom), &transformDESC
    )))
        return E_FAIL;

    return S_OK;
}

CTerrain* CTerrain::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
    CTerrain* pInstance = new CTerrain(pGraphic_Device);
    if (FAILED(pInstance->Initialize_Prototype()))
    {
        Safe_Release(pInstance);
        MSG_BOX(TEXT("Create Failed : CTerrain"));
    }
    return pInstance;
}

CGameObject* CTerrain::Clone(void* pArg)
{
    CTerrain* pInstance = new CTerrain(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX(TEXT("Failed to Cloned : CTerrain"));
        Safe_Release(pInstance);
    }

    return pInstance;
}

void CTerrain::Free()
{
    __super::Free();
    Safe_Release(m_pTransformCom);
    Safe_Release(m_pVIBufferCom);
    Safe_Release(m_pTextureCom);
}
