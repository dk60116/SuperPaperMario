#include "HitReport.h"


CHitReport::~CHitReport()
{
	Safe_Release(m_pGameInstance);
}

CHitReport::CHitReport()
	: m_pGameInstance(CGameInstance::GetInstance())
{
	Safe_AddRef(m_pGameInstance);
}

// simulate
// 이거는 Controller에 콜백 지정하고 컨트롤러랑 Actor들 닿을때 호출
void CHitReport::onShapeHit(const PxControllerShapeHit& hit)
{
 	PxRigidActor* actor = hit.actor;
	
	CGameObject* pActorObject{ nullptr };
	CGameObject* pControllerObject{ nullptr };
	pControllerObject = static_cast<CGameObject*>(hit.controller->getUserData());
	pActorObject = static_cast<CGameObject*>(actor->userData);

	if (!pControllerObject || !pActorObject)
		return;

	if (pControllerObject->Get_Dead() || pActorObject->Get_Dead())
		return;

	ColliderPair newPair{ pActorObject, pControllerObject };


	COLLISIONGROUP SrcGroup = pControllerObject->Get_CollisionGroup();
	COLLISIONGROUP DestGroup = pActorObject->Get_CollisionGroup();
	
	// 등록된 쌍인지 체크
	_bool found = false;
	for (const auto& pair : m_currFrameCollisions)
	{
		if (pair.Equals(newPair))
		{
			found = true;
			break;
		}
	}
	if (!found)
	{
		m_currFrameCollisions.push_back(newPair);
	}

}

void CHitReport::onControllerHit(const PxControllersHit& hit)
{
	CGameObject* pSrc = static_cast<CGameObject*>(hit.controller->getUserData());
	CGameObject* pDest = static_cast<CGameObject*>(hit.other->getUserData());

	COLLISIONGROUP SrcGroup = pSrc->Get_CollisionGroup();
	COLLISIONGROUP DestGroup = pDest->Get_CollisionGroup();

	switch (DestGroup)
	{
	case COLLISIONGROUP::ENEMY:
	{
		_float3 vPush = _float3(hit.dir.x, hit.dir.y, hit.dir.z);
		pDest->On_Collision_Enter(pSrc, vPush);
		pSrc->On_Collision_Enter(pDest, vPush);
	}
	break;

	case COLLISIONGROUP::PLAYER:

		break;
	}
}

void CHitReport::onObstacleHit(const PxControllerObstacleHit& hit)
{
}

/*
* void GameLoop(float fTimeDelta)
{
    // 2. 게임 오브젝트 전처리(이동, 상태 등)
    ObjectManager->Priority_Update(fTimeDelta);
    ObjectManager->Update(fTimeDelta);

    PhysX_Manager->PreSimulate(fTimeDelta);
    PhysX_Manager->Simulate(fTimeDelta);

    // 5. LateUpdate/후처리에서 실제 충돌/트리거 처리
    ObjectManager->Late_Update(fTimeDelta);

    // [★ 바로 이 시점에 콜백으로 쌓아둔 충돌쌍 후처리]
    PhysX_Manager->PostProcess(); // (Stay/Enter/Exit 처리, set/map 정리)
	...
	
}
*/

void CHitReport::Update()
{
	auto RemoveDeadPairs = [](std::vector<ColliderPair>& list) {
		for (auto it = list.begin(); it != list.end(); ) {
			if (it->pA == nullptr || it->pB == nullptr || it->pA->Get_Dead() || it->pB->Get_Dead())
				it = list.erase(it); // 죽은 객체 포함된 쌍 제거
			else
				++it;
		}
		};


	RemoveDeadPairs(m_prevFrameCollisions);
	RemoveDeadPairs(m_currFrameCollisions);

	// 1. 이번 프레임 쌍을 모두 순회
	for (const auto& curr : m_currFrameCollisions)
	{
		_bool wasInPrev = false;
		for (const auto& prev : m_prevFrameCollisions)
		{
			if (curr.Equals(prev))
			{
				wasInPrev = true;
				break;
			}
		}
		if (wasInPrev)
		{
			if (curr.pA->Get_Dead() || curr.pB->Get_Dead())
			{
				
			}
			else
			{
				// STAY
				curr.pA->On_Collision_Stay(curr.pB);
				curr.pB->On_Collision_Stay(curr.pA);
			}
			
		}
		else
		{
			// ENTER
			curr.pA->On_Collision_Enter(curr.pB);
			curr.pB->On_Collision_Enter(curr.pA);
		}
	}

	// 2. 이전 프레임엔 있었지만, 이번 프레임에 없는 쌍: EXIT
	for (const auto& prev : m_prevFrameCollisions)
	{
		_bool foundInCurr = false;
		for (const auto& curr : m_currFrameCollisions)
		{
			if (prev.Equals(curr))
			{
				foundInCurr = true;
				break;
			}
		}
		if (!foundInCurr)
		{
			prev.pA->On_Collision_Exit(prev.pB);
			prev.pB->On_Collision_Exit(prev.pA);
		}
	}

	// 3. prev <-> curr swap, curr clear
	m_prevFrameCollisions.swap(m_currFrameCollisions);
	m_currFrameCollisions.clear();
}

void CHitReport::Clear()
{
	m_prevFrameCollisions.clear();
	m_currFrameCollisions.clear();
}



CHitReport* CHitReport::Create()
{
	return new CHitReport();
}

void CHitReport::Free()
{
	m_prevFrameCollisions.clear();
	m_currFrameCollisions.clear();
}
