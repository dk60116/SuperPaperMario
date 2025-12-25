#include "EffectObject.h"
#include "GameInstance.h"

CEffectObject::CEffectObject(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CGameObject{ pGraphic_Device }
{
}

CEffectObject::CEffectObject(const CEffectObject& Prototype)
	: CGameObject{ Prototype.m_pGraphic_Device }
{
}

HRESULT CEffectObject::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CEffectObject::Initialize(void* pArg)
{
	if (FAILED(Ready_DefaultComponent()))
		return E_FAIL;

	m_IsDead = false;
	return S_OK;
}

void CEffectObject::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CEffectObject::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
	if (m_fPlayTime > m_fDeadTime)
	{
		Set_Dead();
	}
	m_fPlayTime += fTimeDelta;
}

void CEffectObject::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_REALLATEBLEND, this);
	__super::Compute_CamDistance(m_pTransformCom);
	Billboard_Camera(m_pTransformCom);
}

HRESULT CEffectObject::Render()
{
	SetUp_RenderState();
	if (FAILED(__super::Render()))
		return E_FAIL;

	m_pTransformCom->Bind_Matrix();

	if (FAILED(m_pTextureCom->Bind_Texture(0)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();
	m_pVIBufferCom->Render();
	ReSet_RenderState();

	return S_OK;
}


HRESULT CEffectObject::Ready_DefaultComponent()
{
	CTransform::TRANSFORM_DESC transformDesc{};
	transformDesc.fSpeedPerSec = 0.f;
	transformDesc.fRotationPerSec = D3DXToRadian(0.f);

	if (FAILED(Add_Component(0, TEXT("Prototype_Component_Transform"),
		TEXT("Com_Transform"), reinterpret_cast<CComponent**>(&m_pTransformCom), &transformDesc)))
		return E_FAIL;

	if (FAILED(Add_Component(0, TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), reinterpret_cast<CComponent**>(&m_pVIBufferCom))))
		return E_FAIL;

	return S_OK;
}

void CEffectObject::Reset_Effects(const _float3 vPos)
{
	m_pTransformCom->Set_Position(vPos);
	m_fPlayTime = 0.f;
	m_IsDead = false;
}

void CEffectObject::Billboard_Camera(CTransform* pTransform)
{
	_float4x4 vViewMat{};
	m_pGraphic_Device->GetTransform(D3DTS_VIEW, &vViewMat);
	D3DXMatrixInverse(&vViewMat, nullptr, &vViewMat);

	pTransform->Set_State(STATE::RIGHT, *reinterpret_cast<_float3*>(&vViewMat.m[0]));
	pTransform->Set_State(STATE::LOOK, *reinterpret_cast<_float3*>(&vViewMat.m[2]));
}

void CEffectObject::SetUp_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	m_pGraphic_Device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_ZENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
}

void CEffectObject::ReSet_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	m_pGraphic_Device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_ZENABLE, TRUE);
}

void CEffectObject::Free()

{
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pVIBufferCom);
	__super::Free();
}
