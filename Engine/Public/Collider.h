#pragma once
#include "Component.h"
#include "CollisionUtils.h"

BEGIN(Engine)
class ENGINE_DLL CCollider abstract : public CComponent
{
public:
	enum class SHAPE { BOX, SPHERE, SHAPE_END };
	enum class STATUS { NONE, ENTER, STAY, EXIT, STATUS_END };

public:
	typedef struct tagColliderInfo
	{
		CCollider* pCollider; // Collider
		STATUS eStatus; // 상태
	}COLLIDER_INFO;

	typedef struct tagColliderDesc
	{
		_wstring name = L"";
		class CGameObject* pGameObject;
		class CTransform* pOwnerTransform;
		_float3 vScale; // Collider 크기 조정.
		_bool	bIsTrigger;
		SHAPE	eColliderShape;
		_uint   iLevel;
		PxU32	collisonMask;
	}COLLIIDER_DESC;

public:

protected:
	explicit CCollider(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CCollider(const CCollider& Prototype);
	virtual ~CCollider() = default;


#pragma region Get_Set
public:
	CCollider::SHAPE Get_ColliderShape();
	_bool IsTrigger();
	_float3 Get_Min() const;
	_float3 Get_Max() const;
	_float3 Get_Center() const;
	class CGameObject* Get_Owner() const;
	void Set_Position(const _float3 vPos);
	const _float3 Get_Position() const;
	const _float3 Get_Scale() const;
	PxU32 Get_CollisionMask() const;

	void Release_CollisionMask(PxU32 eCollisionMask);
	void Add_CollisionMask(PxU32 eCollisionMask);

	const _bool Is_Enable() const;
	void Set_Enable(_bool bEnable);

#pragma endregion
public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.
	virtual HRESULT Render(); // 콜라이더 렌더링.
	virtual HRESULT Update(); // 오너와 동기화
	virtual HRESULT Late_Update();
	virtual HRESULT Priority_Update();


public:
	// 다른 Collider와 부딪혔는지 확인합니다. => Collider의 타입에 따라 다릅니다.
	virtual _bool Check_Collision(CCollider* pCollider) PURE;
	virtual _bool Check_Collision_Box(class CBoxCollider* pBox) PURE;
	virtual _bool Check_Collision_Sphere() PURE;
	virtual _bool Check_Collision_Ray(const Ray& ray, _float fMaxDistance) PURE;

public:
	HRESULT Erase_Collider(CCollider* pOtherCollider);
	HRESULT Find_Collider(CCollider* pOther);
	void Add_Collider(CCollider* pOther);

public:
	const _wstring Get_Name() const;
	virtual void move(_float3 vDist);


protected:
	_wstring m_strName = L"";
	// 복사 생성자 때 넣어주는 것이 아니라 Initialize(pArg) 시점에 넣어준다.
	class CTransform* m_pOwnerTransformCom = { nullptr };
	class CTransform* m_pTransformCom = { nullptr };
	class CVIBuffer* m_pVIBufferCom = { nullptr };
	class CGameObject* m_pOwner = { nullptr }; // 상호 참조 방지. => AddRef를 하지 않습니다.
	SHAPE m_eColliderShape = {};
	_bool m_IsTrigger = {};     // 문 같은거. => Overlap 객체.
	_bool m_IsEnable = { true };

	list<COLLIDER_INFO> m_ColliderInfos = {};
	PxU32 m_CollisionMask = { };

	// 이전 프레임에 곂친 상태를 만들어주어야함.
private:
	HRESULT Ready_Static_Components(void* pArg);


public:
	virtual void Free() override;
};
END

