#pragma once
#include "VIBuffer.h"

BEGIN(Engine)
class ENGINE_DLL CVIBuffer_Grid final : public CVIBuffer
{
private:
	explicit CVIBuffer_Grid(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CVIBuffer_Grid(const CVIBuffer_Grid& Prototype);
	virtual ~CVIBuffer_Grid() = default;

public:
	virtual HRESULT Initialize_Prototype(_uint iNumX = 10, _uint iNumY = 10); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.


private:
	_uint m_iNumX = {};
	_uint m_iNumY = {};

public:
	static CVIBuffer_Grid* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CComponent* Clone(void* pArg) override;
	virtual void Free() override;
};

END

