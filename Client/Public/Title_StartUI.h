#pragma once
#include "UIObject.h"

class CTitle_StartUI : public CUIObject
{
public:
	typedef struct tagTileUIDesc : public BASE_DESC
	{
		_float3 vNDC; // 각 Nㅇㅊ 좌표가 달라아햡니다.
	}TITLE_UI_DESC;
private:
	explicit CTitle_StartUI(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CTitle_StartUI(const CTitle_StartUI& Prototype);
	virtual ~CTitle_StartUI() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;


public:
	void Set_On_RenderState();
	void Reset_RenderState();

private:
	CTitleShader* m_pShader = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	_float m_fCurTime = { 0.f };
	_float m_fDeadTime = { 0.f };
	_float m_fAnimationAcc = { 0.f }; // 애니메이션 진행률

	_float3 m_vNDC = {};

private:
	HRESULT Ready_Components();
	HRESULT Initialize_Components(TITLE_UI_DESC* pDesc);

public:
	static CTitle_StartUI* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

