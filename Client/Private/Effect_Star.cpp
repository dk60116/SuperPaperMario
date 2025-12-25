#include "Effect_Star.h"

CEffect_Star::CEffect_Star(LPDIRECT3DDEVICE9 pGraphic_Device)
    :CEffectObject(pGraphic_Device)
{
}

CEffect_Star::CEffect_Star(const CEffect_Star& Prototype)
    :CEffectObject(Prototype)
{
}

HRESULT CEffect_Star::Initialize_Prototype()
{
    if (FAILED(__super::Initialize_Prototype()))
        return E_FAIL;
    return S_OK;
}

HRESULT CEffect_Star::Initialize(void* pArg)
{
    STAR_INFO* pDesc = static_cast<STAR_INFO*>(pArg);

    if (FAILED(__super::Initialize(pDesc)))
        return E_FAIL;
    if (FAILED(Ready_Components(pArg)))
        return E_FAIL;
    m_fDeadTime = 0.2f;
    return S_OK;
}

void CEffect_Star::Priority_Update(_float fTimeDelta)
{
    __super::Priority_Update(fTimeDelta);
    m_fSize += fTimeDelta;
}

void CEffect_Star::Update(_float fTimeDelta)
{
    __super::Update(fTimeDelta);

    m_pTransformCom->Bind_Timer(fTimeDelta);
    if (m_fPlayTime <= m_fDeadTime / 2 && !m_IsHalf)
        m_IsHalf = false;
    else
        m_IsHalf = true;
    if (m_IsHalf)
    {
        m_IsHalf = true;
        m_pTransformCom->Do_Scale(_float3(0.f, 0.f, 0.f), m_fDeadTime / 2);
    }
}

void CEffect_Star::Late_Update(_float fTimeDelta)
{
    __super::Late_Update(fTimeDelta);
}

HRESULT CEffect_Star::Render()
{
    if (FAILED(__super::Render()))
        return E_FAIL;
    return S_OK;
}

void CEffect_Star::Reset_Effects(const _float3 vPos)
{
    __super::Reset_Effects(vPos);
    m_pTransformCom->Scaling(0.f, 0.f, 0.f);
    m_IsHalf = false;
    _float3 Scale = _float3(3.f, 3.f, 3.f);
    m_pTransformCom->Do_Scale(Scale, m_fDeadTime/2);
    m_fSize = 0.f;
}

HRESULT CEffect_Star::Ready_Components(void* pArg)
{
    /* For.Com_Texture */
    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_Texture_Damaged_Effect_Star")
        , TEXT("Com_Texture")
        , reinterpret_cast<CComponent**>(&m_pTextureCom)
    )))
        return E_FAIL;

    return S_OK;
}

CEffect_Star* CEffect_Star::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
    CEffect_Star* pInstance = new CEffect_Star(pGraphic_Device);
    if (FAILED(pInstance->Initialize_Prototype()))
    {
        MSG_BOX(TEXT("Failed to Create : CEffect_Star"));
        Safe_Release(pInstance);
    }
    return pInstance;
}

CEffectObject* CEffect_Star::Clone(void* pArg)
{
    CEffect_Star* pInstance = new CEffect_Star(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX(TEXT("Failed to Cloned : CEffect_Star"));
        Safe_Release(pInstance);
    }
    return pInstance;
}

void CEffect_Star::Free()
{
    __super::Free();
}