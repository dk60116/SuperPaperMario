#pragma once
#include "Component.h"

BEGIN(Engine)
class ENGINE_DLL CTexture final : public CComponent
{
private:
	explicit CTexture(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CTexture(const CTexture& Prototype);
	virtual ~CTexture() = default;

public:
	virtual HRESULT Initialize_Prototype(TEXTURE eType, const _tchar* pTextuprePilePath, _uint iNumTextures); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.
	HRESULT Bind_Texture(_uint iTextureIndex = 0);

private:
	_uint m_iNumTextures = {};
	vector<IDirect3DBaseTexture9*> m_Textures = {};

public:
	static CTexture* Create(LPDIRECT3DDEVICE9 pGraphic_Device, TEXTURE eType, const _tchar* tTextuprePilePath, _uint iNumTextures);
	virtual CComponent* Clone(void* pArg) override;
	virtual void Free() override;

};

END

