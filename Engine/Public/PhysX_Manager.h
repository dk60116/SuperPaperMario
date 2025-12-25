#pragma once
#include "Base.h"

BEGIN(Engine)

class CPhysX_Manager final : public CBase
{
public:
	enum class COLLIDERSTATUS { ENTER, STAY, COLL_END };
	typedef struct tagCollider
	{
		CGameObject* pLeft;
		CGameObject* pRight;
		COLLIDERSTATUS eStatus;
	}COLLIDER;

private:
	explicit CPhysX_Manager();
	virtual ~CPhysX_Manager() = default;
private:
	HRESULT Initialize();
public:
#pragma region 매니저 제공 함수
	void Simulate(_float fTimeDelta);
	PxRigidActor* Create_RigidActor(PxTransform* _transform, PxGeometry* _geometry, PxActorTypeFlags _actorTypeFlags = PxActorTypeFlag::eRIGID_DYNAMIC, PxMaterial* _material = nullptr, void* _userData = nullptr);
	PxRigidActor* Create_triggerActor(PxTransform* _transform, PxGeometry* _geometry, PxActorTypeFlags _actorTypeFlags, PxMaterial* _material, void* _userData);
	PxController* Create_Controller(PxControllerDesc& desc, void* userData = nullptr);
	HRESULT Add_ActorToScene(PxActor* pActor);
	HRESULT Remove_ActorFromScene(PxActor* pActor);

	CGameObject* PickGameObjectUnderCursor(CGameObject::OBJECTTYPE type, const _float3& ray_origin_, const _float3& ray_dir_, PxVec3& dir, _float fMaxDistance = 1000.f);


	void Add_Collision(CGameObject* pLeft, CGameObject* pRight);
#pragma endregion
	_bool Find_Collision(CGameObject* pLeft, CGameObject* pRight);


public:
	void Clear();
	void Update(); // 충돌 처리.
	void Late_Update(); // 제거.


public:
	class CGameInstance* m_pGameInstance = { nullptr };

private:
	PxDefaultAllocator        m_allocator;
	PxDefaultErrorCallback    m_errorCallback;

	PxFoundation* m_foundation = { nullptr }; // 메모리 할당, 로깅 시스템 등을 초기화
	PxPvd* m_pvd = { nullptr }; // physx visual Debugger, only debug
	PxPhysics* m_physics = { nullptr }; // 모든 물리 객체를 생성하는 팩토리개념
	PxDefaultCpuDispatcher* m_dispatcher = { nullptr }; // 멀티 스테딩을 위한 작업 분배기
	PxScene* m_scene = { nullptr }; // 실제 시물레이션이 일어나는 공간
	PxMaterial* m_material = { nullptr }; // 마찰, 반발 계수 결정 

	PxPvdTransport* transport = { nullptr };


	// 컨트롤러용
	PxControllerManager* manager = { nullptr };
	// 트리거 이벤트 콜백
	CSimulationEventCallback* triggerCallback = { nullptr };

	// Trigger CallBack 관리
	class CEventCallBack* m_pTrigger_CallBack = nullptr;

	// Collision CallBack 관리
	class CHitReport* m_pCollision_CallBack = nullptr;

	map<COLLISIONGROUP, list<COLLIDER>> m_prevColliderMap = {};
	map<COLLISIONGROUP, list<COLLIDER>> m_currColliderMap = {};


private:
	HRESULT Initialize_Scene();

public:
	static CPhysX_Manager* Create();
	virtual void Free() override;

};

END
