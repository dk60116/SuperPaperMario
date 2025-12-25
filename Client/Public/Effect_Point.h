#pragma once
#include "Shader_Point.h"

class CEffect_Point : public CEffectObject
{
public:
	typedef struct tagStarInfo :public CEffectObject::EFFECT_INFO{
		LEVEL eLevel;
	}STAR_INFO;
private:
	CEffect_Point(LPDIRECT3DDEVICE9 pGraphic_Device);
	CEffect_Point(const CEffect_Point& Prototype);
	virtual ~CEffect_Point() = default;

public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);
	virtual HRESULT Render();


	virtual void Reset_Effects(const _float3 vPos);

	/*void SetUp_RenderState();
	void ReSet_RenderState();*/
public:
	HRESULT Ready_Components(void* pArg);


private:
	CShader_Point* m_pShader = { nullptr };

	LEVEL m_eLevel = { LEVEL::LEVEL_STATIC };
	_float m_fLiveTime = {};
	_bool m_IsHalf = { false };
	_float m_fTimeDelta = {};
	_float m_fTotalTimeDelta = {};
	_float m_fRadian = {};
	_float3 m_vStartPos = {};

	CTransform* m_pTransformCom2 = { nullptr };
	_bool m_SecondFontOn = { false };
	_bool m_SecondSet = { false };

	CTransform* m_pTransformCom3 = { nullptr };
	_bool m_ThirdFontOn = { false };
	_bool m_ThirdSet = { false };

	_uint TextureID = {};

	_float3 m_vTargetPos[3] = {};
	CCamera* m_pCam = { nullptr };

	_float3 m_vTargetProjPos = {};
	_bool m_IsPlus = { false };

	_float m_fGenerateTime = { 0.4f };
public:
	static CEffect_Point* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	CEffectObject* Clone(void* pArg) override;
	virtual void Free() override;
};

