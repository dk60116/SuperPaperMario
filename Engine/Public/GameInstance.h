#pragma once
#include "Prototype_Manager.h"
#include "InputManager.h"
#include "Effect_Manager.h"
#include "Collider.h"

BEGIN(Engine)

class ENGINE_DLL CGameInstance : public CBase
{
	DECLARE_SINGLETON(CGameInstance)

private:
	explicit CGameInstance();
	virtual ~CGameInstance() = default;

#pragma region Engine
public:
	HRESULT Initialize_Engine(const ENGINE_DESC& EngineDesc, LPDIRECT3DDEVICE9* ppOut);
	void Update_Engine(_float fTimeDelta);
	// 현재 레벨의 자원 제거
	HRESULT Clear_Resources(_uint iCurrentLevelID);
	const _float Get_GlobalTime();
	void Change_Space();
	const _bool Is2D() const;


public:
	CInputManager* Get_Input() { return m_pInput_Manager; }

public:
	void Render_Begin(D3DXCOLOR Color);
	HRESULT Draw();
	void Render_End(HWND hWnd = 0);
#pragma endregion

#pragma region LEVEL_MANAGER
public:
	// Level 교체.
	HRESULT Open_Level(_uint iLevelID, class CLevel* pNewLevel);
	const _uint Get_CurrentLevelID() const;
#pragma endregion


#pragma region PROTOTYPE_MANAGER
public:
	// ProtoType 사용 부분 추가
	HRESULT Add_Prototype(_uint iPrototpyeLevelIndex, const _wstring& strProtoTypeTag, class CBase* pGameObject);
	// 원형 프로토타입 탐색 후 복사 제공.
	class CBase* Clone_Prototype(PROTOTYPE ePrototype, _uint iPrototpyeLevelIndex, const _wstring& strProtoTypeTag, void* pArg = nullptr);
#pragma endregion

#pragma region OBJECT_MANAGER
public:
	// Layer 에 GameObject 추가
	HRESULT Add_GameObject_ToLayer(_uint iLayerLevelIndex, const _wstring& strLayerTag, _uint iPrototypeLevelIndex, const _wstring& strPrototypeTag, void* pArg = nullptr);
	class CLayer* Get_Layer(_uint iLevelIndex, const _wstring& strLayerTag);
	class CComponent* Find_Component(_uint iLayerLevelIndex, const _wstring& strLayerTag, const _wstring& strComponentTag, _uint iIndex = 0);
	class CGameObject* Get_GameObject(_uint iLevelIndex, const _wstring& strLayerTag, _uint iIndex = 0);
#pragma endregion

#pragma region RENDERER
public:
	// Rendering 객체 추가 함수.
	HRESULT Add_RenderGroup(RENDERGROUP eRenderGroup, class CGameObject* pRenderObject);
#pragma endregion

#pragma region COLLIDER_MANAGER
	HRESULT Add_ColliderGroup(_uint iCurrentLevelID, CGameObject::OBJECTTYPE eColliderGroup, CCollider::COLLIDER_INFO eColliderInfo);
	HRESULT Remove_Collider(_uint iCurrentLevelID, CGameObject::OBJECTTYPE eColliderGroup, CCollider* pCollider);
	void Collect_AllHit_Group_By_Ray(vector<CCollider*>& ourHits, CGameObject::OBJECTTYPE eObjectType, const Ray& ray, _float fMaxDistance);
#pragma endregion



#pragma region TIME_MANAGER
public:
	_float	Get_TimeDelta(const _wstring& strTimerTag);
	HRESULT	Add_Timer(const _wstring& strTimerTag);
	void	Compute_TimeDelta(const _wstring& strTimerTag);
#pragma endregion


#pragma region SOUND_MANAGER
public:
	void PlayEffectSound(const TCHAR* pSoundKey, CHANNELID eID, float fVolume);
	void StopAndPlayEffectSound(const TCHAR* pSoundKey, CHANNELID eID, float fVolume);
	void PlayBGM(const TCHAR* pSoundKey, float fVolume);
	void StopSound(CHANNELID eID);
	void StopAll();
	void SetChannelVolume(CHANNELID eID, float fVolume);
	CHANNELID RandomChannel(CHANNELID eMinID, CHANNELID eMaxID);
#pragma endregion


#pragma region PICKING
	bool isPicked(const _float3& boxMin, const _float3& boxMax, _uint& face);
	CGameObject* isPicked(CGameObject::OBJECTTYPE _type, PxVec3& dir);
#pragma endregion

#pragma region PHYSX_MANAGER
	PxRigidActor* Create_RigidActor(PxTransform* _transform, PxGeometry* _geometry, PxActorTypeFlags _actorTypeFlags = PxActorTypeFlag::eRIGID_DYNAMIC, PxMaterial* _material = nullptr, void* _userData = nullptr);
	PxRigidActor* Create_triggerActor(PxTransform* _transform, PxGeometry* _geometry, PxActorTypeFlags _actorTypeFlags = PxActorTypeFlag::eRIGID_DYNAMIC, PxMaterial* _material = nullptr, void* _userData = nullptr);
	PxController* Create_Controller(PxControllerDesc& desc, void* userData = nullptr);
	HRESULT Add_ActorToScene(PxActor* pActor);
	HRESULT Remove_ActorFromScene(PxActor* pActor);
	void Add_Collision(CGameObject* pLeft, CGameObject* pRight);
	CGameObject* PickGameObjectUnderCursor(CGameObject::OBJECTTYPE type, const _float3& ray_origin_, const _float3& ray_dir_, PxVec3& dir, _float fMaxDistance = 1000.f);

#pragma endregion

#pragma region EVENTBUS
	void Subscribe(_uint iLevelIndex, const _wstring& EventName, CBase* pObject, function<void(void*)>Callback);
	void Publish(_uint iLevelIndex, const _wstring& EventName, void* EventData = nullptr);
	void UnSubscribe(_uint iLevelIndex, const _wstring& EventName, CBase* pObject);

#pragma endregion

#pragma region EFFECT_MANAGER
	HRESULT Add_EffectObject(const _wstring& EffectName, _uint iPrototypeLevelIndex,
		const _wstring& strPrototypeTag, void* pArg);
	void PlayEffects(const _wstring& EffectName, const _float3 vPos);
	void Remove_ActiveEffects(const _wstring& EffectName);
#pragma endregion

#pragma region HELP FUNCTION
	_float Rand_Normal();
	_float Rand(_float fMin, _float fMax);
#pragma endregion



private:
	CInputManager* m_pInput_Manager = { nullptr };
	class CGraphic_Device* m_pGraphic_Device = { nullptr };
	class CLevel_Manager* m_pLevel_Manager = { nullptr };
	class CObject_Manager* m_pObject_Manager = { nullptr };
	class CPrototype_Manager* m_pPrototype_Manager = { nullptr };
	class CRenderer* m_pRenderer = { nullptr };
	class CTimer_Manager* m_pTimer_Manager = { nullptr };
	class CConsole* m_pConsole = { nullptr };
	class CPicking* m_pPicking = { nullptr };
	class CSoundMgr* m_pSound_Manager = { nullptr };
	class CPhysX_Manager* m_pPhysX_Manager = { nullptr };
	class CEventBus* m_pEventBus = { nullptr };
	class CEffect_Manager* m_pEffect_Manager = { nullptr };
	class CCollider_Manager* m_pCollider_Manager = { nullptr };
	_float m_fTimeDelta = { };

	_bool m_Is2D = { true };

public:
	void Release_Engine();
	virtual void Free() override;
};

END


