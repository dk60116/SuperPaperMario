#include "Elevator.h"


CElevator::CElevator(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CTrigger{ pGraphic_Device }
{
}

CElevator::CElevator(const CElevator& Prototype)
	: CTrigger(Prototype)
{
}

HRESULT CElevator::Initialize(void* pArg)
{
	if (nullptr == pArg)
		return E_FAIL;

	ELEVATOR_DESC* pDesc = static_cast<ELEVATOR_DESC*>(pArg);

	if (FAILED(Ready_Static_Components()))
		return E_FAIL;

	// 시작 위치 지정.
	m_pTransformCom->Bind_Matrix();
	m_pTransformCom->Set_State(STATE::POSITION, pDesc->vStartPos);
	
	m_eRotationType = pDesc->eRotateType;

	m_fRotateTime = pDesc->fRotationTime;
	m_fCurrentTime = m_fRotateTime;

	if (FAILED(Ready_Components(pDesc)))
		return E_FAIL;

	

	_float3 vScale = m_pTransformCom->Get_State(STATE::SCALE);
	vScale.x *= pDesc->fScaleRate;
	
	if (m_eRotationType == ROTATE_TYPE::ROTATE_X)
		m_pTransformCom->Set_Rotation({0.f, 0.f, 90.f});
	
	/*if (m_eRotationType == ROTATE_TYPE::ROTATE_X)
		vScale.y *= pDesc->fScaleRate;
	else if (m_eRotationType == ROTATE_TYPE::ROTATE_Y)
		vScale.x *= pDesc->fScaleRate;*/

	m_pTransformCom->Set_Scale(vScale);

	return S_OK;
}

HRESULT CElevator::Initialize_Prototype()
{
	m_eCollisionGroup = COLLISIONGROUP::TRIGGER;
	return S_OK;
}

void CElevator::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);

	if (m_eRotationType == ROTATE_TYPE::ROTATE_X)
		m_pTransformCom->Turn({ 1.f, 0.f, 0.f }, fTimeDelta);
	else if (m_eRotationType == ROTATE_TYPE::ROTATE_Y)
		m_pTransformCom->Turn({ 0.f, 1.f, 0.f }, fTimeDelta);
	

}

void CElevator::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CElevator::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);

	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_BLEND, this);
	__super::Compute_CamDistance(m_pTransformCom);
}

HRESULT CElevator::Render()
{
	// 정점에 월드 Matrix 적용.
	m_pTransformCom->Bind_Matrix();

	if (FAILED(m_pTextureCom->Bind_Texture(0)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();
	SetOn_RenderState();
	m_pVIBufferCom->Render();
	Reset_RenderState();

	return S_OK;
}

void CElevator::On_Overlap_Enter(CGameObject* pOther)
{
}

void CElevator::On_Overlap_Stay(CGameObject* pOther)
{

}

void CElevator::On_Overlap_Exit(CGameObject* pOther)
{
}


void CElevator::SetOn_RenderState()
{
	m_pGraphic_Device->GetTransform(D3DTS_PROJECTION, &m_ProjMat);

	_float4x4 m_ProjMatrix{};
	D3DXMatrixPerspectiveFovLH(&m_ProjMatrix, D3DXToRadian(m_pGameInstance->Is2D() ? 30.f : 60.f), static_cast<_float>(g_iWinSizeX) / g_iWinSizeY, 0.1f, 100.f);
	m_pGraphic_Device->SetTransform(D3DTS_PROJECTION, &m_ProjMatrix);

	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHAREF, 128);
    m_pGraphic_Device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);


}

void CElevator::Reset_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	m_pGraphic_Device->SetTransform(D3DTS_PROJECTION, &m_ProjMat);
}

HRESULT CElevator::Ready_Static_Components()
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

HRESULT CElevator::Ready_Components(ELEVATOR_DESC* pDesc)
{
	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(ENUM_CLASS(pDesc->eLevel)
		, TEXT("Prototype_Component_Texture_Elevator")
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;

	return S_OK;
}



CElevator* CElevator::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CElevator* pInstance = new CElevator(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CElevator"));
	}
	return pInstance;
}

CGameObject* CElevator::Clone(void* pArg)
{
	CElevator* pInstance = new CElevator(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CElevator"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CElevator::Free()
{
	if (m_pActor)
	{
		m_pGameInstance->Remove_ActorFromScene(m_pActor);
		m_pActor->release();
		m_pActor = nullptr;
	}
	__super::Free();
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pTextureCom);
}

void CElevator::Destroy()
{
	if (m_pActor)
	{
		m_pGameInstance->Remove_ActorFromScene(m_pActor);
		m_pActor->release();
		m_pActor = nullptr;
	}
}
