#include "PhysX_Manager.h"

CPhysX_Manager::CPhysX_Manager()
{
}

//커스텀 필터.
static PxFilterFlags CustomFilterShader(
	PxFilterObjectAttributes attributes0, PxFilterData filterData0,
	PxFilterObjectAttributes attributes1, PxFilterData filterData1,
	PxPairFlags& pairFlags, const void* /*constantBlock*/, PxU32 /*constantBlockSize*/)
{
	// 기본 충돌 및 콜백 활성화
	pairFlags = PxPairFlag::eCONTACT_DEFAULT
		| PxPairFlag::eNOTIFY_TOUCH_FOUND
		| PxPairFlag::eNOTIFY_TOUCH_LOST
		| PxPairFlag::eNOTIFY_TOUCH_PERSISTS;

	// 트리거는 따로 처리

	// 그룹/마스크 충돌 판정 예시 (word0: 그룹, word1: 마스크)
	if ((filterData0.word1 & filterData1.word0) == 0 || (filterData1.word1 & filterData0.word0) == 0)
		return PxFilterFlag::eSUPPRESS; // 서로 충돌하지 않음

	return PxFilterFlag::eDEFAULT;
}

HRESULT CPhysX_Manager::Initialize()
{
	// 메모리 할당, 로깅 시스템 등을 초기화
	m_foundation = PxCreateFoundation(PX_PHYSICS_VERSION, m_allocator, m_errorCallback);
	if (!m_foundation)
	{
		MSG_BOX(TEXT("PxCreateFoundation Failed"));
		return E_FAIL;
	}

	// physx visual Debugger 초기화, 리소스를 많이 잡아먹으니 ifdef _DEBUG 쓰는걸 권장
	m_pvd = PxCreatePvd(*m_foundation);
	transport = PxDefaultPvdSocketTransportCreate("127.0.0.1", 5425, 10);
	m_pvd->connect(*transport, PxPvdInstrumentationFlag::eALL);
	if (!m_pvd)
	{
		MSG_BOX(TEXT("PxCreatePvd Failed"));
		return E_FAIL;
	}

	// 모든 물리 객체를 생성하는 팩토리개념
	m_physics = PxCreatePhysics(PX_PHYSICS_VERSION, *m_foundation, PxTolerancesScale(), true, m_pvd);
	if (!m_physics)
	{
		MSG_BOX(TEXT("PxCreatePhysics Failed"));
		return E_FAIL;
	}

	triggerCallback = new CSimulationEventCallback();
	// 실제 시물레이션이 일어나는 공간
	Initialize_Scene();
	return S_OK;
}

void CPhysX_Manager::Simulate(_float fTimeDelta)
{
	if (m_scene)
	{
		m_scene->simulate(fTimeDelta);
		m_scene->fetchResults(true); // blocking call
	}

}

PxRigidActor* CPhysX_Manager::Create_RigidActor(PxTransform* _transform, PxGeometry* _geometry, PxActorTypeFlags _actorTypeFlags, PxMaterial* _material, void* _userData)
{
	PxRigidActor* pActor = nullptr;
	PxShape* pShape = nullptr;
	if (_actorTypeFlags == PxActorTypeFlag::eRIGID_DYNAMIC)
	{
		pActor = m_physics->createRigidDynamic(*_transform);
	}
	else
	{
		pActor = m_physics->createRigidStatic(*_transform);
	}

	if (_material)
	{
		pShape = m_physics->createShape(*_geometry, *_material);
	}
	else
	{
		pShape = m_physics->createShape(*_geometry, *m_material);
	}

	CGameObject* pGameObject = static_cast<CGameObject*>(_userData);
	PxFilterData filterData;


	switch (pGameObject->Get_CollisionGroup())
	{
	case COLLISIONGROUP::EVENT_BLOCK:
	{
		filterData.word0 = static_cast<PxU32>(COLLISIONGROUP::EVENT_BLOCK); // 예: 그룹(ENUM)
		filterData.word1 = static_cast<PxU32>(COLLISIONGROUP::PLAYER);
	}
	break;
	case COLLISIONGROUP::STATIC_BLOCK:
	{
		filterData.word0 = static_cast<PxU32>(COLLISIONGROUP::STATIC_BLOCK); // 예: 그룹(ENUM)
		filterData.word1 = static_cast<PxU32>(COLLISIONGROUP::PLAYER);
	}
	break;
	}
	pShape->setSimulationFilterData(filterData);
	pActor->attachShape(*pShape);
	pActor->userData = reinterpret_cast<void*>(_userData); // 사용자 정의 데이터 설정

	return pActor;
}

PxRigidActor* CPhysX_Manager::Create_triggerActor(PxTransform* _transform, PxGeometry* _geometry, PxActorTypeFlags _actorTypeFlags, PxMaterial* _material, void* _userData)
{
	PxRigidActor* pActor = nullptr;
	PxShape* pShape = nullptr;
	if (_actorTypeFlags == PxActorTypeFlag::eRIGID_DYNAMIC)
	{
		pActor = m_physics->createRigidDynamic(*_transform);
	}
	else
	{
		pActor = m_physics->createRigidStatic(*_transform);
	}

	if (_material)
	{
		pShape = m_physics->createShape(*_geometry, *_material);
	}
	else
	{
		pShape = m_physics->createShape(*_geometry, *m_material);
	}

	PxFilterData filterData;
	filterData.word0 = static_cast<PxU32>(COLLISIONGROUP::TRIGGER); // 예: 그룹(ENUM)
	filterData.word1 = static_cast<PxU32>(COLLISIONGROUP::PLAYER);

	pShape->setFlag(PxShapeFlag::eSIMULATION_SHAPE, false); // 시뮬레이션용이 아닌 경우
	pShape->setFlag(PxShapeFlag::eTRIGGER_SHAPE, true); // 트리거로 설정
	pShape->setSimulationFilterData(filterData);
	pShape->userData = reinterpret_cast<void*>(_userData); // 사용자 정의 데이터 설정
	pActor->attachShape(*pShape);
	pActor->userData = reinterpret_cast<void*>(_userData); // 사용자 정의 데이터 설정

	return pActor;
}


PxController* CPhysX_Manager::Create_Controller(PxControllerDesc& desc, void* userData)
{
	if (!manager)
	{
		MSG_BOX(TEXT("PxCreateControllerManager Failed"));
		return nullptr;
	}
	if (desc.material == nullptr)
	{
		desc.material = m_material; // 재질이 지정되지 않은 경우 기본 재질 사용
	}

	if (m_pCollision_CallBack == nullptr)
	{
		MSG_BOX(TEXT("Collision CallBack Create Failed"));
		return nullptr;
	}

	desc.userData = reinterpret_cast<void*>(userData); // 사용자 정의 데이터 설정
	desc.reportCallback = m_pCollision_CallBack;

	PxController* pController = manager->createController(desc);

	PxShape* controllerShape = nullptr;
	pController->getActor()->getShapes(&controllerShape, 1);

	PxRigidDynamic* actor = pController->getActor();
	actor->userData = userData;

	// 플레이어가 충돌하는 그룹 한번 구별해본거거
	CGameObject* pGameObject = static_cast<CGameObject*>(userData);
	PxFilterData filterData;

	switch (pGameObject->Get_CollisionGroup())
	{
	case COLLISIONGROUP::PLAYER:
	{
		filterData.word0 = static_cast<PxU32>(COLLISIONGROUP::PLAYER); // 예: 그룹(ENUM)
		filterData.word1 =
			static_cast<PxU32>(COLLISIONGROUP::STATIC_BLOCK) |  // 예: 충돌 허용 그룹
			static_cast<PxU32>(COLLISIONGROUP::EVENT_BLOCK) |
			static_cast<PxU32>(COLLISIONGROUP::ENEMY) |
			static_cast<PxU32>(COLLISIONGROUP::TRIGGER);
	}
	break;
	case COLLISIONGROUP::ENEMY:
	{
		filterData.word0 = static_cast<PxU32>(COLLISIONGROUP::ENEMY); // 예: 그룹(ENUM)
		filterData.word1 = static_cast<PxU32>(COLLISIONGROUP::ENEMY) |
			static_cast<PxU32>(COLLISIONGROUP::PLAYER);
	}
	break;
	}

	controllerShape->setSimulationFilterData(filterData);

	return pController;
}

HRESULT CPhysX_Manager::Add_ActorToScene(PxActor* pActor)
{
	if (m_scene && pActor)
	{
		if (!m_scene->addActor(*pActor))
		{
			MSG_BOX(TEXT("Failed to add actor to scene"));
			return E_FAIL; // Actor 추가 실패
		}
	}
	return S_OK;
}

HRESULT CPhysX_Manager::Remove_ActorFromScene(PxActor* pActor)
{
	if (m_scene && pActor)
	{
		m_scene->removeActor(*pActor);
	}

	return S_OK;
}


void CPhysX_Manager::Clear()
{
	m_pCollision_CallBack->Clear();
}




HRESULT CPhysX_Manager::Initialize_Scene()
{
	// 커스텀 필터 => 콜백을 지정하기 위함.
// 실제 시물레이션이 일어나는 공간
	PxSceneDesc sceneDesc(m_physics->getTolerancesScale());

	m_pTrigger_CallBack = CEventCallBack::Create();
	sceneDesc.gravity = PxVec3(0.0f, -9.81f, 0.0f); // 중력
	m_dispatcher = PxDefaultCpuDispatcherCreate(4); // 물리 연산을 담당할 스레드 개수
	sceneDesc.cpuDispatcher = m_dispatcher;
	sceneDesc.filterShader = CustomFilterShader; // => 그룹별로 충돌할지 말지 결정할라고 한거거든.
	sceneDesc.simulationEventCallback = m_pTrigger_CallBack;

	m_scene = m_physics->createScene(sceneDesc);

	// Collision CallBack;
	m_pCollision_CallBack = CHitReport::Create();


	// pvd 옵션 지정,  리소스를 많이 잡아먹으니 ifdef _DEBUG 쓰는걸 권장
	PxPvdSceneClient* pvdClient = m_scene->getScenePvdClient();
	if (pvdClient)
	{
		pvdClient->setScenePvdFlag(physx::PxPvdSceneFlag::eTRANSMIT_CONSTRAINTS, true); // 조인트(Constraints) 정보 전송
		pvdClient->setScenePvdFlag(physx::PxPvdSceneFlag::eTRANSMIT_CONTACTS, true); // 충돌 정보 전송
		pvdClient->setScenePvdFlag(physx::PxPvdSceneFlag::eTRANSMIT_SCENEQUERIES, true); // 레이캐스트, 오버랩 등 결과 전송
	}
	if (!m_scene)
	{
		MSG_BOX(TEXT("PxCreateScene Failed"));
		return E_FAIL;
	}


	// 재질
	m_material = m_physics->createMaterial(0.5f, 0.5f, 0.f);  // staticFriction, dynamicFriction, restitution
	if (!m_material)
	{
		MSG_BOX(TEXT("PxCreateMaterial Failed"));
		return E_FAIL;
	}

	// 컨트롤러 용
	manager = PxCreateControllerManager(*m_scene);

	return S_OK;
}

CGameObject* CPhysX_Manager::PickGameObjectUnderCursor(CGameObject::OBJECTTYPE type, const _float3& ray_origin_, const _float3& ray_dir_, PxVec3& dir, _float fMaxDistance)
{
	PxRaycastBuffer hit_buffer;  // 결과를 저장할 버퍼

	// ray_dir_는 단위 벡터로 정규화 되어 있다고 가정
	bool isHit = m_scene->raycast(
		PxVec3(ray_origin_.x, ray_origin_.y, ray_origin_.z), // Origin
		PxVec3(ray_dir_.x, ray_dir_.y, ray_dir_.z),           // Direction (normalized)
		fMaxDistance,                                              // Max distance
		hit_buffer                                            // 결과 저장
	);

	if (isHit && hit_buffer.hasBlock) {
		PxRaycastHit& hit = hit_buffer.block;
		CGameObject* obj = reinterpret_cast<CGameObject*>(hit.actor->userData);
		dir = hit.normal;
		if (obj && obj->Get_ObjectType() == type) {
			return obj;
		}
	}
	return nullptr;
}

void CPhysX_Manager::Add_Collision(CGameObject* pLeft, CGameObject* pRight)
{
	if (!pLeft || !pRight)
		return;

	if (pLeft->Get_Dead() || pRight->Get_Dead())
		return;

	if (!Find_Collision(pLeft, pRight))
	{
		COLLISIONGROUP eCollisonGroup = pLeft->Get_CollisionGroup();
		COLLISIONGROUP eRightCollisonGroup = pRight->Get_CollisionGroup();

		_uint xint = static_cast<_uint>(eRightCollisonGroup);
		COLLIDER eCollider{ pLeft, pRight, COLLIDERSTATUS::ENTER };

		// 없다면 넣어주기.
		m_currColliderMap[eCollisonGroup].push_back(eCollider);
	}
	
}

// 찾고자 하는 Collider가 있는가?
_bool CPhysX_Manager::Find_Collision(CGameObject* pLeft, CGameObject* pRight)
{
	if (!pLeft || !pRight)
		return false;

	COLLISIONGROUP eCollisonGroup = pLeft->Get_CollisionGroup();

	auto collisionList = m_currColliderMap[eCollisonGroup];
	
	auto it = find_if(collisionList.begin(), collisionList.end(), [pLeft, pRight](COLLIDER& eCollider){
			return eCollider.pLeft == pLeft && eCollider.pRight == pRight;
		});

	return it != collisionList.end();
}

// Enter Stay Exit 처리.
void CPhysX_Manager::Update()
{
	m_pCollision_CallBack->Update();
}

/*
* Collider 들의 Late Update
*/
void CPhysX_Manager::Late_Update()
{
	/*COLLIDER eCollider{};
	COLLISIONGROUP eCollisionGroup{};
	

	for (auto& Pair : m_currColliderMap)
	{
		eCollisionGroup = Pair.first;

		auto& collList = m_currColliderMap[eCollisionGroup];

		for (auto iter = collList.begin(); iter != collList.end(); )
		{
			if (iter->pRight->Get_Dead() || iter->pLeft->Get_Dead())
			{
				iter->pLeft->On_Collision_Exit(iter->pRight);
				iter = collList.erase(iter);
			}
			else
			{
				iter++;
			}
				
		}
	}

	m_prevColliderMap.swap(m_currColliderMap);
	m_currColliderMap.clear();*/
}

CPhysX_Manager* CPhysX_Manager::Create()
{
	CPhysX_Manager* pInstance = new CPhysX_Manager();
	if (FAILED(pInstance->Initialize()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CPhysX_Manager"));
	}

	return pInstance;
}

void CPhysX_Manager::Free()
{
	__super::Free();
	Safe_Release(m_pGameInstance);// PxPvdTransport 해제
	manager->release(); // PxControllerManager 해제
	if (triggerCallback)
		delete triggerCallback; // 트리거 콜백 해제

	if (m_scene)
	{
		m_scene->release(); // PxScene 해제
	}
	if (m_dispatcher)
	{
		m_dispatcher->release(); // PxDefaultCpuDispatcher 해제
	}
	if (m_material)
	{
		m_material->release(); // PxMaterial 해제
	}
	if (m_physics)
	{
		m_physics->release(); // PxPhysics 해제
	}
	if (m_pvd)
	{
		m_pvd->disconnect();
		m_pvd->release(); // PxPvd 해제
	}
	if (transport)
		transport->release();
	if (m_foundation)
	{
		m_foundation->release(); // PxFoundation 해제
	}
	if (m_pTrigger_CallBack)
	{
		m_pTrigger_CallBack->Free();
		delete m_pTrigger_CallBack;
		m_pTrigger_CallBack = nullptr;
	}

	if (m_pCollision_CallBack)
	{
		m_pCollision_CallBack->Free();
		delete m_pCollision_CallBack;
		m_pCollision_CallBack = nullptr;
	}

	m_prevColliderMap.clear();
	m_currColliderMap.clear();

}
