#include "VIBuffer_Grid.h"

CVIBuffer_Grid::CVIBuffer_Grid(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CVIBuffer{ pGraphic_Device }
{
}

CVIBuffer_Grid::CVIBuffer_Grid(const CVIBuffer_Grid& Prototype)
	: CVIBuffer(Prototype)
{
}

HRESULT CVIBuffer_Grid::Initialize_Prototype(_uint iNumX, _uint iNumY)
{
	m_iNumX = iNumX;
	m_iNumY = iNumY;

	// 정점 선언.
	m_iNumVertices = (iNumX + 1) * (iNumY + 1);
	m_iVertexStrides = sizeof(VTXPOSTEX);
	m_iFVF = D3DFVF_XYZ | D3DFVF_TEX1;
	m_ePrimitiveType = D3DPT_TRIANGLELIST;
	m_iNumPrimitive = iNumX * iNumY * 2;

	m_iNumIndices = m_iNumPrimitive * 3;
	m_iIndexStride = sizeof(_ushort);
	m_eIndexFormat = D3DFMT_INDEX16;

	if (FAILED(m_pGraphic_Device->CreateVertexBuffer(m_iNumVertices * m_iVertexStrides
		, 0, m_iFVF, D3DPOOL_MANAGED, &m_pVB, nullptr)))
		return E_FAIL;

	_float fSizeX = 1.0f;
	_float fSizeY = 1.0f;

	VTXPOSTEX* pVertices = nullptr;
	m_pVB->Lock(0, 0, reinterpret_cast<void**>(&pVertices), 0);

	for (_uint y = 0; y <= iNumY; ++y)
	{
		for (_uint x = 0; x <= iNumX; ++x)
		{
			int idx = y * (iNumX + 1) + x;

			pVertices[idx].vPosition = {
				(x / (float)iNumX - 0.5f) * fSizeX,
				(0.5f - y / (float)iNumY) * fSizeY,
				0.f
			};
			pVertices[idx].vTexcoord = {
				x / (float)iNumX,
				y / (float)iNumY
			};
		}
	}

	m_pVB->Unlock();

	if (FAILED(m_pGraphic_Device->CreateIndexBuffer(
		m_iNumIndices * m_iIndexStride, 0, m_eIndexFormat, D3DPOOL_MANAGED, &m_pIB, nullptr)))
		return E_FAIL;

	_ushort* pIndices = nullptr;
	m_pIB->Lock(0, 0, reinterpret_cast<void**>(&pIndices), 0);

	_uint idx = 0;
	for (_uint y = 0; y < iNumY; ++y)
	{
		for (_uint x = 0; x < iNumX; ++x)
		{
			int iLT = y * (iNumX + 1) + x;
			int iRT = iLT + 1;
			int iLB = (y + 1) * (iNumX + 1) + x;
			int iRB = iLB + 1;

			pIndices[idx++] = iLT;
			pIndices[idx++] = iLB;
			pIndices[idx++] = iRB;

			pIndices[idx++] = iLT;
			pIndices[idx++] = iRB;
			pIndices[idx++] = iRT;
		}
	}

	m_pIB->Unlock();

	return S_OK;
}


HRESULT CVIBuffer_Grid::Initialize(void* pArg)
{
	return S_OK;
}

CVIBuffer_Grid* CVIBuffer_Grid::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CVIBuffer_Grid* pInstance = new CVIBuffer_Grid(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype(10, 10)))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CVIBuffer_Grid"));
	}
	return pInstance;
}

CComponent* CVIBuffer_Grid::Clone(void* pArg)
{
	CVIBuffer_Grid* pInstance = new CVIBuffer_Grid(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CVIBuffer_Grid"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CVIBuffer_Grid::Free()
{
	__super::Free();
}
