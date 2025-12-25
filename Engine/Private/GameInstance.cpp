#include "GameInstance.h"


IMPLEMENT_SINGLETON(CGameInstance)

#pragma region ENGINE
CGameInstance::CGameInstance()
{
}

HRESULT CGameInstance::Initialize_Engine(const ENGINE_DESC& EngineDesc, LPDIRECT3DDEVICE9* ppOut)
{
	// Console 초기화:
	m_pConsole = CConsole::Create();
	if (nullptr == m_pConsole)
		return E_FAIL;

	// Input Manager 초기화:
	m_pInput_Manager = CInputManager::Create();
	if (nullptr == m_pInput_Manager)
		return E_FAIL;

	// 1. Graphic Device 초기화;
	m_pGraphic_Device = CGraphic_Device::Create(EngineDesc.hWnd, EngineDesc.eWinMode, EngineDesc.iWinSizeX, EngineDesc.iWinSizeY, ppOut);
	if (nullptr == m_pGraphic_Device)
		return E_FAIL;

	// 2. Level Manager 초기화;
	m_pLevel_Manager = CLevel_Manager::Create();
	if (nullptr == m_pLevel_Manager)
		return E_FAIL;

	// 3. Prototype Manager 초기화;
	m_pPrototype_Manager = CPrototype_Manager::Create(EngineDesc.iNumLevels);
	if (nullptr == m_pPrototype_Manager)
		return E_FAIL;

	// 4. Object_Manager 초기화;
	m_pObject_Manager = CObject_Manager::Create(EngineDesc.iNumLevels);
	if (nullptr == m_pObject_Manager)
		return E_FAIL;

	// 5. Renderer 초기화
	m_pRenderer = CRenderer::Create(*ppOut);
	if (nullptr == m_pRenderer)
		return E_FAIL;

	// 6. Timer_Manager 생성
	m_pTimer_Manager = CTimer_Manager::Create();
	if (nullptr == m_pTimer_Manager)
		return E_FAIL;

	m_pSound_Manager = CSoundMgr::Create();
	if (m_pSound_Manager == nullptr)
		return E_FAIL;

	m_pPicking = CPicking::Create(*ppOut, EngineDesc.hWnd);
	if (nullptr == m_pPicking)
		return E_FAIL;

	// 9. PhysX_Manager 생성
	m_pPhysX_Manager = CPhysX_Manager::Create();
	if (nullptr == m_pPhysX_Manager)
		return E_FAIL;

	m_pCollider_Manager = CCollider_Manager::Create(EngineDesc.iNumLevels);
	if (nullptr == m_pCollider_Manager)
		return E_FAIL;

	//10. EventBus 생성
	m_pEventBus = CEventBus::Create(EngineDesc.iNumLevels);
	if (nullptr == m_pEventBus)
		return E_FAIL;

	//11. Effect_Manager생성
	m_pEffect_Manager = CEffect_Manager::Create();
	if (nullptr == m_pEffect_Manager)
		return E_FAIL;

	return S_OK;
}

void CGameInstance::Update_Engine(_float fTimeDelta)
{
	m_fTimeDelta = fTimeDelta;
	/* 업데이트 순서를 여기에 정의 */

	// 여기서 삭제..
	m_pCollider_Manager->Priority_Update();
	m_pObject_Manager->Priority_Update(fTimeDelta);

	m_pPicking->Update();
	m_pObject_Manager->Update(fTimeDelta);

	if (!m_Is2D)
		m_pPhysX_Manager->Simulate(fTimeDelta); // Set_Dead()
	else
		m_pCollider_Manager->Update();

	m_pObject_Manager->Late_Update(fTimeDelta);
	m_pEffect_Manager->Update(fTimeDelta);

	//if (!m_Is2D)
	//	m_pPhysX_Manager->Update(); // Get_Dead() 
	//else
	//	m_pCollider_Manager->Late_Update(); // 판정 및. 제거.

	m_pPhysX_Manager->Update(); // Get_Dead() 
	m_pCollider_Manager->Late_Update(); // 판정 및. 제거.

	m_pLevel_Manager->Update(fTimeDelta);
}

HRESULT CGameInstance::Clear_Resources(_uint iCurrentLevelID)
{
	// Loading에서 지우니까 => 제가 객체를 Loading에서 만들고
	// 1. Loading에서 객체만들기
	// 1-2. Collider 등록도해버려서 => 이게 Loading에 등록되는거 같은데.
	// 2. 만든 객체를 Level 전달해주는데
	/* 객체 정리 */
	m_Is2D = true; // 무조건 2D시작.
	m_pEffect_Manager->Remove_ActiveEffects(TEXT("REMOVE"));
	m_pEventBus->Clear(iCurrentLevelID);
	m_pObject_Manager->Clear(iCurrentLevelID);
	m_pPrototype_Manager->Clear(iCurrentLevelID);
	m_pPhysX_Manager->Clear();
	m_pCollider_Manager->Clear(iCurrentLevelID);

	/* 자원 정리 */
	return S_OK;
}

const _float CGameInstance::Get_GlobalTime()
{
	return m_fTimeDelta;
}

void CGameInstance::Change_Space()
{
	m_Is2D = !m_Is2D;
}

const _bool CGameInstance::Is2D() const
{
	return m_Is2D;
}

void CGameInstance::Render_Begin(D3DXCOLOR Color)
{
	if (nullptr != m_pGraphic_Device)
		m_pGraphic_Device->Render_Begin(Color);
}

HRESULT CGameInstance::Draw()
{
	if (nullptr == m_pLevel_Manager ||
		nullptr == m_pRenderer)
		return E_FAIL;

	if (FAILED(m_pRenderer->Draw()))
		return E_FAIL;

	if (FAILED(m_pLevel_Manager->Render()))
		return E_FAIL;




	return S_OK;
}

void CGameInstance::Render_End(HWND hWnd)
{
	if (nullptr != m_pGraphic_Device)
		m_pGraphic_Device->Render_End(hWnd);
}
#pragma endregion



#pragma region LEVEL_MANAGER
HRESULT CGameInstance::Open_Level(_uint iLevelID, CLevel* pNewLevel)
{
	// Level 교체
	if (nullptr == m_pLevel_Manager)
		return E_FAIL;
	return m_pLevel_Manager->Open_Level(iLevelID, pNewLevel);
}

const _uint CGameInstance::Get_CurrentLevelID() const
{
	return m_pLevel_Manager->Get_CurrentLevelID();
}
#pragma endregion




#pragma region PROTOTYPE_MANAGER
HRESULT CGameInstance::Add_Prototype(_uint iPrototpyeLevelIndex, const _wstring& strProtoTypeTag, CBase* pBase)
{
	if (nullptr == m_pPrototype_Manager)
		return E_FAIL;

	return m_pPrototype_Manager->Add_Prototype(iPrototpyeLevelIndex, strProtoTypeTag, pBase);
}

CBase* CGameInstance::Clone_Prototype(PROTOTYPE ePrototype, _uint iPrototpyeLevelIndex, const _wstring& strProtoTypeTag, void* pArg)
{
	if (nullptr == m_pPrototype_Manager)
		return nullptr;

	return m_pPrototype_Manager->Clone_Prototype(ePrototype, iPrototpyeLevelIndex, strProtoTypeTag, pArg);
}
#pragma endregion


#pragma region OBJECT_MANAGER
HRESULT CGameInstance::Add_GameObject_ToLayer(_uint iLayerLevelIndex, const _wstring& strLayerTag, _uint iPrototypeLevelIndex, const _wstring& strPrototypeTag, void* pArg)
{
	if (nullptr == m_pObject_Manager)
		return E_FAIL;

	return m_pObject_Manager->Add_GameObject_ToLayer(iLayerLevelIndex, strLayerTag, iPrototypeLevelIndex, strPrototypeTag, pArg);
}

CLayer* CGameInstance::Get_Layer(_uint iLevelIndex, const _wstring& strLayerTag)
{
	if (nullptr == m_pObject_Manager)
		return nullptr;
	return m_pObject_Manager->Get_Layer(iLevelIndex, strLayerTag);
}

CComponent* CGameInstance::Find_Component(_uint iLayerLevelIndex, const _wstring& strLayerTag, const _wstring& strComponentTag, _uint iIndex)
{
	if (nullptr == m_pObject_Manager)
		return nullptr;
	return m_pObject_Manager->Find_Component(iLayerLevelIndex, strLayerTag, strComponentTag, iIndex);
}

CGameObject* CGameInstance::Get_GameObject(_uint iLevelIndex, const _wstring& strLayerTag, _uint iIndex)
{
	if (nullptr == m_pObject_Manager)
		return nullptr;
	return m_pObject_Manager->Get_GameObject(iLevelIndex, strLayerTag, iIndex);
}
#pragma endregion



#pragma region RENDERER
HRESULT CGameInstance::Add_RenderGroup(RENDERGROUP eRenderGroup, CGameObject* pRenderObject)
{
	if (nullptr == m_pRenderer)
		return E_FAIL;

	return m_pRenderer->Add_RenderGroup(eRenderGroup, pRenderObject);
}
HRESULT CGameInstance::Add_ColliderGroup(_uint iCurrentLevelID, CGameObject::OBJECTTYPE eColliderGroup, CCollider::COLLIDER_INFO eColliderInfo)
{
	return m_pCollider_Manager->Add_ColliderGroup(iCurrentLevelID, eColliderGroup, eColliderInfo);
}
HRESULT CGameInstance::Remove_Collider(_uint iCurrentLevelID, CGameObject::OBJECTTYPE eColliderGroup, CCollider* pCollider)
{
	return m_pCollider_Manager->Remove_Collider(iCurrentLevelID, eColliderGroup, pCollider);
}
void CGameInstance::Collect_AllHit_Group_By_Ray(vector<CCollider*>& ourHits, CGameObject::OBJECTTYPE eObjectType, const Ray& ray, _float fMaxDistance)
{
	return m_pCollider_Manager->Collect_AllHit_Group_By_Ray(ourHits, eObjectType, ray, fMaxDistance);
}
#pragma endregion


#pragma region TIMER_MANAGER
_float CGameInstance::Get_TimeDelta(const _wstring& strTimerTag)
{
	return m_pTimer_Manager->Get_TimeDelta(strTimerTag);
}

HRESULT CGameInstance::Add_Timer(const _wstring& strTimerTag)
{
	return m_pTimer_Manager->Add_Timer(strTimerTag);
}

void CGameInstance::Compute_TimeDelta(const _wstring& strTimerTag)
{
	m_pTimer_Manager->Compute_TimeDelta(strTimerTag);
}
#pragma endregion

#pragma region SOUND_MANAGER
void CGameInstance::PlayEffectSound(const TCHAR* pSoundKey, CHANNELID eID, float fVolume)
{
	if (m_pSound_Manager)
		m_pSound_Manager->PlaySound(pSoundKey, eID, fVolume);
}
void CGameInstance::StopAndPlayEffectSound(const TCHAR* pSoundKey, CHANNELID eID, float fVolume)
{
	if (m_pSound_Manager)
	{
		m_pSound_Manager->StopSound(eID);
		m_pSound_Manager->PlaySound(pSoundKey, eID, fVolume);
	}
}
void CGameInstance::PlayBGM(const TCHAR* pSoundKey, float fVolume)
{
	if (m_pSound_Manager)
		m_pSound_Manager->PlayBGM(pSoundKey, fVolume);
}
void CGameInstance::StopSound(CHANNELID eID)
{
	if (m_pSound_Manager)
		m_pSound_Manager->StopSound(eID);
}
void CGameInstance::StopAll()
{
	if (m_pSound_Manager)
		m_pSound_Manager->StopAll();
}
void CGameInstance::SetChannelVolume(CHANNELID eID, float fVolume)
{
	if (m_pSound_Manager)
		m_pSound_Manager->SetChannelVolume(eID, fVolume);
}
CHANNELID CGameInstance::RandomChannel(CHANNELID eMinID, CHANNELID eMaxID)
{
	_uint Id = static_cast<_uint>(Rand(ENUM_CLASS(eMinID), ENUM_CLASS(eMaxID)));
	return	static_cast<CHANNELID>(Id);

}
#pragma endregion

#pragma region PICKING
bool CGameInstance::isPicked(const _float3& boxMin, const _float3& boxMax, _uint& face)
{
	return m_pPicking->isPicked(boxMin, boxMax, face);;
}
CGameObject* CGameInstance::isPicked(CGameObject::OBJECTTYPE _type, PxVec3& dir)
{
	if (nullptr == m_pPicking)
		return nullptr;
	return m_pPhysX_Manager->PickGameObjectUnderCursor(_type, m_pPicking->Get_RayOrigin(), m_pPicking->Get_RayDir(), dir);
}
#pragma endregion

#pragma region PhysX
PxRigidActor* CGameInstance::Create_RigidActor(PxTransform* _transform, PxGeometry* _geometry, PxActorTypeFlags _actorTypeFlags, PxMaterial* _material, void* _userData)
{
	if (nullptr == m_pPhysX_Manager)
		return nullptr;
	return m_pPhysX_Manager->Create_RigidActor(_transform, _geometry, _actorTypeFlags, _material, _userData);
}
PxRigidActor* CGameInstance::Create_triggerActor(PxTransform* _transform, PxGeometry* _geometry, PxActorTypeFlags _actorTypeFlags, PxMaterial* _material, void* _userData)
{
	if (nullptr == m_pPhysX_Manager)
		return nullptr;
	return m_pPhysX_Manager->Create_triggerActor(_transform, _geometry, _actorTypeFlags, _material, _userData);
}
PxController* CGameInstance::Create_Controller(PxControllerDesc& desc, void* userData)
{
	if (nullptr == m_pPhysX_Manager)
		return nullptr;
	return m_pPhysX_Manager->Create_Controller(desc, userData);
}
HRESULT CGameInstance::Add_ActorToScene(PxActor* pActor)
{
	if (nullptr == m_pPhysX_Manager)
		return E_FAIL;
	return m_pPhysX_Manager->Add_ActorToScene(pActor);
}
HRESULT CGameInstance::Remove_ActorFromScene(PxActor* pActor)
{
	if (nullptr == m_pPhysX_Manager)
		return E_FAIL;
	return m_pPhysX_Manager->Remove_ActorFromScene(pActor);
}

void CGameInstance::Add_Collision(CGameObject* pLeft, CGameObject* pRight)
{
	if (nullptr == m_pPhysX_Manager)
		return;

	m_pPhysX_Manager->Add_Collision(pLeft, pRight);
}

CGameObject* CGameInstance::PickGameObjectUnderCursor(CGameObject::OBJECTTYPE type, const _float3& ray_origin_, const _float3& ray_dir_, PxVec3& dir, _float fMaxDistance)
{
	if (nullptr == m_pPhysX_Manager)
		return nullptr;

	return m_pPhysX_Manager->PickGameObjectUnderCursor(type, ray_origin_, ray_dir_, dir, fMaxDistance);
}

#pragma endregion

#pragma region EVENTBUS

void CGameInstance::Subscribe(_uint iCurrentLevelID, const _wstring& EventName, CBase* pObject, function<void(void*)> Callback)
{
	if (m_pEventBus)
		m_pEventBus->Subscribe(iCurrentLevelID, EventName, pObject, Callback);
}

void CGameInstance::Publish(_uint iCurrentLevelID, const _wstring& EventName, void* EventData)
{
	if (m_pEventBus)
		m_pEventBus->Publish(iCurrentLevelID, EventName, EventData);
}

void CGameInstance::UnSubscribe(_uint iCurrentLevelID, const _wstring& EventName, CBase* pObject)
{
	if (m_pEventBus)
		m_pEventBus->UnSubscribe(iCurrentLevelID, EventName, pObject);
}
#pragma endregion

#pragma region Effect_Manager

HRESULT CGameInstance::Add_EffectObject(const _wstring& EffectName, _uint iPrototypeLevelIndex, const _wstring& strPrototypeTag, void* pArg)
{
	if (m_pEffect_Manager)
		return m_pEffect_Manager->Add_EffectObject(EffectName, iPrototypeLevelIndex, strPrototypeTag, pArg);
	return S_OK;
}

void CGameInstance::PlayEffects(const _wstring& EffectName, const _float3 vPos)
{
	if (m_pEffect_Manager)
		m_pEffect_Manager->PlayEffects(EffectName, vPos);
}

void CGameInstance::Remove_ActiveEffects(const _wstring& EffectName)
{
	if (m_pEffect_Manager)
		m_pEffect_Manager->Remove_ActiveEffects(EffectName);
}

_float CGameInstance::Rand_Normal()
{
	return static_cast<_float>(rand()) / RAND_MAX;
}

_float CGameInstance::Rand(_float fMin, _float fMax)
{
	return fMin + Rand_Normal() * (fMax - fMin);
}

#pragma endregion



void CGameInstance::Release_Engine()
{
	Release();
	Safe_Release(m_pPicking);
	Safe_Release(m_pInput_Manager);
	Safe_Release(m_pTimer_Manager);
	Safe_Release(m_pRenderer);

	Safe_Release(m_pEventBus);
	Safe_Release(m_pCollider_Manager);
	Safe_Release(m_pObject_Manager);
	Safe_Release(m_pPrototype_Manager);
	Safe_Release(m_pLevel_Manager);
	Safe_Release(m_pSound_Manager);

	Safe_Release(m_pPhysX_Manager);
	Safe_Release(m_pEffect_Manager);
	// 마지막에 제거.
	Safe_Release(m_pGraphic_Device);
	Safe_Release(m_pConsole);

}


void CGameInstance::Free()
{
	__super::Free();
}
