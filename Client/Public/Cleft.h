#pragma once
#include"Monster.h"
BEGIN(Client)

class CCleft final : public CMonster
{
public:
	enum CleftParts { Foot_Right, Body, Foot_Left, Eye_Right, Eye_Left, Hide,BodyPart_Count };

	typedef struct tagCLeftPartDesc
	{
		CleftParts ePartType;     // 파트 타입 (enum)
		_wstring  wstrPartName;       // 파트 이름 (TEXT 매크로 쓸 거면 std::wstring)
		_float3   vOffset;            // 파트 오프셋 좌표
	}CLEFT_PARTDESC;

	typedef struct tagCLeftDesc : public CModularCreature::MODULAR_DESC
	{
		vector<CLEFT_PARTDESC> vecPartsDesc;
	}CLEFT_DESC;


private:
	CCleft(LPDIRECT3DDEVICE9 pGraphic_Device);
	CCleft(const CCleft& Prototype);
	virtual ~CCleft() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg = nullptr) override;
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

	void RotateY90();
public:
	virtual void Get_Damaged(const _uint damage) override;
	virtual void On_Collision_Enter(CGameObject* pOther, const _float3& vPush);
	_wstring Get_PlayAniName() { return m_pAnimator->Get_PlayingAnimationName(); }

	virtual void On_Collision_Enter(CCollider* pOther);
public:
	static CCleft* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
	virtual void Destroy() override;

private:
	_float m_fCameraAngle = {};
	_bool m_bRotY = false;
	CTransform* m_pPlayerTransform = { nullptr };
	_float3 m_vPlayerPos = {};
	
private:
	HRESULT Ready_Components(CLEFT_DESC* eLeftDesc);
protected:
	//virtual HRESULT Ready_Components() override;
};

END