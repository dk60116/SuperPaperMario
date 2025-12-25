#pragma once
#include "Base.h"

BEGIN(Engine)
class CRenderer final : public CBase
{
private:
	explicit CRenderer(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual ~CRenderer() = default;

public:
	// 외부에 제공할 함수 Game Instance에서 제공할 예정

	// list에 타입별로 추가.
	HRESULT Add_RenderGroup(RENDERGROUP eRenderGroup, class CGameObject* pGameObject);
	HRESULT Draw();

private:
	LPDIRECT3DDEVICE9 m_pGraphic_Device = { nullptr };
	// Rendering 객체들을 타입별로 보관
	list<class CGameObject*> m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_END)];

private:
	// 렌더 그룹별로 그릴 함수들을 지정
	HRESULT Render_Priority();
	HRESULT Render_BackGround();
	HRESULT Render_NonBlend();
	HRESULT Render_Blend();
	HRESULT Render_LateBlend();
	HRESULT Render_RealLateBlend();
	HRESULT Render_UI();
	HRESULT Render_Fade();
	HRESULT Render_Title();

public:
	static CRenderer* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual void Free() override;
};
END
