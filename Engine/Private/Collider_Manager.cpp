#include "Collider_Manager.h"
#include "BoxCollider.h"
#include "GameInstance.h"
#include "GameObject.h"
#include "Transform.h"

CCollider_Manager::CCollider_Manager()
	: m_pGameInstance { CGameInstance::GetInstance() }
{
	Safe_AddRef(m_pGameInstance);
}

HRESULT CCollider_Manager::Initialize(_uint iNumLevels)
{
	m_iNumLevels = iNumLevels;
	m_eColliderSpace = COLLIDERSPACE::SPACE_2D;

	_uint rows = iNumLevels;

	m_ColliderObjects = new COLLIDERTYPES*[rows];
	for (size_t i = 0; i < rows; i++)
	{
		m_ColliderObjects[i] = new COLLIDERTYPES[ENUM_CLASS(CGameObject::OBJECTTYPE::OBJECT_END)];
	}

	return S_OK;
}

// 객체 소멸시 매니저에 등록한 콜라이더를 중간에 지워야 하는 경우.
HRESULT CCollider_Manager::Remove_Collider(_uint iCurrentLevelID, CGameObject::OBJECTTYPE eColliderGroup, CCollider* pCollider)
{
	auto iter = find_if(
		m_ColliderObjects[iCurrentLevelID][ENUM_CLASS(eColliderGroup)].begin()
		, m_ColliderObjects[iCurrentLevelID][ENUM_CLASS(eColliderGroup)].end()
		, [pCollider](const CCollider::COLLIDER_INFO& eColliderInfo) {
			return eColliderInfo.pCollider == pCollider;
		});

	if (iter != m_ColliderObjects[iCurrentLevelID][ENUM_CLASS(eColliderGroup)].end())
	{
		Safe_Release((*iter).pCollider);
		m_ColliderObjects[iCurrentLevelID][ENUM_CLASS(eColliderGroup)].erase(iter);
		return S_OK;
	}

	MSG_BOX(TEXT("삭제 실패"));
	return E_FAIL;
}

// 충돌 비교용 1회 등록.
HRESULT CCollider_Manager::Add_ColliderGroup(_uint iCurrentLevelID, CGameObject::OBJECTTYPE eColliderGroup, CCollider::COLLIDER_INFO eColliderInfo)
{
	m_ColliderObjects[iCurrentLevelID][ENUM_CLASS(eColliderGroup)].push_back(eColliderInfo);
	Safe_AddRef(eColliderInfo.pCollider);

	return S_OK;
}

void CCollider_Manager::Priority_Update()
{
	// 등록한 콜라이더들의 제거 확인 진행.
	for (_uint i = 0; i < ENUM_CLASS(CGameObject::OBJECTTYPE::OBJECT_END); i++)
	{
		for (auto iter = m_ColliderObjects[m_iCurrentLevelID][i].begin();
			iter != m_ColliderObjects[m_iCurrentLevelID][i].end();
			++iter)
		{
			iter->pCollider->Priority_Update();
		}
	}
}

// Object들의 Late_Update에서 거리 비교 후 Collider에 등록하기. Priority Update에서 Owner가 제거되니까 Late Update에서 Get_Dead 객체들 제거.
void CCollider_Manager::Update()
{
	m_iCurrentLevelID = m_pGameInstance->Get_CurrentLevelID();

	// 등록한 콜라이더들의 업데이트 진행.
	for (_uint i = 0; i < ENUM_CLASS(CGameObject::OBJECTTYPE::OBJECT_END); i++)
	{
		for (auto iter = m_ColliderObjects[m_iCurrentLevelID][i].begin();
			iter != m_ColliderObjects[m_iCurrentLevelID][i].end();
			++iter)
		{
			iter->pCollider->Update();
		}
	}


	// 등록한 콜라이더들의 상태 값 갱신 (Enter, Stay)
	for (_uint i = 0; i < ENUM_CLASS(CGameObject::OBJECTTYPE::OBJECT_END) - 1; i++)
	{
		for (_uint j = i + 1; j < ENUM_CLASS(CGameObject::OBJECTTYPE::OBJECT_END); ++j)
		{
			// 판별 후 콜라이더에 내용 업데이트.
			Check_Collision_Group(m_ColliderObjects[m_iCurrentLevelID][i], m_ColliderObjects[m_iCurrentLevelID][j]);
		}
	}

	// 자기 자신과의 충돌처리를 확인할 그룹들.
	Check_Collision_Group_Mine(CGameObject::OBJECTTYPE::OBJECT_MONSTER);

}

void CCollider_Manager::Late_Update()
{
	for (_uint i = 0; i < ENUM_CLASS(CGameObject::OBJECTTYPE::OBJECT_END); i++)
	{
		for (auto iter = m_ColliderObjects[m_iCurrentLevelID][i].begin();
			iter != m_ColliderObjects[m_iCurrentLevelID][i].end(); ++iter)
		{
			iter->pCollider->Late_Update();
		}
	}

	for (_uint i = 0; i < ENUM_CLASS(CGameObject::OBJECTTYPE::OBJECT_END); i++)
	{
		for (auto iter = m_ColliderObjects[m_iCurrentLevelID][i].begin();
			iter != m_ColliderObjects[m_iCurrentLevelID][i].end();)
		{
			// 콜라이더 객체들 삭제하기.
			if (iter->pCollider->Get_Owner()->Get_Dead())
			{
				Safe_Release(iter->pCollider);
				iter = m_ColliderObjects[m_iCurrentLevelID][i].erase(iter);
			}
			else
				iter++;
		}
	}
}

CCollider_Manager* CCollider_Manager::Create(_uint iNumLevels)
{
	CCollider_Manager* pInstance = new CCollider_Manager();
	if (FAILED(pInstance->Initialize(iNumLevels)))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CCollider_Manager"));
	}

	return pInstance;
}

void CCollider_Manager::Free()
{
	__super::Free();
	for (_uint i = 0; i < m_iNumLevels; i++)
	{
		Clear(i);
		Safe_Delete_Array(m_ColliderObjects[i]);
	}
	Safe_Delete_Array(m_ColliderObjects);

	Safe_Release(m_pGameInstance);
}

_bool CCollider_Manager::Check_Collision(CCollider::COLLIDER_INFO eLeft, CCollider::COLLIDER_INFO eRight)
{
	if (eLeft.pCollider->Check_Collision(eRight.pCollider))
		return true;

	return false;
}

// Update에서 판별. Exit도.
void CCollider_Manager::Check_Collision_Group(COLLIDERTYPES& eLeft, COLLIDERTYPES& eRight)
{

	auto left = eLeft.begin();
	auto right = eRight.begin();
	_bool isPossible = {};

	if (left == eLeft.end() || right == eRight.end())
		return;




	for (auto leftIter = eLeft.begin(); leftIter != eLeft.end(); ++leftIter)
	{

		for (auto rightIter = eRight.begin(); rightIter != eRight.end(); ++rightIter)
		{
			if (!leftIter->pCollider->Is_Enable() || !rightIter->pCollider->Is_Enable())
				continue;

			// 중간에 꺼질 수도 있음.
			if (!Possible_Collision(leftIter->pCollider, rightIter->pCollider))
				continue;
			
			
			// 충돌이 확인 된다면?
			if (Check_Collision(*leftIter, *rightIter))
			{
				// Collider 추가.
				leftIter->pCollider->Add_Collider(rightIter->pCollider);
				rightIter->pCollider->Add_Collider(leftIter->pCollider);
			}
		}
	}
}

void CCollider_Manager::Check_Collision_Group_Mine(CGameObject::OBJECTTYPE eObjectType)
{
	auto left = m_ColliderObjects[m_iCurrentLevelID][ENUM_CLASS(eObjectType)].begin();
	if (left == m_ColliderObjects[m_iCurrentLevelID][ENUM_CLASS(eObjectType)].end()) return;


	// 자기 자신을 제외한 것들과 충돌 확인하기.
	while (left != m_ColliderObjects[m_iCurrentLevelID][ENUM_CLASS(eObjectType)].end())
	{
		auto right = left;
		++right; // right는 left 다음부터
		for (; right != m_ColliderObjects[m_iCurrentLevelID][ENUM_CLASS(eObjectType)].end();
			++right)
		{
			if (Check_Collision(*left, *right))
			{
				// Collider 추가.
				left->pCollider->Add_Collider(right->pCollider);
				right->pCollider->Add_Collider(left->pCollider);
			}
		}
		++left;
	}


}

_bool CCollider_Manager::Possible_Collision(CCollider* pLeft, CCollider* pRight)
{
	PxU32 iLeft = static_cast<PxU32>(pLeft->Get_CollisionMask());
	PxU32 iRight = static_cast<PxU32>(pRight->Get_CollisionMask());

	return (
		(static_cast<PxU32>(pLeft->Get_CollisionMask()) & static_cast<PxU32>(pRight->Get_Owner()->Get_CollisionGroup())) != 0 &&
		(static_cast<PxU32>(pRight->Get_CollisionMask()) & static_cast<PxU32>(pLeft->Get_Owner()->Get_CollisionGroup())) != 0
		);
}



void CCollider_Manager::Clear(_uint iNumLevels)
{
	if (m_iNumLevels <= iNumLevels)
		return;

	for (_uint i = 0; i < ENUM_CLASS(CGameObject::OBJECTTYPE::OBJECT_END); i++)
	{
		for (auto iter = m_ColliderObjects[iNumLevels][i].begin();
			iter != m_ColliderObjects[iNumLevels][i].end();)
		{
			Safe_Release((*iter).pCollider); // 추가할 때 Add_Ref했으므로 제거.
			iter = m_ColliderObjects[iNumLevels][i].erase(iter);
		}
		m_ColliderObjects[iNumLevels][i].clear();
	}

}


COLLIDERSPACE CCollider_Manager::Get_ColliderSpace()
{
	return m_eColliderSpace;
}

void CCollider_Manager::Change_ColliderSpace()
{
	m_eColliderSpace = m_eColliderSpace == COLLIDERSPACE::SPACE_2D
		? COLLIDERSPACE::SPACE_3D : COLLIDERSPACE::SPACE_2D;
}

_bool CCollider_Manager::Check_Collision_Ray(CCollider* pCollider, const Ray& ray, _float fMaxDistance)
{
	return pCollider->Check_Collision_Ray(ray, fMaxDistance);
}

// Ray에 대한 모든 충돌 Collider 정보를 반환합니다.
void CCollider_Manager::Collect_AllHit_Group_By_Ray(vector<CCollider*>& ourHits, CGameObject::OBJECTTYPE eObjectType, const Ray& ray, _float fMaxDistance)
{
	_uint iLevel = m_pGameInstance->Get_CurrentLevelID();
	auto& vec = m_ColliderObjects[iLevel][ENUM_CLASS(eObjectType)];

	for (auto iter = vec.begin(); iter != vec.end(); iter++)
	{
		// 충돌에 검출된 모든 몬스터 목록을 반환합니다.
		if (Check_Collision_Ray((*iter).pCollider, ray, fMaxDistance))
			ourHits.push_back((*iter).pCollider);
	}
}

//_bool CCollider_Manager::Check_FirstHit_Group_By_Ray(CGameObject::OBJECTTYPE eObjectType, const Ray& ray, _float fMaxDistance)
//{
//	_uint iLevel = m_pGameInstance->Get_CurrentLevelID();
//	auto& vec = m_ColliderObjects[iLevel][ENUM_CLASS(eObjectType)];
//
//	for (auto iter = vec.begin(); iter != vec.end(); iter++)
//	{
//		// 충돌에 검출된 모든 몬스터 목록을 반환합니다.
//		if (Check_Collision_Ray((*iter).pCollider, ray, fMaxDistance))
//			return true;
//	}
//}

