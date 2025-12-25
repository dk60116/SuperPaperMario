#pragma once
#include "EffectObject.h"
/* 게임오브젝트들의 부모가 되는 클래스 */

BEGIN(Engine)

class CBlockBrokenEffect final : public CEffectObject
{
public:
	typedef struct tagBlockEffectInfo : public CEffectObject::EFFECT_INFO {
		LEVEL eLevel;
		_float3 vScale;
	}BLOCK_INFO;

private:
	explicit CBlockBrokenEffect(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CBlockBrokenEffect(const CBlockBrokenEffect& Prototype);
	virtual ~CBlockBrokenEffect() = default;

public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);
	virtual HRESULT Render();

public:
	virtual void Reset_Effects(const _float3 vPos);
	void Rotate();
	void Init();

private:
	HRESULT Ready_Components(BLOCK_INFO* pDesc);


private:
	// 움직임
	_bool m_bRotated = { false };
	_bool m_bEffectStart = { false };

	// 속도
	_float3 m_vVelocity = {};
	_float m_fGravity = -9.8f;
	_float m_fRotationSpeed = 0.f; // 회전 속도.

	// 시간
	_float m_fLifeTime = { 2.f };
	_float3 m_vCurScale = {}; // scale 0.05 보다 작아지면 제거

public:
	static CBlockBrokenEffect* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END

