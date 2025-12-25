#pragma once
#include"Monster.h"
BEGIN(Client)
class CKoopaShell final : public CMonster
{
public:
	enum KoopaShellStates { Idle, Turn_Left, Turn_Right, State_Count };

	typedef struct tagKoopaDesc : public CModularCreature::MODULAR_DESC
	{
		_bool IsOrtho = true;
		_uint iLevel;
	}KOOPASHELL_DESC;

private:
	CKoopaShell(LPDIRECT3DDEVICE9 pGraphic_Device);
	CKoopaShell(const CKoopaShell& Prototype);
	virtual ~CKoopaShell() = default;

public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);
	virtual HRESULT Render();


public:
	virtual void On_Collision_Enter(CGameObject* pOther, const _float3& vPush) override;
	virtual void On_Collision_Enter(CGameObject* pOther); // 일반 객체
	virtual void On_Collision_Enter(CCollider* pOther) override;
private:
	void Object_OverlapEnter(const _float3& pOtherVec3);
	void Shell_Stop();
public:
	_bool IsTurn() { return m_bIsTurn; }
private:
	HRESULT Ready_Components(KOOPASHELL_DESC* eKoopaShellDesc);

private:
	class CCamera* m_pCam = { nullptr };
	_bool m_bIsTurn = { false };
	_float3 m_vDir = {};
	_bool m_bisOrtho = { false };
	_float m_fCoolDown = {};
	LEVEL m_eLevel = { LEVEL::LEVEL_END };
	CCamera::CameraType m_eMyMode = { CCamera::CameraType::OTHORGRAPHIC };
public:
	virtual void Destroy() override;
	static CKoopaShell* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg);
	virtual void Free() override;
};

END