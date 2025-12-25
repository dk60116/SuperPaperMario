#include "Effect_flushing.h"

CEffect_flushing::CEffect_flushing(LPDIRECT3DDEVICE9 pGraphic_Device)
    :CEffectObject(pGraphic_Device)
{
}

CEffect_flushing::CEffect_flushing(const CEffect_flushing& Prototype)
    :CEffectObject(Prototype)
{
}

HRESULT CEffect_flushing::Initialize_Prototype()
{
    if (FAILED(__super::Initialize_Prototype()))
        return E_FAIL;    
    return S_OK;
}

HRESULT CEffect_flushing::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg)))
        return E_FAIL;

    if (FAILED(Ready_Components(pArg)))
        return E_FAIL;
    m_fDeadTime = 5.2f;

    m_pTexture = m_pSTT->ScreenCapture(0, 0, g_iWinSizeX, g_iWinSizeY);
    return S_OK;
}

void CEffect_flushing::Priority_Update(_float fTimeDelta)
{
    __super::Priority_Update(fTimeDelta);
    
    m_fTotalTimeDelta += fTimeDelta;
    m_fRadian += D3DXToRadian(60.f) * fTimeDelta;
    if (m_fRadian > D3DXToRadian(360.f))
        m_fRadian -= D3DXToRadian(360.f);
}

void CEffect_flushing::Update(_float fTimeDelta)
{
    __super::Update(fTimeDelta);
    m_pTransformCom->Bind_Timer(fTimeDelta);
}

void CEffect_flushing::Late_Update(_float fTimeDelta)
{
    //__super::Late_Update(fTimeDelta);
    m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_REALLATEBLEND, this);
    __super::Compute_CamDistance(m_pTransformCom);
}

HRESULT CEffect_flushing::Render()
{
    SetUp_RenderState();
    m_pTransformCom->Bind_Matrix();

    /*if (FAILED(m_pTextureCom->Bind_Texture(0)))
        return E_FAIL;*/

    if (FAILED(m_pGraphic_Device->SetTexture(0, m_pTexture)))
        return E_FAIL;

    CShader_Wave::SHADER_WAVE_INFO pDesc{};
    pDesc.fTotalTimeDelta = m_fTotalTimeDelta;
    pDesc.fRadian = m_fRadian;
    pDesc.fDeadTime = m_fDeadTime;
    pDesc.WorldMatrix = *m_pTransformCom->Get_WorldMatrix();
    m_pGraphic_Device->GetTransform(D3DTS_VIEW, &pDesc.ViewMatrix);
    m_pGraphic_Device->GetTransform(D3DTS_PROJECTION, &pDesc.ProjMatrix);

    pDesc.vCenterPos = _float2(m_pTransformCom->Get_State(STATE::POSITION).x, m_pTransformCom->Get_State(STATE::POSITION).y);

    m_pVIBufferCom->Bind_Buffers();
    m_pShader->Bind_Shader(&pDesc);
    m_pVIBufferCom->Render();
    m_pShader->Reset_Shader();

    ReSet_RenderState();
    return S_OK;
}

void CEffect_flushing::Reset_Effects(const _float3 vPos)
{
    __super::Reset_Effects(vPos);

    m_pTransformCom->Scaling(1.f, 1.f, 1.f);
    m_fRadian = D3DXToRadian(0.f);
    m_fTotalTimeDelta = 0.f;
    Safe_Release(m_pTexture);
    m_pTexture = m_pSTT->ScreenCapture(0, 0, g_iWinSizeX, g_iWinSizeY);
}

HRESULT CEffect_flushing::Ready_Components(void* pArg)
{
    /* For.Com_Texture */
    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_Texture_Empty")
        , TEXT("Com_Texture")
        , reinterpret_cast<CComponent**>(&m_pTextureCom)
    )))
        return E_FAIL;

    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_Shader_Wave")
        , TEXT("Com_Shader")
        , reinterpret_cast<CComponent**>(&m_pShader)
    )))
        return E_FAIL;

    CScreenToTexture::SCREENTOTEXTURE_DESC pDesc;
    pDesc.hWnd = g_hWnd;
    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
        , TEXT("Prototype_Component_ScreenToTexture")
        , TEXT("Com_ScreenToTexture")
        , reinterpret_cast<CComponent**>(&m_pSTT), &pDesc)))
        return E_FAIL;
    
    return S_OK;
}

CEffect_flushing* CEffect_flushing::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
    CEffect_flushing* pInstance = new CEffect_flushing(pGraphic_Device);
    if (FAILED(pInstance->Initialize_Prototype()))
    {
        MSG_BOX(TEXT("Failed to Create : CEffect_flushing"));
        Safe_Release(pInstance);
    }
    return pInstance;
}

CEffectObject* CEffect_flushing::Clone(void* pArg)
{
    CEffect_flushing* pInstance = new CEffect_flushing(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX(TEXT("Failed to Cloned : CEffect_flushing"));
        Safe_Release(pInstance);
    }
    return pInstance;
}

void CEffect_flushing::Free()
{
    __super::Free();
    Safe_Release(m_pShader);
    Safe_Release(m_pSTT);
    Safe_Release(m_pTexture);
}