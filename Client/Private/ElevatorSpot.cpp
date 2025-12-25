#include "ElevatorSpot.h"


CElevatorSpot::CElevatorSpot(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CTrigger{ pGraphic_Device }
{
}

CElevatorSpot::CElevatorSpot(const CElevatorSpot& Prototype)
	: CTrigger(Prototype)
{
}

HRESULT CElevatorSpot::Initialize(void* pArg)
{
	if (nullptr == pArg)
		return E_FAIL;

	ELEVATORSPOT_DESC* pDesc = static_cast<ELEVATORSPOT_DESC*>(pArg);

	if (FAILED(Ready_Static_Components()))
		return E_FAIL;

	// 시작 위치 지정.
	m_pTransformCom->Bind_Matrix();
	m_pTransformCom->Set_State(STATE::POSITION, pDesc->vStartPos);

	m_iIndex = pDesc->iIndex;

	if (FAILED(Ready_Components(pDesc)))
		return E_FAIL;

	m_pElevatorGroup = pDesc->pElevatorGroup;

	_float3 vPos = m_pTransformCom->Get_State(STATE::POSITION);
	_float3 vScale = m_pTransformCom->Get_State(STATE::SCALE);
	PxTransform transform(PxVec3(vPos.x, vPos.y, vPos.z));
	PxBoxGeometry geometry(vScale.x * 0.5f, vScale.y * 0.5f, vScale.z * 1.f);
	m_pActor = m_pGameInstance->Create_triggerActor(&transform,
		&geometry,
		PxActorTypeFlag::eRIGID_STATIC,
		nullptr,
		this);

	m_pGameInstance->Add_ActorToScene(m_pActor);

	CBoxCollider::BOXCOLLIIDER_DESC eBoxColliderDesc;
	eBoxColliderDesc.bIsTrigger = false;
	eBoxColliderDesc.eColliderShape = CCollider::SHAPE::BOX;
	eBoxColliderDesc.pGameObject = this;
	eBoxColliderDesc.pOwnerTransform = m_pTransformCom;
	eBoxColliderDesc.vScale = vScale;
	eBoxColliderDesc.iLevel = ENUM_CLASS(pDesc->eLevel);
	eBoxColliderDesc.bIsTrigger = true;
	eBoxColliderDesc.collisonMask = static_cast<PxU32>(COLLISIONGROUP::PLAYER);

	// Collider 추가.
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_BoxCollider"),
		TEXT("Com_Collider"), reinterpret_cast<CComponent**>(&m_pColliderCom2D), &eBoxColliderDesc)))
		return E_FAIL;

	m_pGameInstance->Add_ColliderGroup(ENUM_CLASS(pDesc->eLevel), m_eObjectType, { m_pColliderCom2D, CCollider::STATUS::NONE });

	return S_OK;
}

HRESULT CElevatorSpot::Initialize_Prototype()
{
	m_eCollisionGroup = COLLISIONGROUP::TRIGGER;
	m_eObjectType = CGameObject::OBJECTTYPE::OBJECT_TRIGGER;
	
	return S_OK;
}

void CElevatorSpot::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CElevatorSpot::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CElevatorSpot::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);

	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_BLEND, this);
	__super::Compute_CamDistance(m_pTransformCom);
}

HRESULT CElevatorSpot::Render()
{
	// 정점에 월드 Matrix 적용.
	m_pTransformCom->Bind_Matrix();

	if (FAILED(m_pTextureCom->Bind_Texture(1)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();
	SetOn_RenderState();
	m_pVIBufferCom->Render();
	Reset_RenderState();

	return S_OK;
}

void CElevatorSpot::On_Overlap_Enter(CCollider* pOther)
{
	__super::On_Overlap_Enter(pOther);
}

void CElevatorSpot::On_Overlap_Stay(CCollider* pOther)
{
	__super::On_Overlap_Stay(pOther);

	CMario* pPlayer = nullptr;
	pPlayer = dynamic_cast<CMario*>(pOther->Get_Owner());
	if (pPlayer == nullptr) return;

	CCollider* pCollider = { nullptr };
	CTransform* pTransform = { nullptr };
	if (m_iIndex == 0 && !pPlayer->Is_Platform() &&
		m_pElevatorGroup->Get_PossibleSync() &&
		!m_pElevatorGroup->Is_Ride() &&
		m_bEnabled)
	{
		pCollider = static_cast<CCollider*>(pPlayer->Get_Component(L"Com_Collider"));
		pTransform = static_cast<CTransform*>(pPlayer->Get_Component(L"Com_Transform"));
		Sync_Elevator(pCollider, pTransform);
		pPlayer->Set_Platform(true);
	}
}

void CElevatorSpot::On_Overlap_Exit(CCollider* pOther)
{
	__super::On_Overlap_Exit(pOther);
}

void CElevatorSpot::On_Overlap_Enter(CGameObject* pOther)
{
	__super::On_Overlap_Enter(pOther);
}

void CElevatorSpot::On_Overlap_Stay(CGameObject* pOther)
{
	__super::On_Overlap_Stay(pOther);

	COLLISIONGROUP eCollisionGroup = pOther->Get_CollisionGroup();
	CTransform* pTransform = { nullptr };
	CMario* pPlayer = nullptr;
	CCollider* pCollider = { nullptr };
	switch (eCollisionGroup)
	{
	case COLLISIONGROUP::PLAYER:
		{
			pPlayer = dynamic_cast<CMario*>(pOther);
			if (nullptr == pPlayer) return;
			if (m_iIndex == 0 && !pPlayer->Is_Platform() && 
				m_pElevatorGroup->Get_PossibleSync() && 
				!m_pElevatorGroup->Is_Ride() && 
				m_bEnabled)
			{
				pCollider = static_cast<CCollider*>(pPlayer->Get_Component(L"Com_Collider"));
				pTransform = static_cast<CTransform*>(pPlayer->Get_Component(L"Com_Transform"));
				Sync_Elevator(pCollider, pTransform);
				pPlayer->Set_Platform(true);
			} 
			break;
		}
	}
}

void CElevatorSpot::On_Overlap_Exit(CGameObject* pOther)
{
	__super::On_Overlap_Exit(pOther);
}

void CElevatorSpot::SetOn_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHAREF, 128);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);

	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

}

void CElevatorSpot::Reset_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);

}

// Group에 Sync
//void CElevatorSpot::Sync_Elevator(CTransform* pTransform)
//{
//	if (m_pElevatorGroup->Get_PossibleSync())
//	{
//		pTransform->Set_State(STATE::POSITION, m_pTransformCom->Get_State(STATE::POSITION));
//		// Collider도 동기화.
//		m_pElevatorGroup->Sync_Elevator(pTransform);
//	}
//}

void CElevatorSpot::Sync_Elevator(CCollider* pCollider, CTransform* pTransform)
{
	if (m_pElevatorGroup->Get_PossibleSync())
	{
		pCollider->Set_Position(m_pTransformCom->Get_State(STATE::POSITION));
		pTransform->Set_State(STATE::POSITION, m_pTransformCom->Get_State(STATE::POSITION));
		// Collider도 동기화.
		m_pElevatorGroup->Sync_Elevator(pTransform);
	}
}

// Group에 내리기.
void CElevatorSpot::GetOff_Elevator()
{
	if (m_pElevatorGroup->Get_PossibleSync())
		m_pElevatorGroup->GetOff_Elevator();
}

HRESULT CElevatorSpot::Ready_Static_Components()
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

HRESULT CElevatorSpot::Ready_Components(ELEVATORSPOT_DESC* pDesc)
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


CElevatorSpot* CElevatorSpot::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CElevatorSpot* pInstance = new CElevatorSpot(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CElevatorSpot"));
	}
	return pInstance;
}

CGameObject* CElevatorSpot::Clone(void* pArg)
{
	CElevatorSpot* pInstance = new CElevatorSpot(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CElevatorSpot"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CElevatorSpot::Free()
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
	m_pElevatorGroup = nullptr;

}

void CElevatorSpot::Destroy()
{
	// 다음 충돌 시 충돌체를 미리 없애두어야함.
	if (m_pActor)
	{
		m_pGameInstance->Remove_ActorFromScene(m_pActor);
		m_pActor->release();
		m_pActor = nullptr;
	}
	m_pElevatorGroup = nullptr;
}
