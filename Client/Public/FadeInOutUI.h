#pragma once
#include "UIObject.h"

class CFadeInOutUI : public CUIObject
{
public:
	typedef struct tagFadeUi : public BASE_DESC
	{

	}FADE_DESC;
private:
	explicit CFadeInOutUI(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CFadeInOutUI(const CFadeInOutUI& Prototype);
	virtual ~CFadeInOutUI() = default;
public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
private:
	CVIBuffer_Fade* m_pVIBufferCom = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };

	_float m_fFadeAlpha = { 1.f }; // 페이드 알파 값
	_float m_fTargetAlpha = { 1.f }; // 목표 알파 값 (0: 완전히 투명, 1: 완전히 불투명)
public:
	void Set_Dark();
	void Set_Light();
private:
	HRESULT Ready_Components();
	HRESULT Initialize_Components();
	//void SetFadeIn(bool bFadeIn);
	//void SetFadeOut(bool bFadeOut);
	//void SetFadeDuration(float fDuration);
	//void SetFadeColor(const D3DCOLOR& color);
public:
	static CFadeInOutUI* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

