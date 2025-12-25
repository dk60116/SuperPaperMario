#include "VIBuffer.h"

CVIBuffer::CVIBuffer(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CComponent{ pGraphic_Device }
{

}

CVIBuffer::CVIBuffer(const CVIBuffer& Prototype)
	: CComponent(Prototype)
	, m_pVB{ Prototype.m_pVB }
	, m_iNumVertices { Prototype.m_iNumVertices }
	, m_iVertexStrides { Prototype.m_iVertexStrides }
	, m_iFVF { Prototype.m_iFVF }
	, m_ePrimitiveType { Prototype.m_ePrimitiveType }
	, m_iNumPrimitive{ Prototype.m_iNumPrimitive }
	, m_pIB { Prototype.m_pIB}
	, m_iNumIndices { Prototype.m_iNumIndices }
	, m_iIndexStride { Prototype.m_iIndexStride }
	, m_eIndexFormat { Prototype.m_eIndexFormat }
{
	Safe_AddRef(m_pVB);
	Safe_AddRef(m_pIB);
}

HRESULT CVIBuffer::Initialize_Prototype()
{
	

	return S_OK;
}

HRESULT CVIBuffer::Initialize(void* pArg)
{
	return S_OK;
}

HRESULT CVIBuffer::Bind_Buffers()
{
	m_pGraphic_Device->SetStreamSource(0, m_pVB, 0, m_iVertexStrides);
	m_pGraphic_Device->SetIndices(m_pIB);
	m_pGraphic_Device->SetFVF(m_iFVF);
	return S_OK;
}


HRESULT CVIBuffer::Render()
{
	//m_pGraphic_Device->DrawPrimitive(m_ePrimitiveType, 0, m_iNumPrimitive);
	m_pGraphic_Device->DrawIndexedPrimitive(m_ePrimitiveType, 0, 0, m_iNumIndices, 0, m_iNumPrimitive);
	

	return S_OK;
}

void CVIBuffer::Free()
{
	__super::Free();
	Safe_Release(m_pVB);
	Safe_Release(m_pIB);
}
