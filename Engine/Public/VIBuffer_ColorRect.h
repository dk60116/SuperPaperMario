#pragma once

#include "VIBuffer.h"

BEGIN(Engine)

class ENGINE_DLL CVIBuffer_ColorRect :
    public CVIBuffer
{
private:
	explicit CVIBuffer_ColorRect(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CVIBuffer_ColorRect(const CVIBuffer_ColorRect& Prototype);
	virtual ~CVIBuffer_ColorRect() = default;

public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.

public:
	void Set_VertexColor(const D3DCOLOR color);

public:
	static CVIBuffer_ColorRect* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CComponent* Clone(void* pArg) override;
	virtual void Free() override;

private:
	HRESULT Create_DeepCopyBuffers(const CVIBuffer_ColorRect& Prototype);
};

END

