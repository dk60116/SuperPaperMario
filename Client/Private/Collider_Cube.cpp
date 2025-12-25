#include "Collider_Cube.h"

CCollider_Cube::CCollider_Cube(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CBaseCube(pGraphic_Device)
{
}

CCollider_Cube::CCollider_Cube(const CCollider_Cube& Prototype)
	: CBaseCube(Prototype)
{
}

HRESULT CCollider_Cube::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(nullptr)))
		return E_FAIL;

	CUBE_DESC* pCubeDesc = static_cast<CUBE_DESC*>(pArg);

	if (FAILED(Ready_Components(pCubeDesc)))
		return E_FAIL;
	if (FAILED(Initialize_Components(pCubeDesc)))
		return E_FAIL;


	/*CUBE_DESC* pNormalBlockDesc = static_cast<CUBE_DESC*>(pArg);

	if (FAILED(Ready_Components(pNormalBlockDesc)))
		return E_FAIL;

	if (FAILED(Initialize_Components(pNormalBlockDesc)))
		return E_FAIL;*/

	return S_OK;
}

HRESULT CCollider_Cube::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	m_eCollisionGroup = COLLISIONGROUP::COLLIDER_BLOCK;
	m_eObjectType = CGameObject::OBJECTTYPE::OBJECT_MAP;

	return S_OK;
}

void CCollider_Cube::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CCollider_Cube::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CCollider_Cube::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	//m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_NONBLEND, this);
}

HRESULT CCollider_Cube::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;

	// 정점에 월드 Matrix 적용.
	m_pTransformCom->Bind_Matrix();

	if (FAILED(m_pTextureCom->Bind_Texture(m_iIndex)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();
	m_pVIBufferCom->Render();
	return S_OK;
}


HRESULT CCollider_Cube::Ready_Components(const CUBE_DESC* pArg)
{
	PxVec3 vPos = PxVec3(pArg->vPos.x, pArg->vPos.y, pArg->vPos.z);
	PxVec3 vScale = PxVec3(pArg->vScale.x, pArg->vScale.y, pArg->vScale.z);

	__super::Ready_VIBuffer();
	__super::Ready_Transform();
	__super::Ready_Texture(TEXT("Prototype_Component_Texture_QuestionBlockBase"));
	
	//__super::Ready_Collider(vPos, vScale, PxActorTypeFlag::eRIGID_STATIC, true);

	return S_OK;
}

HRESULT CCollider_Cube::Initialize_Components(const CUBE_DESC* pArg)
{
	m_pTransformCom->Set_State(STATE::POSITION, pArg->vPos);
	m_pTransformCom->Set_State(STATE::ANGLE, pArg->vRotate);
	m_pTransformCom->Scaling(pArg->vScale.x, pArg->vScale.y, pArg->vScale.z);

	m_iIndex = pArg->iIndex;

	CBoxCollider::BOXCOLLIIDER_DESC eBoxColliderDesc;
	eBoxColliderDesc.bIsTrigger = false;
	eBoxColliderDesc.eColliderShape = CCollider::SHAPE::BOX;
	eBoxColliderDesc.pGameObject = this;
	eBoxColliderDesc.pOwnerTransform = m_pTransformCom;
	eBoxColliderDesc.vScale = pArg->vScale;
	eBoxColliderDesc.iLevel = ENUM_CLASS(pArg->eLevel);
	eBoxColliderDesc.collisonMask = static_cast<PxU32>(COLLISIONGROUP::PLAYER) |
									static_cast<PxU32>(COLLISIONGROUP::ENEMY);

	// Collider 추가.
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_BoxCollider"),
		TEXT("Com_Collider"), reinterpret_cast<CComponent**>(&m_pColliderCom), &eBoxColliderDesc)))
		return E_FAIL;

	m_pGameInstance->Add_ColliderGroup(ENUM_CLASS(pArg->eLevel), m_eObjectType, 
		{ m_pColliderCom, CCollider::STATUS::NONE });
	return S_OK;
}

CCollider_Cube* CCollider_Cube::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CCollider_Cube* pInstance = new CCollider_Cube(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CCollider_Cube"));
	}
	return pInstance;
}

CGameObject* CCollider_Cube::Clone(void* pArg)
{
	CCollider_Cube* pInstance = new CCollider_Cube(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CCollider_Cube"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CCollider_Cube::Free()
{
	__super::Free();
}
