#include "BrokenBlock.h"


CBrokenBlock::CBrokenBlock(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CBaseCube{ pGraphic_Device }
{
}

CBrokenBlock::CBrokenBlock(const CBrokenBlock& Prototype)
	: CBaseCube(Prototype)
{
}

HRESULT CBrokenBlock::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(nullptr)))
		return E_FAIL;

	if (nullptr == pArg)
		return E_FAIL;

	CUBE_DESC* pNormalBlockDesc = static_cast<CUBE_DESC*>(pArg);

	if (FAILED(Ready_Components(pNormalBlockDesc)))
		return E_FAIL;

	if (FAILED(Initialize_Components(pNormalBlockDesc)))
		return E_FAIL;

	m_iLevel = ENUM_CLASS(pNormalBlockDesc->eLevel);

	CBoxCollider::BOXCOLLIIDER_DESC eBoxColliderDesc;
	eBoxColliderDesc.bIsTrigger = false;
	eBoxColliderDesc.eColliderShape = CCollider::SHAPE::BOX;
	eBoxColliderDesc.pGameObject = this;
	eBoxColliderDesc.pOwnerTransform = m_pTransformCom;
	eBoxColliderDesc.vScale = pNormalBlockDesc->vScale;
	eBoxColliderDesc.iLevel = ENUM_CLASS(pNormalBlockDesc->eLevel);
	eBoxColliderDesc.collisonMask = static_cast<PxU32>(COLLISIONGROUP::PLAYER) | static_cast<PxU32>(COLLISIONGROUP::ENEMY);

	// Collider 추가.
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_BoxCollider"),
		TEXT("Com_Collider"), reinterpret_cast<CComponent**>(&m_pColliderCom), &eBoxColliderDesc)))
		return E_FAIL;

	m_pGameInstance->Add_ColliderGroup(ENUM_CLASS(pNormalBlockDesc->eLevel), m_eObjectType, { m_pColliderCom, CCollider::STATUS::NONE });

	// 2D일 때 이미 충돌되었다면 다른 충돌은 무시한다.
	/*m_pGameInstance->Subscribe(m_iLevel, TEXT("EventBlock2D_CollisionLock"), this, [this](void* pData) {
		m_IsInvincible = true;
	});*/

	return S_OK;
}

HRESULT CBrokenBlock::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;
	m_eCollisionGroup = COLLISIONGROUP::STATIC_BLOCK;
	m_eObjectType = CGameObject::OBJECTTYPE::OBJECT_EVENT_BLOCK;
	return S_OK;
}

void CBrokenBlock::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
	if (m_IsDead)
		return;

	//m_IsInvincible = false;
}

void CBrokenBlock::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CBrokenBlock::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_NONBLEND, this);
}

HRESULT CBrokenBlock::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;

	// 정점에 월드 Matrix 적용.
	m_pTransformCom->Bind_Matrix();

	if (FAILED(m_pTextureCom->Bind_Texture(0)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();
	m_pVIBufferCom->Render();


	return S_OK;
}

void CBrokenBlock::On_Collision_Enter(CGameObject* pOther)
{
	__super::On_Collision_Enter(pOther);

	COLLISIONGROUP eCollisionGroup = pOther->Get_CollisionGroup();

	CMario* pPlayer{ nullptr };
	CPhysics* pPhysics = nullptr;
	pPlayer = dynamic_cast<CMario*>(pOther);

	_float3 vPos{};
	_float fPosX{}, fPosY{}, fPosZ{};
	_float3 vEffectPos = {};
	_float3 vMarioPos{};
	_float3 vVelocity{};
	AABB playerAABB{}, blockAABB{};

	if (pPlayer != nullptr)
	{
		pPhysics = static_cast<CPhysics*>(pOther->Get_Component(L"Com_Physics"));
		vVelocity = pPhysics->Get_Velocity();
		playerAABB = { pPhysics->Get_Min(), pPhysics->Get_Max() };
		blockAABB = { Get_Min(), Get_Max() };
		vPos = m_pTransformCom->Get_State(STATE::POSITION);

		if (playerAABB.max.y <= blockAABB.min.y + 0.01f)
		{
			for (_uint i = 0; i < 6; i++)
			{
				vEffectPos = vPos; // 블록의 현재 위치로 설정.
				fPosX = m_pGameInstance->Rand(-0.2f, 0.2f); // X 범위
				fPosY = m_pGameInstance->Rand(-0.2f, 0.2f); // Y 범위
				fPosZ = m_pGameInstance->Rand(-0.2f, 0.2f); // Y 범위
				vEffectPos.x += fPosX;
				vEffectPos.y += fPosY;
				vEffectPos.z += fPosZ;
				m_pGameInstance->PlayEffects(TEXT("BrokenBlockEffect"), vEffectPos);
			}


			CMonster::EVENT_BLOCK_INFO eMonsterDesc = {};
			eMonsterDesc.pCollider = nullptr;
			eMonsterDesc.aabb = { Get_Min(), Get_Max() };
			m_pGameInstance->Publish(m_iLevel, TEXT("RaycastDown_HitEventBlock"), &eMonsterDesc);
			// m_pGameInstance->StopSound(CHANNELID::SOUND_BROKEN_BLOCK);
			m_pGameInstance->PlayEffectSound(L"Block_Break.wav", CHANNELID::SOUND_BROKEN_BLOCK, 0.5f);
			Set_Dead();
			Destroy();
		}
	}
}

void CBrokenBlock::On_Collision_Enter(CCollider* pOther)
{
	//if (m_IsInvincible) return;
	CMario* pPlayer = { nullptr };
	pPlayer = dynamic_cast<CMario*>(pOther->Get_Owner());
	if (nullptr == pPlayer) return;
	if (!m_pGameInstance->Is2D()) return;
	_float fEpsilon = 0.0001f;
	_float3 vEffectPos = {};
	_float3 vPos{};
	_float fPosX{}, fPosY{}, fPosZ{};
	_float3 vPushVector = {};


	// 본인의 pushVector
	vPushVector = CCollisionUtils::Get_PushVector2D({ m_pColliderCom->Get_Min(), m_pColliderCom->Get_Max() },
		{ pOther->Get_Min(), pOther->Get_Max() });

	if (vPushVector.y < 0.f) // 내가 아래로 미는 상황이라면?
	{
		vPos = m_pTransformCom->Get_State(STATE::POSITION);

		// 2D인 경우 이미 충돌한 다른 객체가 있다면 
		// x, y축 충돌은 복수 충돌
		// z축은 하나만 충돌
		CCollisionUtils::Check_AABB_Overlap(
			{ m_pColliderCom->Get_Min(), m_pColliderCom->Get_Max() }
			, { m_pColliderCom->Get_Min(), m_pColliderCom->Get_Max() }
		);


		for (_uint i = 0; i < 6; i++)
		{
			vEffectPos = vPos; // 블록의 현재 위치로 설정.
			fPosX = m_pGameInstance->Rand(-0.2f, 0.2f); // X 범위
			fPosY = m_pGameInstance->Rand(-0.2f, 0.2f); // Y 범위
			fPosZ = m_pGameInstance->Rand(-0.2f, 0.2f); // Y 범위
			vEffectPos.x += fPosX;
			vEffectPos.y += fPosY;
			vEffectPos.z += fPosZ;
			m_pGameInstance->PlayEffects(TEXT("BrokenBlockEffect"), vEffectPos);
		}
		//m_pGameInstance->Publish(m_iLevel, TEXT("EventBlock2D_CollisionLock"));

		CMonster::EVENT_BLOCK_INFO eMonsterDesc = {};
		eMonsterDesc.pCollider = m_pColliderCom;
		eMonsterDesc.aabb = { };
		m_pGameInstance->Publish(m_iLevel, TEXT("RaycastDown_HitEventBlock"), &eMonsterDesc);
		m_pGameInstance->PlayEffectSound(L"Block_Break.wav", CHANNELID::SOUND_BROKEN_BLOCK, 0.5f);
		Set_Dead();
		Destroy();
	}

}

void CBrokenBlock::Destroy()
{
	// 콜라이더가 제거되어야함.
	if (m_pActor)
	{
		m_pGameInstance->Remove_ActorFromScene(m_pActor);
		m_pActor->release();
		m_pActor = nullptr;
	}
}


HRESULT CBrokenBlock::Ready_Components(const CUBE_DESC* pArg)
{
	PxVec3 vPos = PxVec3(pArg->vPos.x, pArg->vPos.y, pArg->vPos.z);
	PxVec3 vScale = PxVec3(pArg->vScale.x, pArg->vScale.y, pArg->vScale.z);

	__super::Ready_VIBuffer();
	__super::Ready_Transform();
	__super::Ready_Texture(TEXT("Prototype_Component_Texture_BrokenBlock"), pArg->eLevel);
	__super::Ready_Collider(vPos, vScale, PxActorTypeFlag::eRIGID_STATIC, true);
	return S_OK;
}

HRESULT CBrokenBlock::Initialize_Components(const CUBE_DESC* pArg)
{
	m_pTransformCom->Bind_Matrix();
	m_pTransformCom->Set_State(STATE::POSITION, pArg->vPos);
	m_pTransformCom->Set_State(STATE::SCALE, pArg->vScale);
	return S_OK;
}



CBrokenBlock* CBrokenBlock::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CBrokenBlock* pInstance = new CBrokenBlock(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CBrokenBlock"));
	}
	return pInstance;
}

CGameObject* CBrokenBlock::Clone(void* pArg)
{
	CBrokenBlock* pInstance = new CBrokenBlock(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CBrokenBlock"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CBrokenBlock::Free()
{
	__super::Free();
}
