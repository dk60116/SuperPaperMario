#include "BaseCube.h"

CBaseCube::CBaseCube(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CGameObject(pGraphic_Device)
{
}

CBaseCube::CBaseCube(const CBaseCube& Prototype)
	: CGameObject(Prototype)
{
}

HRESULT CBaseCube::Initialize(void* pArg)
{
	m_eObjectType = OBJECTTYPE::OBJECT_MAP;
	return S_OK;
}

HRESULT CBaseCube::Initialize_Prototype()
{
	return S_OK;
}

void CBaseCube::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CBaseCube::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CBaseCube::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CBaseCube::Render()
{
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);

	return S_OK;
}

const CTransform* CBaseCube::Get_Transform() const
{
	return m_pTransformCom;
}

const _float3 CBaseCube::Get_Min()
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

const _float3 CBaseCube::Get_Center()
{
	return (Get_Min() + Get_Max()) * 0.5f;
}

const _float3 CBaseCube::Get_Max()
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

HRESULT CBaseCube::Ready_VIBuffer()
{
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_VIBuffer_Cube")
		, TEXT("Com_VIBuffer")
		, reinterpret_cast<CComponent**>(&m_pVIBufferCom)
	)))
		return E_FAIL;
	return S_OK;
}

HRESULT CBaseCube::Ready_Transform()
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

HRESULT CBaseCube::Ready_Texture(const _wstring& _prototype_tag, const LEVEL& _cur_level)
{
	if (FAILED(__super::Add_Component(ENUM_CLASS(_cur_level)
		, _prototype_tag
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;
	return S_OK;
}
HRESULT CBaseCube::Ready_Collider(const PxVec3& _pos, const PxVec3& _scale, const PxActorTypeFlags& _type_flag, const bool& _actor_flag)
{
	PxTransform transform(_pos);
	PxBoxGeometry geometry(_scale * 0.5f);
	m_pActor = m_pGameInstance->Create_RigidActor(&transform,
		&geometry,
		_type_flag,
		nullptr,
		this);
	m_pActor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, _actor_flag);
	m_pGameInstance->Add_ActorToScene(m_pActor);


	return S_OK;
}
void CBaseCube::Free()
{
	__super::Free();
	Safe_Release(m_pColliderCom);
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTextureCom);
	
	if (m_pActor)
	{
		m_pGameInstance->Remove_ActorFromScene(m_pActor);
		m_pActor->release();
	}
}
