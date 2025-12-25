#include "JumpPlatform.h"


CJumpPlatform::CJumpPlatform(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CGameObject{ pGraphic_Device }
{
}

CJumpPlatform::CJumpPlatform(const CJumpPlatform& Prototype)
	: CGameObject(Prototype)
{
}

HRESULT CJumpPlatform::Initialize(void* pArg)
{
	if (nullptr == pArg)
		return E_FAIL;

	JUMPPALTFORM_DESC* pJumpPlatformDesc = static_cast<JUMPPALTFORM_DESC*>(pArg);

	if (FAILED(Ready_Static_Components()))
		return E_FAIL;

	if (FAILED(Ready_Components(pJumpPlatformDesc)))
		return E_FAIL;

	// 시작 위치 지정.
	m_pTransformCom->Bind_Matrix();
	m_pTransformCom->Set_State(STATE::POSITION, pJumpPlatformDesc->vStartPos);
	m_vVelocity = pJumpPlatformDesc->vVelocity;

	/*PxTransform transform(ToPxVec3(pJumpPlatformDesc->vStartPos));
	PxBoxGeometry geometry(ToPxVec3(m_pTransformCom->Get_State(STATE::SCALE)));
	m_pActor = m_pGameInstance->Create_RigidActor(&transform,
		&geometry,
		PxActorTypeFlag::eRIGID_DYNAMIC,
		nullptr,
		this);
	m_pActor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true);
	m_pGameInstance->Add_ActorToScene(m_pActor);*/

	m_pTransformCom->Set_State(STATE::SCALE, { 0.7f, 0.7f, 0.7f }); // 크기 0.35, 0.35

	CBoxCollider::BOXCOLLIIDER_DESC eBoxColliderDesc;
	eBoxColliderDesc.bIsTrigger = false;
	eBoxColliderDesc.eColliderShape = CCollider::SHAPE::BOX;
	eBoxColliderDesc.pGameObject = this;
	eBoxColliderDesc.pOwnerTransform = m_pTransformCom;
	eBoxColliderDesc.vScale = m_pTransformCom->Get_State(STATE::SCALE);
	eBoxColliderDesc.iLevel = ENUM_CLASS(pJumpPlatformDesc->eLevel);
	eBoxColliderDesc.collisonMask = static_cast<PxU32>(COLLISIONGROUP::PLAYER) | 
									static_cast<PxU32>(COLLISIONGROUP::ENEMY);

	// Collider 추가.
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_BoxCollider"),
		TEXT("Com_Collider"), reinterpret_cast<CComponent**>(&m_pColliderCom), &eBoxColliderDesc)))
		return E_FAIL;

	m_pGameInstance->Add_ColliderGroup(ENUM_CLASS(pJumpPlatformDesc->eLevel), m_eObjectType, { m_pColliderCom, CCollider::STATUS::NONE });

	return S_OK;
}

HRESULT CJumpPlatform::Initialize_Prototype()
{
	m_eCollisionGroup = COLLISIONGROUP::EVENT_BLOCK;
	m_eObjectType = OBJECTTYPE::OBJECT_EVENT_BLOCK;

	return S_OK;
}

void CJumpPlatform::Priority_Update(_float fTimeDelta)
{
}

void CJumpPlatform::Update(_float fTimeDelta)
{
}

void CJumpPlatform::Late_Update(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_NONBLEND, this);
}

HRESULT CJumpPlatform::Render()
{
	if(!m_pGameInstance->Is2D()) 
		return S_OK;

	SetOn_RenderState();
	// 정점에 월드 Matrix 적용.
	m_pTransformCom->Bind_Matrix();

	if (FAILED(m_pTextureCom->Bind_Texture(0)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();
	m_pVIBufferCom->Render();
	Reset_RenderState();

	return S_OK;
}


void CJumpPlatform::SetOn_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
}

void CJumpPlatform::Reset_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
}

const _float3 CJumpPlatform::Get_Min()
{
	PxShape* shape = nullptr;
	m_pActor->getShapes(&shape, 1);
	PxGeometryHolder geom = shape->getGeometry();
	PxBoxGeometry box = geom.box();
	PxVec3 half = box.halfExtents;

	_float3 vCenter = ToFloat3(m_pActor->getGlobalPose().p);
	_float3 vScale = ToFloat3(half);

	return CCollisionUtils::Get_Min(vScale, vCenter);
}

const _float3 CJumpPlatform::Get_Max()
{
	PxShape* shape = nullptr;
	m_pActor->getShapes(&shape, 1);
	PxGeometryHolder geom = shape->getGeometry();
	PxBoxGeometry box = geom.box();
	PxVec3 half = box.halfExtents;

	_float3 vCenter = ToFloat3(m_pActor->getGlobalPose().p);
	_float3 vScale = ToFloat3(half);

	return CCollisionUtils::Get_Max(vScale, vCenter);
}

const _float3 CJumpPlatform::Get_Velocity() const
{
	return m_vVelocity;
}

HRESULT CJumpPlatform::Ready_Static_Components()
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

HRESULT CJumpPlatform::Ready_Components(JUMPPALTFORM_DESC* eJumpPlatformDesc)
{
	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(ENUM_CLASS(eJumpPlatformDesc->eLevel)
		, TEXT("Prototype_Component_Texture_JumpPlatform")
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;
	return S_OK;
}

CJumpPlatform* CJumpPlatform::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CJumpPlatform* pInstance = new CJumpPlatform(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CJumpPlatform"));
	}
	return pInstance;
}

CGameObject* CJumpPlatform::Clone(void* pArg)
{
	CJumpPlatform* pInstance = new CJumpPlatform(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CJumpPlatform"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CJumpPlatform::Free()
{
	__super::Free();
	if (m_pActor)
	{
		m_pGameInstance->Remove_ActorFromScene(m_pActor);
		m_pActor->release();
	}

	Safe_Release(m_pColliderCom);
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTextureCom);
	
}
