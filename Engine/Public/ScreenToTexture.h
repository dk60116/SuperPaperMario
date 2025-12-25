#pragma once

#include "Component.h"

BEGIN(Engine)

class ENGINE_DLL CScreenToTexture final : public CComponent
{
public:
	typedef struct tagScreenToTextureDescription
	{
		HWND hWnd;
	}SCREENTOTEXTURE_DESC;

protected:
	explicit CScreenToTexture(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CScreenToTexture(const CScreenToTexture& Prototype);
	virtual ~CScreenToTexture() = default;

public:
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.

public:
	IDirect3DTexture9* ScreenCapture(const _uint posX, const _uint posY, const _uint sizeX, _uint sizeY);

protected:
	HWND m_hWnd = nullptr;
	_uint m_iPosX = (_uint)0, m_iPosY = (_uint)0;
	_uint m_iSizeX = (_uint)0, m_iSizeY = (_uint)0;

public:
	static CScreenToTexture* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CComponent* Clone(void* pArg);
	virtual void Free() override;
};

END

