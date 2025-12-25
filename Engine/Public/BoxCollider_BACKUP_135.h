#pragma once
#include "Collider.h"

BEGIN(Engine)

class ENGINE_DLL CBoxCollider final : public CCollider
{
public:
	typedef struct tagBoxColliderDesc : CCollider::COLLIIDER_DESC
	{
		
	}BOXCOLLIIDER_DESC;
private:
	explicit CBoxCollider(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CBoxCollider(const CBoxCollider& Prototype);
	virtual ~CBoxCollider() = default;

public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.
	virtual HRESULT Render();

public:
	// 다른 Collider와 부딪혔는지 확인합니다. => Collider의 타입에 따라 다릅니다.
	virtual _bool Check_Collision(CCollider* pCollider) override;
	virtual _bool Check_Collision_Box(class CBoxCollider* pBoxCollider) override;
	virtual _bool Check_Collision_Ray(const Ray& ray, _float fMaxDistance) override;

public:
	virtual void Free() override;

public:
	static CBoxCollider* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CComponent* Clone(void* pArg) override;

<<<<<<< HEAD
	// CCollider을(를) 통해 상속됨
	_bool Check_Collision_Sphere() override;
=======
	

	

>>>>>>> dev
};
END

