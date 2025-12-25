#pragma once
#include "Base.h"

BEGIN(Engine)
class CGraphic_Device : public CBase
{
private:
	explicit CGraphic_Device();
	virtual~CGraphic_Device() = default;

public:
	HRESULT Ready_GraphicDevice(HWND hWnd, WINMODE eMode, const int iSizeX, const int iSizeY, LPDIRECT3DDEVICE9* ppOut);
	void Render_Begin(D3DXCOLOR Color);
	void Render_End(HWND hWnd);

private:
	void Set_Parameters(D3DPRESENT_PARAMETERS& d3dpp, HWND hWnd, WINMODE eMode, const int iSizeX, const int iSizeY);


private:
	LPDIRECT3D9 m_pSDK = { nullptr };
	LPDIRECT3DDEVICE9 m_pGraphicDev = { nullptr };
	LPD3DXSPRITE m_pSprite = { nullptr };

public:
	static CGraphic_Device* Create(HWND hWnd, WINMODE eWinMode, const int iSizeX, const int iSizeY, LPDIRECT3DDEVICE9* ppOut);
	virtual void Free() override;

};
END

