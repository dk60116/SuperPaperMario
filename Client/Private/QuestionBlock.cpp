#include "QuestionBlock.h"


CQuestionBlock::CQuestionBlock(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CBaseCube{ pGraphic_Device }
{
}

CQuestionBlock::CQuestionBlock(const CQuestionBlock& Prototype)
	: CBaseCube(Prototype)
	
{
}

HRESULT CQuestionBlock::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(nullptr)))
		return E_FAIL;

	if (nullptr == pArg)
		return E_FAIL;

	CUBE_DESC* pCubeDesc = static_cast<CUBE_DESC*>(pArg);

	if (FAILED(Ready_Components(pCubeDesc)))
		return E_FAIL;

	if (FAILED(Initialize_Components(pCubeDesc)))
		return E_FAIL;

	if (FAILED(Ready_Items(pCubeDesc)))
		return E_FAIL;

	m_iLevel = ENUM_CLASS(pCubeDesc->eLevel);
	
	CBoxCollider::BOXCOLLIIDER_DESC eBoxColliderDesc;
	eBoxColliderDesc.bIsTrigger = false;
	eBoxColliderDesc.eColliderShape = CCollider::SHAPE::BOX;
	eBoxColliderDesc.pGameObject = this;
	eBoxColliderDesc.pOwnerTransform = m_pTransformCom;
	eBoxColliderDesc.vScale = pCubeDesc->vScale;
	eBoxColliderDesc.iLevel = ENUM_CLASS(pCubeDesc->eLevel);
	eBoxColliderDesc.collisonMask = static_cast<PxU32>(COLLISIONGROUP::PLAYER) | static_cast<PxU32>(COLLISIONGROUP::ENEMY);

	// Collider 추가.
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_BoxCollider"),
		TEXT("Com_Collider"), reinterpret_cast<CComponent**>(&m_pColliderCom), &eBoxColliderDesc)))
		return E_FAIL;

	m_pGameInstance->Add_ColliderGroup(ENUM_CLASS(pCubeDesc->eLevel), m_eObjectType, { m_pColliderCom, CCollider::STATUS::NONE });

	/*m_pGameInstance->Subscribe(m_iLevel, TEXT("EventBlock2D_CollisionLock"), this, [this](void* pData) {
		m_IsInvincible = true;
		});*/

	return S_OK;
}

HRESULT CQuestionBlock::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	m_eCollisionGroup = COLLISIONGROUP::EVENT_BLOCK;
	m_eObjectType = OBJECTTYPE::OBJECT_EVENT_BLOCK;

	return S_OK;
}

void CQuestionBlock::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);

	// Item 생명 주기 관리
	if (m_pItem && m_pItem->Get_Dead())
	{
		Safe_Release(m_pItem);
	}

	if (m_pItem)
	{
		m_pItem->Priority_Update(fTimeDelta);
	}

	if (m_IsMove)
	{
		_float3 vPos = m_pTransformCom->Get_State(STATE::POSITION);

		// 1. 올라가는 중
		if (!m_IsBounceUp && !m_IsBounceDown)
		{
			m_IsBounceUp = true; // 처음 충돌 시
		}

		if (m_IsBounceUp)
		{
			vPos.y += m_fBounceSpeed * fTimeDelta; // 위로 이동
			if (vPos.y >= m_vPrevPos.y + m_fBounceHeight)
			{
				vPos.y = m_vPrevPos.y + m_fBounceHeight;
				m_IsBounceUp = false;
				m_IsBounceDown = true;
			}
			m_pTransformCom->Set_State(STATE::POSITION, vPos);
		}
		// 2. 내려오는 중
		else if (m_IsBounceDown)
		{
			vPos.y -= m_fBounceSpeed * fTimeDelta;
			if (vPos.y <= m_vPrevPos.y)
			{
				vPos.y = m_vPrevPos.y;
				m_IsBounceDown = false;
				m_IsEvent = true; // 끝!
				m_IsMove = false;

			}
			m_pTransformCom->Set_State(STATE::POSITION, vPos);
		}
	}

	//m_IsInvincible = false;
}

void CQuestionBlock::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
	if (m_pItem)
	{
		m_pItem->Update(fTimeDelta);
	}
}

void CQuestionBlock::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	// 아이템 생명주기 관리.
	if (m_pItem)
		m_pItem->Late_Update(fTimeDelta);



	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_NONBLEND, this);
}

HRESULT CQuestionBlock::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;
	// 정점에 월드 Matrix 적용.
	m_pTransformCom->Bind_Matrix();

	// 들썩하면 => 이미지 바꾸기.
	if (FAILED(m_pTextureCom->Bind_Texture(m_iTextureIdx)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();
	m_pVIBufferCom->Render();


	return S_OK;
}

void CQuestionBlock::On_Collision_Enter(CCollider* pOther)
{
	if (m_IsInvincible) return;

	CMario* pPlayer = { nullptr };
	pPlayer = dynamic_cast<CMario*>(pOther->Get_Owner());
	if (nullptr == pPlayer) return;

	CPhysics* pPhysics = nullptr;
	_float3 vPos{};
	_float3 vMarioPos{};
	_float3 vVelocity{};
	_float3 vPushVector = {};

	if (m_pGameInstance->Is2D())
	{
		// 본인의 pushVector
		vPushVector = CCollisionUtils::Get_PushVector2D({ m_pColliderCom->Get_Min(), m_pColliderCom->Get_Max() },
			{ pOther->Get_Min(), pOther->Get_Max() });

		if (vPushVector.y < 0.f)
		{
			if (!m_IsEvent && !m_pItem->Check_Enable())
			{
				m_IsEvent = true;
				m_IsMove = true;
				m_vPrevPos = m_pTransformCom->Get_State(STATE::POSITION); // 현재 위치 저장.
				m_pItem->Enable_Item();
				m_iTextureIdx = 1;
				CMonster::EVENT_BLOCK_INFO eMonsterDesc = {};

				eMonsterDesc.pCollider = m_pColliderCom;
				eMonsterDesc.aabb = {};
				m_pGameInstance->Publish(m_iLevel, TEXT("RaycastDown_HitEventBlock"), &eMonsterDesc);
			}

			//m_pGameInstance->Publish(m_iLevel, TEXT("EventBlock2D_CollisionLock"));
		}
	}

}

void CQuestionBlock::On_Collision_Stay(CCollider* pOther)
{
}


void CQuestionBlock::On_Collision_Enter(CGameObject* pOther)
{
	//if (nullptr == m_pItem) return;
	COLLISIONGROUP eCollisionGroup = pOther->Get_CollisionGroup();

	CPhysics* pPhysics = nullptr;
	CMario* pPlayer{ nullptr };
	_float3 vMarioPos{};
	_float3 vVelocity{};
	AABB playerAABB{}, blockAABB{};
	
	switch (eCollisionGroup)
	{
	case COLLISIONGROUP::PLAYER:
		pPlayer = dynamic_cast<CMario*>(pOther);
		if (nullptr == pPlayer) return;

		pPhysics = static_cast<CPhysics*>(pOther->Get_Component(L"Com_Physics"));
		vVelocity = pPhysics->Get_Velocity();
		// 충돌이 되었다는 것 부터가 이미 AABB 검출 되었다는 것.
		playerAABB = { pPhysics->Get_Min(), pPhysics->Get_Max() };
		blockAABB = { Get_Min(), Get_Max()};
		// 1. PushVector만 얻어오면 된다.
		if (playerAABB.max.y <= blockAABB.min.y + 0.01f)
		{
			if (!m_IsEvent && !m_pItem->Check_Enable())
			{
				m_IsEvent = true;
				m_IsMove = true;
				m_vPrevPos = m_pTransformCom->Get_State(STATE::POSITION); // 현재 위치 저장.
				m_pItem->Enable_Item();
				m_iTextureIdx = 1;

				CMonster::EVENT_BLOCK_INFO eMonsterDesc = {};
				eMonsterDesc.pCollider = nullptr;
				eMonsterDesc.aabb = { Get_Min(), Get_Max()};
				m_pGameInstance->Publish(m_iLevel, TEXT("RaycastDown_HitEventBlock"), &eMonsterDesc);
			}
		}
		break;
	default:
		break;
	}
}

void CQuestionBlock::On_Collision_Stay(CGameObject* pOther)
{

}

void CQuestionBlock::On_Collision_Exit(CGameObject* pOther)
{
}

HRESULT CQuestionBlock::Ready_Components(const CUBE_DESC* pArg)
{
	PxVec3 vPos = PxVec3(pArg->vPos.x, pArg->vPos.y, pArg->vPos.z);
	PxVec3 vScale = PxVec3(pArg->vScale.x, pArg->vScale.y, pArg->vScale.z);

	__super::Ready_VIBuffer();
	__super::Ready_Transform();
	__super::Ready_Texture(TEXT("Prototype_Component_Texture_QuestionBlock"), pArg->eLevel);
	__super::Ready_Collider(vPos, vScale, PxActorTypeFlag::eRIGID_DYNAMIC, true);


	return S_OK;
}

HRESULT CQuestionBlock::Initialize_Components(const CUBE_DESC* pArg)
{
	m_pTransformCom->Bind_Matrix();
	m_pTransformCom->Set_State(STATE::POSITION, pArg->vPos);
	m_pTransformCom->Set_State(STATE::SCALE, pArg->vScale);
	m_iIndex = pArg->iIndex;
	return S_OK;
}

HRESULT CQuestionBlock::Ready_Items(const CUBE_DESC* pArg)
{
	CItemObject::ITEMTYPE eItemType = static_cast<CItemObject::ITEMTYPE>(m_iIndex);
	CItemObject::ITEM_DESC eItemDesc{};

	switch (eItemType)
	{
	case CItemObject::ITEMTYPE::ITEM_COIN:
	{
		eItemDesc.iLevel = ENUM_CLASS(pArg->eLevel);
		eItemDesc.vActualPos = pArg->vPos + _float3{ 0.f, 0.5f, 0.f };
		eItemDesc.vVirtualPos = pArg->vPos + _float3{ 0.f, -1000.f, 0.f };
		eItemDesc.vScale = { 0.5f, 0.5f, 0.5f };

		CBase* pClone{ nullptr };
		pClone = m_pGameInstance
			->Clone_Prototype(PROTOTYPE::GAMEOBJECT, eItemDesc.iLevel
				, TEXT("Prototype_GameObject_Coin"), &eItemDesc);

		if (nullptr == pClone)
			return E_FAIL;

		m_pItem = static_cast<CItemObject*>(pClone);
	}
	break;
	case CItemObject::ITEMTYPE::ITEM_MUSHROOM:
	{
		eItemDesc.iLevel = ENUM_CLASS(pArg->eLevel);
		eItemDesc.vActualPos = pArg->vPos + _float3{ 0.f, 0.5f, 0.f };
		eItemDesc.vVirtualPos = pArg->vPos + _float3{ 0.f, -1000.f, 0.f };
		eItemDesc.vScale = { 0.5f, 0.5f, 0.5f };
		CBase* pClone{ nullptr };
		pClone = m_pGameInstance
			->Clone_Prototype(PROTOTYPE::GAMEOBJECT, eItemDesc.iLevel
				, TEXT("Prototype_GameObject_Mushroom"), &eItemDesc);

		if (nullptr == pClone)
			return E_FAIL;

		m_pItem = static_cast<CItemObject*>(pClone);
	}
	break;
	default:
		break;
	}


	return S_OK;
}


CQuestionBlock* CQuestionBlock::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CQuestionBlock* pInstance = new CQuestionBlock(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CQuestionBlock"));
	}
	return pInstance;
}

CGameObject* CQuestionBlock::Clone(void* pArg)
{
	CQuestionBlock* pInstance = new CQuestionBlock(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CQuestionBlock"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CQuestionBlock::Free()
{
	__super::Free();
	Safe_Release(m_pItem);
}
