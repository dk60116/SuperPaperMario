#pragma once

#include"Monster.h"

BEGIN(Client)

class CGoomba final : public CMonster
{
public:
	//왼쪽을 보고 있을 때 기준 왼쪽이 오른쪽에 의해 가려짐
	enum GoombaBodyParts { Foot_Left, Body, Head, Foot_Right, Mouth, EyeBrush_Left, EyeBrush_Right, BodyPart_Count };
	enum GoombaStates { Idle, Turn_Left, Turn_Right, Damaged, Detecte, State_Count };

public:
	typedef struct GoombaPartDesc
	{
		GoombaBodyParts ePartType;     // 파트 타입 (enum)
		_wstring  wstrPartName;       // 파트 이름 (TEXT 매크로 쓸 거면 std::wstring)
		_float3   vOffset;            // 파트 오프셋 좌표
	}GOOMBA_PARTDESC;

	typedef struct tagGoombaDesc : public CModularCreature::MODULAR_DESC
	{
		vector<GOOMBA_PARTDESC> vecPartsDesc;
	}GOOMBA_DESC;


private:
	CGoomba(LPDIRECT3DDEVICE9 pGraphic_Device);
	CGoomba(const CGoomba& Prototype);
	virtual ~CGoomba() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg = nullptr) override;
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	const _uint Get_Hp() const;
	virtual void On_Collision_Enter(CGameObject* pOther, const _float3& vPush) override;
	virtual void Get_Damaged(const _uint damage) override;
	virtual void On_Collision_Enter(CCollider* pOther);
public:

private:
	//CBoxCollider* m_pColliderCom = { nullptr };

	//_float m_fFlatformTime = { 0.2f };
	//_bool m_IsJumpFlatform = { false };

private:
	HRESULT Ready_Components(GOOMBA_DESC* eGoombaDesc);
	//void Play_JumpFlatform();
	void RotateY90();
	void PlayAnimation(const _wstring& AnimationName)
	{
		m_pAnimator->ChangeAnimation(AnimationName);
		m_pAnimator->Play(false);
	};
	virtual void Destroy();
private:
	_float3 m_vMoveDir = _float3(0.f, 0.f, 0.f), m_vPrevDirection = _float3(0.f, 0.f, 0.f);

	_float m_fTurnSpeed = 7.f;
	_float m_fJumpPower = 4.5f;

	map<_int, _bool> m_mStateMap = {};
	map<_int, _bool> m_mPrevStateMap = {};

	_bool m_bRotY = false;

	_float m_fTime = {};
	_float m_fTurnTime = {};
	_bool m_bLeft = { false };
	//굼바는 카메라 변환이 발행된 뒤 일정 시간 뒤에 하게 하면 되지 않을까?
	LEVEL m_eLevel = { LEVEL::LEVEL_END };

	_bool m_IsChanged = { false };
	//애니메이션 연결용 변수모음
public:
	static CGoomba* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};
END