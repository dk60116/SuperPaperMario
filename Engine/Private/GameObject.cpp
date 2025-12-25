#include "GameObject.h"
#include "GameInstance.h"

CGameObject::CGameObject(LPDIRECT3DDEVICE9 pGraphic_Device)
	: m_pGraphic_Device{ pGraphic_Device }
	, m_pGameInstance{ CGameInstance::GetInstance() }
	, m_IsCloned{ false }
{
	Safe_AddRef(m_pGraphic_Device);
	Safe_AddRef(m_pGameInstance);
}

CGameObject::CGameObject(const CGameObject& Prototype)
	: m_pGraphic_Device{ Prototype.m_pGraphic_Device }
	, m_pGameInstance{ CGameInstance::GetInstance() }
	, m_eCollisionGroup{ Prototype.m_eCollisionGroup }
	, m_eObjectType{Prototype.m_eObjectType }
	, m_IsCloned{ true }
{
	Safe_AddRef(m_pGraphic_Device);
	Safe_AddRef(m_pGameInstance);
}

CComponent* CGameObject::Get_Component(const _wstring& strComponentTag)
{
	auto iter = m_Components.find(strComponentTag);
	if (iter == m_Components.end())
		return nullptr;

	return iter->second;
}

const COLLISIONGROUP CGameObject::Get_CollisionGroup() const
{
	return m_eCollisionGroup;
}

const _bool CGameObject::Get_Dead() const
{
	return m_IsDead;
}

void CGameObject::Set_Dead(bool bDead)
{
	m_IsDead = bDead;
}


HRESULT CGameObject::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CGameObject::Initialize(void* pArg)
{
	return S_OK;
}

void CGameObject::Priority_Update(_float fTimeDelta)
{
	if (m_IsDead)
		return;

}

void CGameObject::Update(_float fTimeDelta)
{
	if (m_IsDead)
		return;
}

void CGameObject::Late_Update(_float fTimeDelta)
{

	if (m_IsDead)
		return;

}

HRESULT CGameObject::Render()
{
	return S_OK;
}

void CGameObject::On_Collision_Enter(CCollider* pOther)
{

}

void CGameObject::On_Collision_Stay(CCollider* pOther)
{
}

void CGameObject::On_Collision_Exit(CCollider* pOther)
{
}


void CGameObject::On_Collision_Enter(CGameObject* pOther, const _float3& vPush)
{

}

void CGameObject::On_Collision_Stay(CGameObject* pOther, const _float3& vPush)
{
}

void CGameObject::On_Collision_Exit(CGameObject* pOther, const _float3& vPush)
{
}

void CGameObject::On_Collision_Enter(CGameObject* pOther)
{
}

void CGameObject::On_Collision_Stay(CGameObject* pOther)
{
}

void CGameObject::On_Collision_Exit(CGameObject* pOther)
{
}

void CGameObject::On_Overlap_Enter(CCollider* pOther)
{
}

void CGameObject::On_Overlap_Stay(CCollider* pOther)
{
}

void CGameObject::On_Overlap_Exit(CCollider* pOther)
{
}

void CGameObject::On_Overlap_Enter(CGameObject* pOther)
{
}

void CGameObject::On_Overlap_Stay(CGameObject* pOther)
{
}

void CGameObject::On_Overlap_Exit(CGameObject* pOther)
{
}

void CGameObject::Destroy()
{

}

const _wstring CGameObject::Get_Name() const
{
	return m_strName;
}

HRESULT CGameObject::Add_Component(_uint iPrototypeLevelIndex, const _wstring& strPrototypeTag, const _wstring& strComponentTag, CComponent** ppOut, void* pArg)
{
	// 이미 있다면?
	if (nullptr != Get_Component(strComponentTag))
		return E_FAIL;

	// 없으면.
	CBase* pClone = m_pGameInstance->Clone_Prototype(PROTOTYPE::COMPONENT, iPrototypeLevelIndex, strPrototypeTag, pArg);

	if (nullptr == pClone)
		return E_FAIL;

	CComponent* pComponent = dynamic_cast<CComponent*>(pClone);
	if (nullptr == pComponent)
		return E_FAIL;

	m_Components.emplace(strComponentTag, pComponent);

	// 멤버 변수에 값 할당.
	*ppOut = pComponent;
	Safe_AddRef(pComponent);

	return S_OK;
}

void CGameObject::Compute_CamDistance(CTransform* pTransformCom)
{
	_float4x4		ViewMatrix{};

	m_pGraphic_Device->GetTransform(D3DTS_VIEW, &ViewMatrix);
	D3DXMatrixInverse(&ViewMatrix, nullptr, &ViewMatrix);

	_float3		vDir = pTransformCom->Get_State(STATE::POSITION) - *reinterpret_cast<_float3*>(&ViewMatrix.m[3]);

	m_fCamDistance = D3DXVec3Length(&vDir);
}

_float CGameObject::Get_CamDistance()
{
	return m_fCamDistance;
}

void CGameObject::Free()
{
	__super::Free();

	for (auto& Pair : m_Components)
		Safe_Release(Pair.second);

	m_Components.clear();

	Safe_Release(m_pGameInstance);
	Safe_Release(m_pGraphic_Device);
}
