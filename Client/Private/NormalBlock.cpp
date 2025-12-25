#include "NormalBlock.h"


CNormalBlock::CNormalBlock(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CBaseCube{ pGraphic_Device }
{
}

CNormalBlock::CNormalBlock(const CNormalBlock& Prototype)
	: CBaseCube(Prototype)
{
}

HRESULT CNormalBlock::Initialize(void* pArg)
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


	return S_OK;
}

HRESULT CNormalBlock::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;
	m_eCollisionGroup = COLLISIONGROUP::STATIC_BLOCK;
	m_eObjectType = CGameObject::OBJECTTYPE::OBJECT_MAP;

	return S_OK;
}

void CNormalBlock::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CNormalBlock::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CNormalBlock::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_NONBLEND, this);

}

HRESULT CNormalBlock::Render()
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


	if (FAILED(m_pColliderCom->Render()))
		return E_FAIL;


	return S_OK;
}

void CNormalBlock::On_Collision_Enter(CCollider* pOther)
{
	__super::On_Collision_Enter(pOther);
}

void CNormalBlock::On_Collision_Stay(CCollider* pOther)
{
	__super::On_Collision_Stay(pOther);
}

HRESULT CNormalBlock::Ready_Components(const CUBE_DESC* pArg)
{
	PxVec3 vPos = PxVec3(pArg->vPos.x, pArg->vPos.y, pArg->vPos.z);
	PxVec3 vScale = PxVec3(pArg->vScale.x, pArg->vScale.y, pArg->vScale.z);

	__super::Ready_VIBuffer();
	__super::Ready_Transform();
	__super::Ready_Texture(TEXT("Prototype_Component_Texture_NormalBlock"), pArg->eLevel);
	__super::Ready_Collider(vPos, vScale, PxActorTypeFlag::eRIGID_STATIC, true);
	return S_OK;
}

HRESULT CNormalBlock::Initialize_Components(const CUBE_DESC* pArg)
{
	m_pTransformCom->Bind_Matrix();
	m_pTransformCom->Set_State(STATE::POSITION, pArg->vPos);
	m_pTransformCom->Set_State(STATE::SCALE, pArg->vScale);
	return S_OK;
}



CNormalBlock* CNormalBlock::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CNormalBlock* pInstance = new CNormalBlock(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CNormalBlock"));
	}
	return pInstance;
}

CGameObject* CNormalBlock::Clone(void* pArg)
{
	CNormalBlock* pInstance = new CNormalBlock(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CNormalBlock"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CNormalBlock::Free()
{
	__super::Free();

}
