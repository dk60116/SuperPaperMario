#pragma once
#include"Shader_Wave.h"
class CEffect_flushing : public CEffectObject
{
private:
	CEffect_flushing(LPDIRECT3DDEVICE9 pGraphic_Device);
	CEffect_flushing(const CEffect_flushing& Prototype);
	virtual ~CEffect_flushing() = default;

public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);
	virtual HRESULT Render();


	virtual void Reset_Effects(const _float3 vPos);

public:
	HRESULT Ready_Components(void* pArg);
private:
	CShader_Wave* m_pShader = { nullptr };
	CScreenToTexture* m_pSTT = { nullptr };
	_float m_fTotalTimeDelta = {};
	_float m_fRadian = {};
	_float3 m_vStartPos = {};
	IDirect3DTexture9* m_pTexture = { nullptr };

public:
	static CEffect_flushing* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	CEffectObject* Clone(void* pArg) override;
	virtual void Free() override;
};

