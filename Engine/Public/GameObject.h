#pragma once
#include "Base.h"

/* 게임오브젝트들의 부모가 되는 클래스 */

BEGIN(Engine)

class ENGINE_DLL CGameObject abstract : public CBase
{
public:
	enum class OBJECTTYPE
	{
		OBJECT_PLAYER,
		OBJECT_MONSTER,
		OBJECT_MAP,
		OBJECT_EVENT_BLOCK,
		OBJECT_TRIGGER,
		OBJECT_UI,
		OBJECT_ITEM,
		OBJECT_END
	};
protected:
	explicit CGameObject(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CGameObject(const CGameObject& Prototype);
	virtual ~CGameObject() = default;

public:
	class CComponent* Get_Component(const _wstring& strComponentTag);
	const COLLISIONGROUP Get_CollisionGroup() const;
	const _bool Get_Dead() const;
	void Set_Dead(bool bDead = true);


public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);
	virtual HRESULT Render();

#pragma region PhysX


public:
#pragma region 2D
	virtual void On_Collision_Enter(class CCollider* pOther); // 일반 객체
	virtual void On_Collision_Stay(class CCollider* pOther);
	virtual void On_Collision_Exit(class CCollider* pOther);

	virtual void On_Overlap_Enter(class CCollider* pOther);
	virtual void On_Overlap_Stay(class CCollider* pOther);
	virtual void On_Overlap_Exit(class CCollider* pOther);

#pragma endregion

	

	virtual void On_Collision_Enter(CGameObject* pOther); // 일반 객체
	virtual void On_Collision_Stay(CGameObject* pOther);
	virtual void On_Collision_Exit(CGameObject* pOther);

	

	virtual void On_Overlap_Enter(CGameObject* pOther);
	virtual void On_Overlap_Stay(CGameObject* pOther);
	virtual void On_Overlap_Exit(CGameObject* pOther);
	

	virtual void On_Collision_Enter(CGameObject* pOther, const _float3& vPush); // 일반 객체
	virtual void On_Collision_Stay(CGameObject* pOther, const _float3& vPush);
	virtual void On_Collision_Exit(CGameObject* pOther, const _float3& vPush);
#pragma endregion

public:
	virtual void Destroy();

public:
	const _wstring Get_Name() const;
	// 사본 객체를 추가할 것.
	HRESULT Add_Component(_uint iPrototypeLevelIndex
		, const _wstring& strPrototypeTag
		, const _wstring& strComponentTag
		, class CComponent** ppOut, void* pArg = nullptr);

	public:
		_float Get_Depth() const {
			return m_fCamDistance;
		}
		OBJECTTYPE Get_ObjectType() const {
			return m_eObjectType;
		}
		_float Get_CamDistance();


protected:
	void Compute_CamDistance(class CTransform* pTransformCom);

protected:
	_wstring m_strName = L"";
	class CGameInstance* m_pGameInstance = { nullptr };
	LPDIRECT3DDEVICE9 m_pGraphic_Device = { nullptr };
	map<_wstring, class CComponent*> m_Components;

	COLLISIONGROUP m_eCollisionGroup = {};
	OBJECTTYPE m_eObjectType = OBJECTTYPE::OBJECT_END;

	_bool m_IsDead = { false };
	_float m_fCamDistance = {};
	_bool m_IsCloned = {};
	_uint m_iLevel = {};
	

public:
		virtual CGameObject* Clone(void* pArg) PURE;
		virtual void Free() override;
};

END

