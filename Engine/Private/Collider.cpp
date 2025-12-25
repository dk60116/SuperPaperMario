#include "Collider.h"
#include "Transform.h"
#include "GameInstance.h"
#include "GameObject.h"

CCollider::CCollider(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CComponent{ pGraphic_Device }
{
}

CCollider::CCollider(const CCollider& Prototype)
	: CComponent(Prototype)
	, m_eColliderShape{ Prototype.m_eColliderShape }
	, m_IsTrigger{ Prototype.m_IsTrigger }
{
}

CCollider::SHAPE CCollider::Get_ColliderShape()
{
	return m_eColliderShape;
}

_bool CCollider::IsTrigger()
{
	return m_IsTrigger;
}
_float3 CCollider::Get_Min() const
{
	return (m_pTransformCom->Get_State(STATE::POSITION) - m_pTransformCom->Get_State(STATE::SCALE) * 0.5f);
}

_float3 CCollider::Get_Max() const
{
	return (m_pTransformCom->Get_State(STATE::POSITION) + m_pTransformCom->Get_State(STATE::SCALE) * 0.5f);
}

_float3 CCollider::Get_Center() const
{
	return m_pTransformCom->Get_State(STATE::POSITION);
}


CGameObject* CCollider::Get_Owner() const
{
	return m_pOwner;
}

void CCollider::Set_Position(const _float3 vPos)
{
	m_pTransformCom->Set_State(STATE::POSITION, vPos);
}

const _float3 CCollider::Get_Position() const
{
	return m_pTransformCom->Get_State(STATE::POSITION);
}

const _float3 CCollider::Get_Scale() const
{
	return m_pTransformCom->Get_State(STATE::SCALE);
}

PxU32 CCollider::Get_CollisionMask() const
{
	return m_CollisionMask;
}

void CCollider::Release_CollisionMask(PxU32 eCollisionMask)
{
	m_CollisionMask &= ~eCollisionMask;
}

void CCollider::Add_CollisionMask(PxU32 eCollisionMask)
{
	m_CollisionMask |= eCollisionMask;
}

const _bool CCollider::Is_Enable() const
{
	return m_IsEnable;
}

void CCollider::Set_Enable(_bool bEnable)
{
	m_IsEnable = bEnable;
}


HRESULT CCollider::Initialize_Prototype()
{
	return S_OK;
}

// Clone시 넣어주는 것들.
HRESULT CCollider::Initialize(void* pArg)
{
	if (nullptr == pArg)
		return E_FAIL;

	// 없으면.
	if (FAILED(Ready_Static_Components(pArg)))
		return E_FAIL;

	m_pTransformCom->Bind_Matrix();

	COLLIIDER_DESC* pColliderDesc = static_cast<COLLIIDER_DESC*>(pArg);
	m_strName = pColliderDesc->name;
	m_eColliderShape = pColliderDesc->eColliderShape;
	m_IsTrigger = pColliderDesc->bIsTrigger;
	m_pOwner = pColliderDesc->pGameObject;
	m_CollisionMask = pColliderDesc->collisonMask;
	m_pTransformCom->Set_State(STATE::SCALE, pColliderDesc->vScale);

	// Owner Transform 받아오기
	m_pOwnerTransformCom = dynamic_cast<CTransform*>(m_pOwner->Get_Component(L"Com_Transform"));
	Safe_AddRef(m_pOwnerTransformCom);


	if (nullptr == m_pOwner)
	{
		MSG_BOX(TEXT("Owner 설정이 되어있지 않습니다."));
		return E_FAIL;
	}

	if (m_pOwnerTransformCom == nullptr)
	{
		MSG_BOX(TEXT("Owner Transform 미설정"));
		return E_FAIL;
	}

	m_pTransformCom->Set_State(STATE::POSITION, m_pOwnerTransformCom->Get_State(STATE::POSITION));
	return S_OK;
}

HRESULT CCollider::Render()
{
#ifndef _DEBUG
	return S_OK;
#endif

	DWORD prevFillMode;
	m_pGraphic_Device->GetRenderState(D3DRS_FILLMODE, &prevFillMode);

	// 2. 와이어프레임으로 설정
	m_pGraphic_Device->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);

	m_pGraphic_Device->SetRenderState(D3DRS_LIGHTING, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_MATERIAL);
	m_pGraphic_Device->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);

	m_pGraphic_Device->SetTexture(0, nullptr);

	// 초록색으로 설정
	D3DMATERIAL9 mtrl = {};
	mtrl.Diffuse = D3DXCOLOR(0.f, 1.f, 0.f, 1.f); // Green
	mtrl.Ambient = D3DXCOLOR(0.f, 1.f, 0.f, 1.f);
	m_pGraphic_Device->SetMaterial(&mtrl);

	m_pTransformCom->Bind_Matrix();
	m_pVIBufferCom->Bind_Buffers();
	m_pVIBufferCom->Render();

	m_pGraphic_Device->SetRenderState(D3DRS_FILLMODE, prevFillMode);
	return S_OK;
}

HRESULT CCollider::Update()
{	
	// 위치 동기화.
	//m_pOwnerTransformCom->Set_State(STATE::POSITION, m_pOwnerTransformCom->Get_State(STATE::POSITION));
	//m_pTransformCom->Set_State(STATE::POSITION, m_pOwnerTransformCom->Get_State(STATE::POSITION));

	return S_OK;
}

// 이벤트 처리.
HRESULT CCollider::Late_Update()
{
	// 체크 해서 충돌하지 않을 경우 Exit 처리 후 제거.
	for (auto iter = m_ColliderInfos.begin(); iter != m_ColliderInfos.end();)
	{
		if (!Check_Collision(iter->pCollider))
		{
			if (m_IsTrigger)
				m_pOwner->On_Overlap_Exit(iter->pCollider);
			else
				m_pOwner->On_Collision_Exit(iter->pCollider);
			iter = m_ColliderInfos.erase(iter);
		}
		else
			iter++;
	}


	// Stay, Enter
	for (auto iter = m_ColliderInfos.begin(); iter != m_ColliderInfos.end(); ++iter)
	{
		// 트리거가 활성화 되었다면?
		if (m_IsTrigger)
		{
			if (iter->eStatus == STATUS::STAY)
				m_pOwner->On_Overlap_Stay(iter->pCollider);
			else if (iter->eStatus == STATUS::ENTER)
				m_pOwner->On_Overlap_Enter(iter->pCollider);
		}
		else
		{
			if (iter->eStatus == STATUS::STAY)
				m_pOwner->On_Collision_Stay(iter->pCollider);
			else if(iter->eStatus == STATUS::ENTER)
				m_pOwner->On_Collision_Enter(iter->pCollider);
		}
	}

	

	return S_OK;
}

HRESULT CCollider::Priority_Update()
{
	// 지워야될 객체들 삭제
	for (auto iter = m_ColliderInfos.begin(); iter != m_ColliderInfos.end();)
	{
		// Owner가 Get_Dead()인 경우 삭제.
		if (iter->pCollider->Get_Owner()->Get_Dead())
			iter = m_ColliderInfos.erase(iter);
		else
			iter++;
	}

	return S_OK;
}

HRESULT CCollider::Erase_Collider(CCollider* pOtherCollider)
{
	auto iter = std::find_if(
		m_ColliderInfos.begin(), m_ColliderInfos.end(),
		[pOtherCollider](const COLLIDER_INFO& info) {
			return info.pCollider == pOtherCollider;
		}
	);


	if (iter != m_ColliderInfos.end())
	{
		Safe_Release(iter->pCollider);
		m_ColliderInfos.erase(iter);
		return S_OK;
	}
		
	MSG_BOX(TEXT("Collider가 정상 삭제 되지 않았습니다."));
	return E_FAIL;
}

HRESULT CCollider::Find_Collider(CCollider* pOther)
{
	auto iter = find_if(m_ColliderInfos.begin(), m_ColliderInfos.end(), [pOther](const COLLIDER_INFO& info)->_bool{
			return info.pCollider == pOther;
		});

	if (iter != m_ColliderInfos.end())
		return S_OK;

	return E_FAIL;
}

void CCollider::Add_Collider(CCollider* pOther)
{
	// 있다면?
	auto iter = find_if(m_ColliderInfos.begin(), m_ColliderInfos.end(), [pOther](const COLLIDER_INFO& info)->_bool{
		return info.pCollider == pOther;
		});


	if (iter != m_ColliderInfos.end()) {
		(*iter).eStatus = STATUS::STAY;
		return;
	}
	
	// 없다면?
	m_ColliderInfos.push_back({ pOther, STATUS::ENTER });
}

const _wstring CCollider::Get_Name() const
{
	return m_strName;
}

void CCollider::move(_float3 vDist)
{
	_float3 vPos = m_pTransformCom->Get_State(STATE::POSITION);
	vPos += vDist;
	m_pTransformCom->Set_State(STATE::POSITION, vPos);
}




HRESULT CCollider::Ready_Static_Components(void* pArg)
{

	CTransform::TRANSFORM_DESC transformDesc{};
	transformDesc.fSpeedPerSec = 5.f;
	transformDesc.fRotationPerSec = D3DXToRadian(90.0f);


	// 1. 새로운 트랜스폼 정의
	CBase* pClone{ nullptr };
	pClone = m_pGameInstance
		->Clone_Prototype(PROTOTYPE::COMPONENT, 0
			, TEXT("Prototype_Component_Transform"), &transformDesc);

	if (nullptr == pClone)
		return E_FAIL;

	m_pTransformCom = static_cast<CTransform*>(pClone);


	return S_OK;
}

// Collider를 Owner의 Transform 보다 먼저 지워줘야 합니다.
void CCollider::Free()
{
	__super::Free();
	Safe_Release(m_pOwnerTransformCom);
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pVIBufferCom);
	
	for (auto iter = m_ColliderInfos.begin(); iter != m_ColliderInfos.end();)
	{
		iter = m_ColliderInfos.erase(iter);
	}
	m_ColliderInfos.clear();

	m_pOwner = nullptr;

}
