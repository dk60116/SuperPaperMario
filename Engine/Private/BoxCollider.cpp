#include "BoxCollider.h"
#include "Transform.h"
#include "VIBuffer_Cube.h"
#include "GameInstance.h"

CBoxCollider::CBoxCollider(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CCollider { pGraphic_Device }
{
}

CBoxCollider::CBoxCollider(const CBoxCollider& Prototype)
	: CCollider (Prototype)
{
}

HRESULT CBoxCollider::Initialize_Prototype()
{
	m_eColliderShape = SHAPE::BOX;
	return S_OK;
}

HRESULT CBoxCollider::Initialize(void* pArg)
{
	BOXCOLLIIDER_DESC* pColliderDesc = static_cast<BOXCOLLIIDER_DESC*>(pArg);

 	if (FAILED(__super::Initialize(pColliderDesc)))
		return E_FAIL;

	// 새로운 객체 생성. => 문제는 해당 레벨에 생성된다.?
	CBase* pClone = m_pGameInstance
		->Clone_Prototype(PROTOTYPE::COMPONENT, 0
			, TEXT("Prototype_Component_VIBuffer_Cube"));

	if (nullptr == pClone)
		return E_FAIL;

	m_pVIBufferCom = dynamic_cast<CVIBuffer*>(pClone);
	if (nullptr == m_pVIBufferCom)
		return E_FAIL;

	return S_OK;
}

HRESULT CBoxCollider::Render()
{
	if(FAILED(__super::Render()))
		return E_FAIL;

	return S_OK;
}

// 현재는 BOX - BOX (AABB) 충돌만 가능.
_bool CBoxCollider::Check_Collision(CCollider* pCollider)
{
	switch (m_eColliderShape)
	{
	case CCollider::SHAPE::BOX:
		return pCollider->Check_Collision_Box(this);
		break;
	case CCollider::SHAPE::SPHERE:
		return pCollider->Check_Collision_Sphere();
		break;

	default:
		break;
	}
	
	return false;
}

_bool CBoxCollider::Check_Collision_Box(CBoxCollider* pBoxCollider)
{
	return CCollisionUtils::Check_AABB_Overlap2D({ Get_Min(), Get_Max() }, { pBoxCollider->Get_Min(), pBoxCollider->Get_Max() });
}

void CBoxCollider::Free()
{
	__super::Free();
}


CBoxCollider* CBoxCollider::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CBoxCollider* pInstance = new CBoxCollider(pGraphic_Device);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Created : CBoxCollider"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

CComponent* CBoxCollider::Clone(void* pArg)
{
	CBoxCollider* pInstance = new CBoxCollider(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CBoxCollider"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

_bool CBoxCollider::Check_Collision_Sphere()
{
	return false;
}

// Ray가 내 Box에 닿았는지 확인.
_bool CBoxCollider::Check_Collision_Ray(const Ray& ray, _float fMaxDistance)
{
	if (!m_pGameInstance->Is2D())
		return CCollisionUtils::Check_RayIntersectBox(ray, { Get_Min(), Get_Max()}, fMaxDistance);
	else 
		return CCollisionUtils::Check_RayIntersectBox2D(ray, { Get_Min(), Get_Max() }, fMaxDistance);
}
