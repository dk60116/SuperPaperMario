#pragma once

#include"Monster.h"


BEGIN(Client)

class CKoopa final : public CMonster
{
public:
	enum KoopaBodyParts { Foot_Right, Arm_Right, Wing_Right, Body, Neck, Chin, Head, Foot_Left, Arm_Left, Wing_Left, BodyPart_Count };
	enum KoopaStates { Idle, Turn_Left, Turn_Right, Fly, Detecte, Shell, State_Count };

public:
	typedef struct KoopaPartDesc
	{
		KoopaBodyParts ePartType;     
		_wstring  wstrPartName;       
		_float3   vOffset;            
	}KOOPA_PARTDESC;

	typedef struct tagKoopaDesc : public CModularCreature::MODULAR_DESC
	{
		vector<KOOPA_PARTDESC> vecPartsDesc;
		_bool isWinged = false;
	}KOOPA_DESC;


private:
	CKoopa(LPDIRECT3DDEVICE9 pGraphic_Device);
	CKoopa(const CKoopa& Prototype);
	virtual ~CKoopa() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg = nullptr) override;
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	const _uint Get_Hp() const;
	virtual void On_Collision_Enter(CCollider* pOther) override;

private:
	_uint m_iHp = {};

	_float m_fFlatformTime = { 0.2f };
	_bool m_IsJumpFlatform = { false };

private:
	HRESULT Ready_Components(KOOPA_DESC* eKoopaDesc);
	virtual void Destroy();
	void RotateY90();
	void PlayAnimation(const _wstring& AnimationName, _float fTimeDelta)
	{
		m_pAnimator->ChangeAnimation(AnimationName);
		m_pAnimator->Play(fTimeDelta);
	};
private:
	_float3 m_vMoveDir = _float3(0.f, 0.f, 0.f), m_vPrevDirection = _float3(0.f, 0.f, 0.f);

	_float m_fTimeDelta = 0.f;
	_float m_fTurnSpeed = 7.f;
	_float m_fJumpPower = 4.5f;

	map<_int, _bool> m_mStateMap = {};
	map<_int, _bool> m_mPrevStateMap = {};

	_bool m_bRotY = false;

	_float m_fTime = {};
	_float m_fTurnTime = {};
	_bool m_bLeft = { false };
	CCamera::CameraType Type = { CCamera::CameraType::OTHORGRAPHIC };


	_float3 m_fSize = {};
public:
	static CKoopa* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END