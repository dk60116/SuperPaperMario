#pragma once
#include "Base.h"

/* 기존레벨과 새로운 레벨을 교체해준다. */
/* 현재 할당되어있는 레벨의 갱신과 렌더링을 담당한다. */

/* 오브젝트 매니져 + 자원 매니져 => 레벨별로 구분해서 보관한다. */
/* 레벨 교체 시에 기존 레벨을 파괴하거나 기존 레벨에서 쓰기위해서 준비해놨던 자원들을 정리한다. */

/* 할당된 레벨을 보관한다. */

BEGIN(Engine)
class CCollider_Manager final : public CBase
{
public:
	typedef struct tagCollisonInfo
	{
		class CCollider* pColliderA;
		class CCollider* pColliderB;
		_float3 vPush;
		_bool IsCollision;
	}COLLISION_INFO;

private:
	explicit CCollider_Manager();
	virtual ~CCollider_Manager() = default;


public:
	HRESULT Initialize(_uint iNumLevels);

#pragma region 게임 인스턴스에 제공할 함수.
public:
	HRESULT Remove_Collider(_uint iCurrentLevelID, CGameObject::OBJECTTYPE eColliderGroup, class CCollider* pCollider);
	HRESULT Add_ColliderGroup(_uint iCurrentLevelID, CGameObject::OBJECTTYPE eColliderGroup, CCollider::COLLIDER_INFO eColliderInfo);
	void Priority_Update(); // 콜라이더 Owner가 Get_Dead면 list에서 제거
	void Update();	// 충돌 판정,
	void Late_Update();
	void Clear(_uint iNumLevels);

	COLLIDERSPACE Get_ColliderSpace();
	void Change_ColliderSpace();


public:
	// 닿았는지 체크할 콜라이더, ray, maxDistance
	_bool Check_Collision_Ray(class CCollider* pCollider, const Ray& ray, _float fMaxDistance);
	void Collect_AllHit_Group_By_Ray(vector<CCollider*>& ourHits, CGameObject::OBJECTTYPE eObjectType, const Ray& ray, _float fMaxDistance);
	//_bool Check_FirstHit_Group_By_Ray(CGameObject::OBJECTTYPE eObjectType, const Ray& ray, _float fMaxDistance);

#pragma endregion

private:
	COLLIDERSPACE m_eColliderSpace = {};
	_uint m_iNumLevels = {};
	_uint m_iCurrentLevelID = {};
	class CGameInstance* m_pGameInstance = { nullptr };
	typedef list<CCollider::COLLIDER_INFO> COLLIDERTYPES;
	COLLIDERTYPES** m_ColliderObjects = {};

public:
	static CCollider_Manager* Create(_uint iNumLevels);
	virtual void Free() override;


private:
	_bool Check_Collision(CCollider::COLLIDER_INFO eLeft, CCollider::COLLIDER_INFO eRight);
	void Check_Collision_Group(COLLIDERTYPES& eLeft, COLLIDERTYPES& eRight);
	void Check_Collision_Group_Mine(CGameObject::OBJECTTYPE eObjectType); // 자기 자신과 충돌 하고 싶은 경우
	_bool Possible_Collision(CCollider* pLeft, CCollider* pRight);
	

};

END

