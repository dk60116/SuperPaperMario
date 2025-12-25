#pragma once
#include "Component.h"

BEGIN(Engine)
class ENGINE_DLL CVIBuffer abstract : public CComponent
{
protected:
	explicit CVIBuffer(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CVIBuffer(const CVIBuffer& Prototype);
	virtual ~CVIBuffer() = default;

public:
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg) override ; // 일반 객체 초기화.
	virtual HRESULT Bind_Buffers();
	virtual HRESULT Render();
	

protected:
	LPDIRECT3DVERTEXBUFFER9 m_pVB = { nullptr };
	LPDIRECT3DINDEXBUFFER9  m_pIB = { nullptr };

	_uint m_iNumVertices = {};
	_uint m_iVertexStrides = {};
	_uint m_iFVF = {};
	D3DPRIMITIVETYPE m_ePrimitiveType = {};
	_uint m_iNumPrimitive = {};

	// Index Buffer
	_uint m_iNumIndices = {};
	_uint m_iIndexStride = {};
	D3DFORMAT m_eIndexFormat = {};


public:
	virtual CComponent* Clone(void* pArg) PURE;
	virtual void Free() override;
};

END

