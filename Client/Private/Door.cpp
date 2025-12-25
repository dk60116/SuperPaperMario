#include "Door.h"


CDoor::CDoor(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CTrigger{ pGraphic_Device }
	, m_pClientInstance{ CClientInstance::GetInstance() }
{
	Safe_AddRef(m_pClientInstance);
}

CDoor::CDoor(const CDoor& Prototype)
	: CTrigger(Prototype)
	, m_pClientInstance{ Prototype.m_pClientInstance }
{
	Safe_AddRef(m_pClientInstance);
}

HRESULT CDoor::Initialize(void* pArg)
{
	if (nullptr == pArg)
		return E_FAIL;

	DOOR_DESC* pDoorDesc = static_cast<DOOR_DESC*>(pArg);

	if (FAILED(Ready_Static_Components()))
		return E_FAIL;

	// 시작 위치 지정.
	m_pTransformCom->Bind_Matrix();
	m_pTransformCom->Set_State(STATE::POSITION, pDoorDesc->vPos);
	m_pTransformCom->Set_Scale(_float3{ 2.f, 2.f, 2.f });
	m_eNext_Level = pDoorDesc->next_level;
	/* 하위 객체들 정의해주기.*/
	if (FAILED(Ready_Child_Objects(pDoorDesc)))
		return E_FAIL;
	m_iLevel = ENUM_CLASS(pDoorDesc->eLevel);

	_float3 vPos = m_pTransformCom->Get_State(STATE::POSITION);
	_float3 vScale = m_pTransformCom->Get_State(STATE::SCALE);
	PxTransform transform(PxVec3(vPos.x, vPos.y, vPos.z));
	PxBoxGeometry geometry(vScale.x * 0.5f, vScale.y * 0.5f, vScale.z * 1.f);
	m_pActor = m_pGameInstance->Create_triggerActor(&transform,
		&geometry,
		PxActorTypeFlag::eRIGID_DYNAMIC,
		nullptr,
		this);
	m_pActor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true);
	m_pGameInstance->Add_ActorToScene(m_pActor);


	CBoxCollider::BOXCOLLIIDER_DESC eBoxColliderDesc;
	eBoxColliderDesc.bIsTrigger = false;
	eBoxColliderDesc.eColliderShape = CCollider::SHAPE::BOX;
	eBoxColliderDesc.pGameObject = this;
	eBoxColliderDesc.pOwnerTransform = m_pTransformCom;
	eBoxColliderDesc.vScale = vScale;
	eBoxColliderDesc.iLevel = ENUM_CLASS(pDoorDesc->eLevel);
	eBoxColliderDesc.bIsTrigger = true;
	eBoxColliderDesc.collisonMask = static_cast<PxU32>(COLLISIONGROUP::PLAYER);

	// Collider 추가.
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_BoxCollider"),
		TEXT("Com_Collider"), reinterpret_cast<CComponent**>(&m_pColliderCom2D), &eBoxColliderDesc)))
		return E_FAIL;

	/*m_pGameInstance->Subscribe(ENUM_CLASS(pDoorDesc->eLevel), TEXT("PlayerInfo_Save"), this, [this](void* pData) {
		PLAYER_DATA_INFO* pPlayerInfo = static_cast<PLAYER_DATA_INFO*>(pData);
		m_pClientInstance->Confirm_Data(L"Player_Data", CClientData::Create(
			pPlayerInfo));
		});*/

	m_pGameInstance->Add_ColliderGroup(ENUM_CLASS(pDoorDesc->eLevel), m_eObjectType, { m_pColliderCom2D, CCollider::STATUS::NONE });
	m_pLeftDoor->Render_Mode_Change();
	m_pRightDoor->Render_Mode_Change();
	m_pLeftDoor->Open_Door();
	m_pRightDoor->Open_Door();
	return S_OK;
}

HRESULT CDoor::Initialize_Prototype()
{
	m_eCollisionGroup = COLLISIONGROUP::TRIGGER;
	m_eObjectType = OBJECTTYPE::OBJECT_TRIGGER;
	return S_OK;
}

void CDoor::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CDoor::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);

	switch (m_eDoorState)
	{
	case DOOR_CLOSE:
		m_IsOpen = false;
		break;
	case DOOR_OPENING:
		if (m_pLeftDoor->IsNotTurning() && m_pRightDoor->IsNotTurning())
		{
			m_eDoorState = DOOR_OPEN;
			m_IsLateTime = 0.2f;
		}
		break;
	case DOOR_OPEN:
		m_IsLateTime -= fTimeDelta;
		if (m_IsLateTime <= 0.f)
		{
			m_eDoorState = DOOR_CLOSING;
			m_pLeftDoor->Render_Mode_Change();
			m_pRightDoor->Render_Mode_Change();
			m_pLeftDoor->Close_Door();
			m_pRightDoor->Close_Door();
		}
		break;
	case DOOR_CLOSING:
		if (m_pLeftDoor->IsNotTurning() && m_pRightDoor->IsNotTurning())
		{
			/*CMario* pMario = static_cast<CMario*>(m_pGameInstance->Get_GameObject(m_iLevel, TEXT("Layer_Mario")));
			PLAYER_DATA_INFO* pPlayerInfo = new PLAYER_DATA_INFO;
			pPlayerInfo->iHp = pMario->Get_Hp();
			pPlayerInfo->iCoin = pMario->Get_Coin();
			pPlayerInfo->iScore = pMario->Get_Score();
			pPlayerInfo->iMaxHp = pMario->Get_MaxHp();
			m_pGameInstance->Publish(m_iLevel, TEXT("PlayerInfo_Save"), pPlayerInfo);*/

			if (m_pLeftDoor->IsLateRender() && m_pRightDoor->IsLateRender())
			{
				m_eDoorState = DOOR_TELEPORT;
				m_IsLateTime = 2.f;
				m_pGameInstance->Publish(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Set_Dark"));
				// Fade OUT 
			}
			else
			{
				m_eDoorState = DOOR_CLOSE;
			}
		}
		break;
	case DOOR_TELEPORT:
		if (m_pLeftDoor->IsLateRender() && m_pRightDoor->IsLateRender())
		{
			m_IsLateTime -= fTimeDelta;
			if (m_IsLateTime <= 0.f)
			{

				BASE_DESC pBaseDesc;
				pBaseDesc.eLevel = m_eNext_Level;
				m_pGameInstance->Publish(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Set_Next_Level"), &pBaseDesc);
				return;

				// 텔레 포트 로직이 들어가 있어야 함 
				//Teleport();
				//m_eDoorState = DOOR_OPENING;
				//// Fade IN
				//m_pGameInstance->Publish(m_iLevel, TEXT("Set_Light"));
				//m_pLeftDoor->Open_Door();
				//m_pRightDoor->Open_Door();
			}

		}
		break;
	}

}

void CDoor::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);

	m_pBlackDoor->Late_Update(fTimeDelta);
	m_pLeftDoor->Late_Update(fTimeDelta);
	m_pRightDoor->Late_Update(fTimeDelta);

	if (m_IsOpenTime > 0.f)
		m_IsOpenTime -= fTimeDelta;

}

HRESULT CDoor::Render()
{

	return S_OK;
}

void CDoor::On_Overlap_Enter(CCollider* pOther)
{
	__super::On_Overlap_Enter(pOther);
}

void CDoor::On_Overlap_Stay(CCollider* pOther)
{
	__super::On_Overlap_Stay(pOther);
	if (!m_pGameInstance->Is2D()) return;

	CMario* pPlayer{ nullptr };
	pPlayer = dynamic_cast<CMario*>(pOther->Get_Owner());
	if (pPlayer == nullptr) return;

	if (!m_IsOpen && m_pGameInstance->Get_Input()->GetKey(UP))
	{
		m_IsOpen = true;
		m_pLeftDoor->Open_Door();
		m_pRightDoor->Open_Door();
		m_eDoorState = DOOR_OPENING;
	}
}

void CDoor::On_Overlap_Exit(CCollider* pOther)
{
	__super::On_Overlap_Exit(pOther);
}

void CDoor::On_Overlap_Enter(CGameObject* pOther)
{
	__super::On_Overlap_Enter(pOther);
}

void CDoor::On_Overlap_Stay(CGameObject* pOther)
{
	__super::On_Overlap_Stay(pOther);

}

void CDoor::On_Overlap_Exit(CGameObject* pOther)
{
	__super::On_Overlap_Exit(pOther);
}

void CDoor::SetOn_RenderState()
{
}

void CDoor::Reset_RenderState()
{

}

void CDoor::Teleport()
{
	//m_pTransformCom->Add_Position(m_vDoorAddVec[door_id]);
	PxTransform vPos = m_pActor->getGlobalPose();
	vPos.p.x += m_vDoorAddVec[door_id].x;
	vPos.p.y += m_vDoorAddVec[door_id].y;
	vPos.p.z += m_vDoorAddVec[door_id].z;
	m_pActor->setGlobalPose(vPos);
	m_pLeftDoor->Add_Position(m_vDoorAddVec[door_id]);
	m_pRightDoor->Add_Position(m_vDoorAddVec[door_id]);
	m_pBlackDoor->Add_Position(m_vDoorAddVec[door_id]);

	m_pTransformCom->Set_Position(_float3(
		m_pActor->getGlobalPose().p.x,
		m_pActor->getGlobalPose().p.y,
		m_pActor->getGlobalPose().p.z
	));
	for (auto& el : m_TriggerList)
	{
		COLLISIONGROUP eCollisionGroup = el->Get_CollisionGroup();
		CMario* pPlayer{ nullptr };
		pPlayer = dynamic_cast<CMario*>(el);
		switch (eCollisionGroup)
		{
		case COLLISIONGROUP::PLAYER:
			pPlayer->ForceMovePlayer(
				_float3(
					m_pActor->getGlobalPose().p.x,
					m_pActor->getGlobalPose().p.y,
					m_pActor->getGlobalPose().p.z
				), 0.1f);
			break;
		}
	}
	if (door_id == 0)
		door_id = 1;
	else
		door_id = 0;
}

HRESULT CDoor::Ready_Static_Components()
{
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

HRESULT CDoor::Ready_Child_Objects(STATIC_TILE_DESC* eDoorDesc)
{
	CLeftDoor::LEFTDOOR_DESC eLeftDoorDesc{};
	CRightDoor::RIGHTDOOR_DESC eRightDoorDesc{};
	CBlackDoor::BLACKDOOR_DESC eBlackDoorDesc{};
	CBase* pClone{ nullptr };

	eLeftDoorDesc.eLevel = eDoorDesc->eLevel;
	eLeftDoorDesc.vStartPos = eDoorDesc->vPos + _float3{ -1.f, 0.f, 0.f };
	eLeftDoorDesc.iTextureNumber = 0;


	pClone = m_pGameInstance
		->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(eDoorDesc->eLevel)
			, TEXT("Prototype_GameObject_LeftDoor"), &eLeftDoorDesc);

	if (nullptr == pClone)
		return E_FAIL;

	m_pLeftDoor = static_cast<CLeftDoor*>(pClone);

	eRightDoorDesc.eLevel = eDoorDesc->eLevel;
	eRightDoorDesc.vStartPos = eDoorDesc->vPos + _float3{ 1.f, 0.f, 0.f };
	eRightDoorDesc.iTextureNumber = 1;

	pClone = m_pGameInstance
		->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(eDoorDesc->eLevel)
			, TEXT("Prototype_GameObject_RightDoor"), &eRightDoorDesc);

	if (nullptr == pClone)
		return E_FAIL;

	m_pRightDoor = static_cast<CRightDoor*>(pClone);


	eBlackDoorDesc.eLevel = eDoorDesc->eLevel;
	eBlackDoorDesc.vStartPos = eDoorDesc->vPos + _float3{ 0.f, 0.f, 0.0001f };
	eBlackDoorDesc.iTextureNumber = 2;

	pClone = m_pGameInstance
		->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(eDoorDesc->eLevel)
			, TEXT("Prototype_GameObject_BlackDoor"), &eBlackDoorDesc);

	if (nullptr == pClone)
		return E_FAIL;

	m_pBlackDoor = static_cast<CBlackDoor*>(pClone);

	return S_OK;
}

CDoor* CDoor::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CDoor* pInstance = new CDoor(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CDoor"));
	}
	return pInstance;
}

CGameObject* CDoor::Clone(void* pArg)
{
	CDoor* pInstance = new CDoor(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CDoor"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CDoor::Free()
{

	Safe_Release(m_pClientInstance);
	if (m_pActor)
	{
		m_pGameInstance->Remove_ActorFromScene(m_pActor);
		m_pActor->release();
		m_pActor = nullptr;
	}
	__super::Free();
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pLeftDoor);
	Safe_Release(m_pRightDoor);
	Safe_Release(m_pBlackDoor);
}

void CDoor::Destroy()
{
	if (m_pActor)
	{
		m_pGameInstance->Remove_ActorFromScene(m_pActor);
		m_pActor->release();
		m_pActor = nullptr;
	}

}
