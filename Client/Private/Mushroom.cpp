#include "Mushroom.h"

CMushroom::CMushroom(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CItemObject{ pGraphic_Device }
{
}

CMushroom::CMushroom(const CMushroom& Prototype)
	: CItemObject(Prototype)
{
}

HRESULT CMushroom::Initialize(void* pArg)
{
	if (nullptr == pArg)
		return E_FAIL;

	ITEM_DESC* pMushRoomDesc = static_cast<ITEM_DESC*>(pArg);

	if (FAILED(Ready_Static_Components()))
		return E_FAIL;

	if (FAILED(Ready_Components(pMushRoomDesc)))
		return E_FAIL;

	// 시작 위치 지정.
	if (FAILED(__super::Initialize(pMushRoomDesc)))
		return E_FAIL;


	m_pGameInstance->Subscribe(ENUM_CLASS(pMushRoomDesc->iLevel), TEXT("ViewChange"), this, [this](void*) {
		this->Rotate();
		});

	m_pTransformCom->Set_State(STATE::SCALE
		, m_pTransformCom->Get_Scaled() * 0.5f);

	_float3 vPos = m_pTransformCom->Get_State(STATE::POSITION);
	_float3 vScale = m_pTransformCom->Get_State(STATE::SCALE);
	PxTransform transform(PxVec3(vPos.x, vPos.y, vPos.z));
	PxBoxGeometry geometry(static_cast<PxReal>(vScale.x * 0.5f), static_cast<PxReal>(vScale.y * 0.5f), static_cast<PxReal>(vScale.z * 0.5));
	m_pActor = m_pGameInstance->Create_RigidActor(&transform,
		&geometry,
		PxActorTypeFlag::eRIGID_STATIC,
		nullptr,
		this);

	m_iLevel = pMushRoomDesc->iLevel;

	m_pGameInstance->Add_ActorToScene(m_pActor);

	m_iLevel = pMushRoomDesc->iLevel;


	return S_OK;
}

HRESULT CMushroom::Initialize_Prototype()
{
	m_eCollisionGroup = COLLISIONGROUP::ITEM;
	m_eItemType = CItemObject::ITEMTYPE::ITEM_MUSHROOM;
	return S_OK;
}

void CMushroom::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CMushroom::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);

	if (m_IsEvent)
	{
		m_fMoveElapsed += fTimeDelta;
		float t = m_fMoveElapsed / m_fMoveDuration;
		_float3 vPos = m_pTransformCom->Get_State(STATE::POSITION);
		if (t >= 1.f)
		{
			t = 1.f;
			m_IsEvent = false;
		}

		// 선형 보간
		_float3 vNewPos = Engine::Lerp(vPos, m_vActualPos, t);

		// Transform에 적용
		m_pTransformCom->Set_State(STATE::POSITION, vNewPos);

		// 물리 Actor 위치도 동기화 (필요하면)
		if (m_pActor)
			m_pActor->setGlobalPose(PxTransform(ToPxVec3(vNewPos)), true);
	}

}

void CMushroom::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);

	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_BLEND, this);
	__super::Compute_CamDistance(m_pTransformCom);

}

HRESULT CMushroom::Render()
{
	SetOn_RenderState();
	// 정점에 월드 Matrix 적용.
	m_pTransformCom->Bind_Matrix();

	// 2D View, 3D View 때 회전해서 보여지게 설정.

	if (FAILED(m_pTextureCom->Bind_Texture(0)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();
	m_pVIBufferCom->Render();
	Reset_RenderState();

	return S_OK;
}

void CMushroom::Enable_Item()
{
	// 위치를 옮기고 중력 적용.
	__super::Enable_Item();
	PxTransform newPose(ToPxVec3(m_vActualPos));
	// Collider는 위에 적용.
	m_pActor->setGlobalPose(newPose, true);

	// Animation bool 값 On.
	m_IsEvent = true;
	m_IsMove = true;
	m_pTransformCom->Set_State(STATE::POSITION, m_vActualPos - _float3{ 0.f, 0.1f, 0.f });

}



void CMushroom::On_Collision_Enter(CGameObject* pOther)
{
	COLLISIONGROUP eCollisionGroup = pOther->Get_CollisionGroup();

	switch (eCollisionGroup)
	{
	case COLLISIONGROUP::PLAYER:
		m_pGameInstance->Publish(m_iLevel, TEXT("AddHp"));
		Set_Dead(); // 호출과 동시에 파괴 작업 실행.

		break;
	default:
		break;
	}
}

void CMushroom::On_Collision_Stay(CGameObject* pOther)
{

}

void CMushroom::On_Collision_Exit(CGameObject* pOther)
{
}

void CMushroom::Destroy()
{
	__super::Destroy();
	m_pGameInstance->UnSubscribe(m_iLevel, TEXT("ViewChange"), this);
}

void CMushroom::Rotate()
{
	if (!m_bRotated)
	{
		m_pTransformCom->Set_Rotation(_float3(0.f, 90.f, 0.f));
	}
	else
	{
		m_pTransformCom->Set_Rotation(_float3(0.f, 0.f, 0.f));
	}


	m_bRotated = !m_bRotated;
}



void CMushroom::SetOn_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
}

void CMushroom::Reset_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
}

HRESULT CMushroom::Ready_Static_Components()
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

HRESULT CMushroom::Ready_Components(ITEM_DESC* eMushRoomDesc)
{
	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(eMushRoomDesc->iLevel
		, TEXT("Prototype_Component_Texture_Mushroom")
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;
	return S_OK;
}

CMushroom* CMushroom::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CMushroom* pInstance = new CMushroom(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CMushroom"));
	}
	return pInstance;
}

CGameObject* CMushroom::Clone(void* pArg)
{
	CMushroom* pInstance = new CMushroom(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CMushroom"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CMushroom::Free()
{
	__super::Free();
	Safe_Release(m_pVIBufferCom);
}
