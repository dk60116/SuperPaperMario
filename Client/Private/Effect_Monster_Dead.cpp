#include "Effect_Monster_Dead.h"

CEffect_Monster_Dead::CEffect_Monster_Dead(LPDIRECT3DDEVICE9 pGraphic_Device)
    :CEffectObject(pGraphic_Device)
{
}

CEffect_Monster_Dead::CEffect_Monster_Dead(const CEffect_Monster_Dead& Prototype)
    :CEffectObject(Prototype)
{
}

HRESULT CEffect_Monster_Dead::Initialize_Prototype()
{
    if (FAILED(__super::Initialize_Prototype()))
        return E_FAIL;
    return S_OK;
}

HRESULT CEffect_Monster_Dead::Initialize(void* pArg)
{
    DUST_INFO* pDesc = static_cast<DUST_INFO*>(pArg);

    if (FAILED(__super::Initialize(pDesc)))
        return E_FAIL;
    if (FAILED(Ready_Components(pArg)))
        return E_FAIL;
    m_fDeadTime = 0.2f;
    m_pTransformCom->Scaling(0.15f, 0.15f, 0.15f);
    return S_OK;
}

void CEffect_Monster_Dead::Priority_Update(_float fTimeDelta)
{
    __super::Priority_Update(fTimeDelta);

}

void CEffect_Monster_Dead::Update(_float fTimeDelta)
{
    __super::Update(fTimeDelta);
}

void CEffect_Monster_Dead::Late_Update(_float fTimeDelta)
{
    __super::Late_Update(fTimeDelta);
}

HRESULT CEffect_Monster_Dead::Render()
{
    SetUp_RenderState();
    if (FAILED(__super::Render()))
        return E_FAIL;
    ReSet_RenderState();
    return S_OK;
}

void CEffect_Monster_Dead::Reset_Effects(const _float3 vPos)
{
    //한 6개 정도 몬스터 중점 기준 랜덤 생성하면 될듯
    m_pTransformCom->Set_Position(vPos);
    m_fPlayTime = 0.f;
    m_IsDead = false;

}

void CEffect_Monster_Dead::SetUp_RenderState()
{
    //m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    //m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    //m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);


    //렌더 순서 위치 잘 조정할것
}

void CEffect_Monster_Dead::ReSet_RenderState()
{
    //m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);

}

HRESULT CEffect_Monster_Dead::Ready_Components(void* pArg)
{
    /* For.Com_Texture */
    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_Texture_Effect_Dust")
        , TEXT("Com_Texture")
        , reinterpret_cast<CComponent**>(&m_pTextureCom)
    )))
        return E_FAIL;
    //메인에서 다른 씬 넘어가면 터짐ㅇㅇ
    return S_OK;
}

CEffect_Monster_Dead* CEffect_Monster_Dead::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
    CEffect_Monster_Dead* pInstance = new CEffect_Monster_Dead(pGraphic_Device);
    if (FAILED(pInstance->Initialize_Prototype()))
    {
        MSG_BOX(TEXT("Failed to Create : CEffect_Monster_Dead"));
        Safe_Release(pInstance);
    }
    return pInstance;
}

CEffectObject* CEffect_Monster_Dead::Clone(void* pArg)
{
    CEffect_Monster_Dead* pInstance = new CEffect_Monster_Dead(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX(TEXT("Failed to Cloned : CEffect_Monster_Dead"));
        Safe_Release(pInstance);
    }
    return pInstance;
}

void CEffect_Monster_Dead::Free()
{
    __super::Free();
}
