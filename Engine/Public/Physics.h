#pragma once

#include "Component.h"
#include "Engine_Defines.h"

BEGIN(Engine)

class ENGINE_DLL CPhysics final : public CComponent
{
public:
	typedef struct tagPhysicsDesc
	{
		class CTransform* pTransform;
		class PxController* pCollider;
		class CCollider* pCollider2D;
		_uint iLevel;
		_bool useGravity = true;
	}PYHSICS_DESC;

protected:
	explicit CPhysics(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CPhysics(const CPhysics& Prototype);
	virtual ~CPhysics() = default;

public:
	static CPhysics* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CComponent* Clone(void* pArg) override;
	virtual void Free() override;

#pragma endregion
public:
	virtual HRESULT Initialize_Prototype();
	virtual HRESULT Initialize(void* pArg);

#pragma region Get_Set
public:
	const _float3 Get_Velocity() const;
	const _bool Is_Ground() const;
	void Set_Ground(_bool IsGround);
	//void Set_Velocity(const _float3& vVelocity);
	const _bool Is_Collider() const;
	void Set_Collider(PxController* pCollider);

	const _float3 Get_Collider_Box();
	const _float3 Get_Min();
	const _float3 Get_Max();


#pragma endregion

public:
	void Update(const _float fTimeDelta);
	void Late_Update(const _float fTimeDelta);

public:
	void Change_Collider(PxController* collider);
	void Change_Collider(CCollider* collider);
	void Reset_Gravity();
	void Set_Position(const _float3 pos);
	void Translate(const _float3 dir);
	void Add_Force(const _float3 dirPower);

	void Set_UseGravity(const _bool value) { m_bUseGravity = value; }
	void Set_Velocity(const _float3 velocity);
	void Set_VelocityX(const _float value);
	void Set_VelocityY(const _float value);
	void Set_VelocityZ(const _float value);

	void Multyple_Velocity(const _float value);
	void Multyple_VelocityX(const _float value);
	void Multyple_VelocityY(const _float value);
	void Multyplet_VelocityZ(const _float value);

	_bool Check_PushVector(_float3 direction, const PxFilterData* filter = nullptr);

private:
	void Bind_Gravity(const _float fGScale, const _float fTimeDelta);

private:
	class CTransform* m_pTransform = nullptr;
	class PxController* m_pCollider = nullptr;
	class CCollider* m_pCollider2D = nullptr;
	_bool m_bUseGravity = true, m_bIsGround = false;
	_float m_fGravityAcceleration = 0.f;
	_float3 m_vVeclocity = _float3(0.f, 0.f, 0.f);
};

END

