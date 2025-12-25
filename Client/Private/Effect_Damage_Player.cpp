#include "Effect_Damage_Player.h"

CEffect_Damage_Player::CEffect_Damage_Player(LPDIRECT3DDEVICE9 pGraphic_Device)
    :CEffectObject(pGraphic_Device)
{
}

CEffect_Damage_Player::CEffect_Damage_Player(const CEffect_Damage_Player& Prototype)
    :CEffectObject(Prototype)
{
}

HRESULT CEffect_Damage_Player::Initialize_Prototype()
{
    if (FAILED(__super::Initialize_Prototype()))
        return E_FAIL;
    return S_OK;
}

HRESULT CEffect_Damage_Player::Initialize(void* pArg)
{
    DAMAGE_PLAYER_INFO* pDesc = static_cast<DAMAGE_PLAYER_INFO*>(pArg);

    if (FAILED(__super::Initialize(pDesc)))
        return E_FAIL;
    if (FAILED(Ready_Components(pArg)))
        return E_FAIL;
    m_fDeadTime = 1.5f;
    return S_OK;
}
//셰이더로 절반을 회전시키기.
void CEffect_Damage_Player::Priority_Update(_float fTimeDelta)
{
    __super::Priority_Update(fTimeDelta);
    _float3 vPos = m_pTransformCom->Get_State(STATE::POSITION);
    vPos.y -= 0.03f;
    m_pFontTransformCom->Set_Position(vPos);
}

void CEffect_Damage_Player::Update(_float fTimeDelta)
{
    __super::Update(fTimeDelta);
    m_pTransformCom->Bind_Timer(fTimeDelta);
    m_pFontTransformCom->Bind_Timer(fTimeDelta);
}

void CEffect_Damage_Player::Late_Update(_float fTimeDelta)
{
    __super::Late_Update(fTimeDelta);
    __super::Billboard_Camera(m_pFontTransformCom);

}

HRESULT CEffect_Damage_Player::Render()
{
    if (FAILED(__super::Render()))
        return E_FAIL;
    SetUp_RenderState();
    m_pFontTransformCom->Bind_Matrix();

    if (FAILED(m_pFontTextureCom->Bind_Texture(1)))
        return E_FAIL;
    
    m_pVIBufferCom->Render();
    ReSet_RenderState();

    return S_OK;
}

void CEffect_Damage_Player::Reset_Effects(const _float3 vPos)
{
    __super::Reset_Effects(vPos);
    m_pTransformCom->Scaling(0.f, 0.f, 0.f);
    m_pFontTransformCom->Scaling(0.f, 0.f, 0.f);

    _float3 Scale = _float3(2.8f, 2.8f, 1.f);
    _float3 FontScale = _float3(0.7f, 0.65f, 1.f);

    m_pTransformCom->Do_Scale(Scale, 0.1f);
    m_pFontTransformCom->Do_Scale(FontScale, 0.1f);

    
    m_pTransformCom->Set_Rotation(_float3(180.f, 0.f, 0.f));
    m_pFontTransformCom->Set_Rotation(_float3(180.f, 0.f, 0.f));
}

void CEffect_Damage_Player::SetUp_RenderState()
{
    m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);

    m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    m_pGraphic_Device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    m_pGraphic_Device->SetRenderState(D3DRS_ZENABLE, FALSE);
    m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
    m_pGraphic_Device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
    m_pGraphic_Device->SetRenderState(D3DRS_ALPHAREF, 128);

}

void CEffect_Damage_Player::ReSet_RenderState()
{
    m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
    m_pGraphic_Device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    m_pGraphic_Device->SetRenderState(D3DRS_ZENABLE, TRUE);
}

HRESULT CEffect_Damage_Player::Ready_Components(void* pArg)
{
    /* For.Com_Texture */
    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_Texture_Effect_Damage_Player")
        , TEXT("Com_Texture")
        , reinterpret_cast<CComponent**>(&m_pTextureCom)
    )))
        return E_FAIL;

    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_Texture_Damage_Font")
        , TEXT("Com_Texture2")
        , reinterpret_cast<CComponent**>(&m_pFontTextureCom)
    )))
        return E_FAIL;

    CTransform::TRANSFORM_DESC transformDesc{};
    transformDesc.fSpeedPerSec = 0.f;
    transformDesc.fRotationPerSec = D3DXToRadian(0.f);

    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_Transform")
        ,TEXT("Com_Transform2"),
        reinterpret_cast<CComponent**>(&m_pFontTransformCom), &transformDesc)))
        return E_FAIL;

    //m_pTextureCom
    //    m_pFontTextureCom
    return S_OK;
}

CEffect_Damage_Player* CEffect_Damage_Player::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
    CEffect_Damage_Player* pInstance = new CEffect_Damage_Player(pGraphic_Device);
    if (FAILED(pInstance->Initialize_Prototype()))
    {
        MSG_BOX(TEXT("Failed to Create : CEffect_Damage_Player"));
        Safe_Release(pInstance);
    }
    return pInstance;
}

CEffectObject* CEffect_Damage_Player::Clone(void* pArg)
{
    CEffect_Damage_Player* pInstance = new CEffect_Damage_Player(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX(TEXT("Failed to Cloned : CEffect_Damage_Player"));
        Safe_Release(pInstance);
    }
    return pInstance;
}

void CEffect_Damage_Player::Free()
{
    __super::Free(); 
    Safe_Release(m_pFontTransformCom);
    Safe_Release(m_pFontTextureCom);
}