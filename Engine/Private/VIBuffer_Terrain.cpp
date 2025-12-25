#include "VIBuffer_Terrain.h"

CVIBuffer_Terrain::CVIBuffer_Terrain(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CVIBuffer{ pGraphic_Device }
{
}

CVIBuffer_Terrain::CVIBuffer_Terrain(const CVIBuffer_Terrain& Prototype)
	: CVIBuffer(Prototype)
	, m_iNumVerticesX { Prototype.m_iNumVerticesX }
	, m_iNumVerticesZ { Prototype.m_iNumVerticesZ }
{

}

HRESULT CVIBuffer_Terrain::Initialize_Prototype(_uint iNumVerticesX, _uint iNumVerticesZ)
{
	// 전체 정점 정의
 	m_iNumVerticesX = iNumVerticesX;
	m_iNumVerticesZ = iNumVerticesZ;

	// 정점 선언.
	m_iNumVertices = m_iNumVerticesX * m_iNumVerticesZ;
	m_iVertexStrides = sizeof(VTXPOSTEX);
	m_iFVF = D3DFVF_XYZ | D3DFVF_TEX1;
	m_ePrimitiveType = D3DPT_TRIANGLELIST;
	m_iNumPrimitive = (m_iNumVerticesX - 1) * (m_iNumVerticesZ - 1) * 2;

	// 인덱스 정의
	m_iNumIndices = m_iNumPrimitive * 3;
	m_iIndexStride = 4;
	m_eIndexFormat = D3DFMT_INDEX32;

#pragma region VERTEX BUFFER
	if (FAILED(m_pGraphic_Device->CreateVertexBuffer(m_iNumVertices * m_iVertexStrides
		, 0, m_iFVF, D3DPOOL_MANAGED, &m_pVB, nullptr)))
		return E_FAIL;

	VTXPOSTEX* pVertices = nullptr;
	m_pVB->Lock(0, 0, reinterpret_cast<void**>(&pVertices), 0);

	for (_uint i = 0; i < m_iNumVerticesX; i++)
	{
		for (_uint j = 0; j < m_iNumVerticesZ; j++)
		{
			_uint iIndex = i * m_iNumVerticesX + j;

			pVertices[iIndex].vPosition = _float3(static_cast<_float>(j), 0.f, static_cast<_float>(i));
			pVertices[iIndex].vTexcoord = _float2(j / (m_iNumVerticesX - 1.f) * 50.f, i / (m_iNumVerticesZ - 1.f) * 50.f);
		}
	}

	m_pVB->Unlock();
#pragma endregion

#pragma region INDEX BUFFER
	if (FAILED(m_pGraphic_Device->CreateIndexBuffer(
		m_iNumIndices * m_iIndexStride, 0, m_eIndexFormat, D3DPOOL_MANAGED, &m_pIB, nullptr)))
		return E_FAIL;

	_uint* pIndices = nullptr;
	m_pIB->Lock(0, 0, reinterpret_cast<void**>(&pIndices), 0);

	_uint iNumIndexCounts = { 0 };

	for (_uint i = 0; i < m_iNumVerticesX - 1; i++)
	{
		for (_uint j = 0; j < m_iNumVerticesZ - 1; j++)
		{
			_uint iIndex = i * m_iNumVerticesX + j;
			_uint iIndices[4] = {
				iIndex + m_iNumVerticesX,
				iIndex + m_iNumVerticesX + 1,
				iIndex + 1,
				iIndex
			};

			pIndices[iNumIndexCounts++] = iIndices[0];
			pIndices[iNumIndexCounts++] = iIndices[1];
			pIndices[iNumIndexCounts++] = iIndices[2];

			pIndices[iNumIndexCounts++] = iIndices[0];
			pIndices[iNumIndexCounts++] = iIndices[2];
			pIndices[iNumIndexCounts++] = iIndices[3];
		}
	}

	m_pIB->Unlock();

#pragma endregion


	return S_OK;
}

HRESULT CVIBuffer_Terrain::Initialize_Prototype(const _tchar* pHeightMapFilePath)
{
	BITMAPFILEHEADER			fh{};
	BITMAPINFOHEADER			ih{};


	_ulong		dwByte = {};
	HANDLE		hFile = CreateFile(pHeightMapFilePath, GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

	ReadFile(hFile, &fh, sizeof fh, &dwByte, nullptr);
	ReadFile(hFile, &ih, sizeof ih, &dwByte, nullptr);

	m_iNumVerticesX = ih.biWidth;
	m_iNumVerticesZ = ih.biHeight;

	_uint* pPixels = new _uint[m_iNumVerticesX * m_iNumVerticesZ];
	ZeroMemory(pPixels, sizeof(_uint) * m_iNumVerticesX * m_iNumVerticesZ);

	ReadFile(hFile, pPixels, sizeof(_uint) * m_iNumVerticesX * m_iNumVerticesZ, &dwByte, nullptr);
	CloseHandle(hFile);



	// 정점 선언.
	m_iNumVertices = m_iNumVerticesX * m_iNumVerticesZ;
	m_iVertexStrides = sizeof(VTXPOSTEX);
	m_iFVF = D3DFVF_XYZ | D3DFVF_TEX1;
	m_ePrimitiveType = D3DPT_TRIANGLELIST;
	m_iNumPrimitive = (m_iNumVerticesX - 1) * (m_iNumVerticesZ - 1) * 2;

	// 인덱스 정의
	m_iNumIndices = m_iNumPrimitive * 3;
	m_iIndexStride = 4;
	m_eIndexFormat = D3DFMT_INDEX32;



#pragma region VERTEX BUFFER
	if (FAILED(m_pGraphic_Device->CreateVertexBuffer(m_iNumVertices * m_iVertexStrides
		, 0, m_iFVF, D3DPOOL_MANAGED, &m_pVB, nullptr)))
		return E_FAIL;

	VTXPOSTEX* pVertices = nullptr;
	m_pVB->Lock(0, 0, reinterpret_cast<void**>(&pVertices), 0);

	for (_uint i = 0; i < m_iNumVerticesX; i++)
	{
		for (_uint j = 0; j < m_iNumVerticesZ; j++)
		{
			_uint iIndex = i * m_iNumVerticesX + j;

			pVertices[iIndex].vPosition = _float3(static_cast<_float>(j), (pPixels[iIndex] & 0x000000ff) / 10.0f, static_cast<_float>(i));
			pVertices[iIndex].vTexcoord = _float2(static_cast<_float>(j) / (m_iNumVerticesX - 1.f) * 50.f, static_cast<_float>(i) / (m_iNumVerticesZ - 1.f) * 50.f);
		}
	}

	m_pVB->Unlock();
	delete pPixels;
	pPixels = nullptr;
#pragma endregion

#pragma region INDEX BUFFER
	if (FAILED(m_pGraphic_Device->CreateIndexBuffer(
		m_iNumIndices * m_iIndexStride, 0, m_eIndexFormat, D3DPOOL_MANAGED, &m_pIB, nullptr)))
		return E_FAIL;

	_uint* pIndices = nullptr;
	m_pIB->Lock(0, 0, reinterpret_cast<void**>(&pIndices), 0);

	_uint iNumIndexCounts = { 0 };

	for (_uint i = 0; i < m_iNumVerticesX - 1; i++)
	{
		for (_uint j = 0; j < m_iNumVerticesZ - 1; j++)
		{
			_uint iIndex = i * m_iNumVerticesX + j;
			_uint iIndices[4] = {
				iIndex + m_iNumVerticesX,
				iIndex + m_iNumVerticesX + 1,
				iIndex + 1,
				iIndex
			};

			pIndices[iNumIndexCounts++] = iIndices[0];
			pIndices[iNumIndexCounts++] = iIndices[1];
			pIndices[iNumIndexCounts++] = iIndices[2];

			pIndices[iNumIndexCounts++] = iIndices[0];
			pIndices[iNumIndexCounts++] = iIndices[2];
			pIndices[iNumIndexCounts++] = iIndices[3];
		}
	}

	m_pIB->Unlock();

#pragma endregion
	return S_OK;
}

HRESULT CVIBuffer_Terrain::Initialize(void* pArg)
{
	return S_OK;
}

CVIBuffer_Terrain* CVIBuffer_Terrain::Create(LPDIRECT3DDEVICE9 pGraphic_Device, _uint iNumVerticesX, _uint iNumVerticesZ)
{
	CVIBuffer_Terrain* pInstance = new CVIBuffer_Terrain(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype(iNumVerticesX, iNumVerticesZ)))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CVIBuffer_Terrain"));
	}
	return pInstance;
}

CVIBuffer_Terrain* CVIBuffer_Terrain::Create(LPDIRECT3DDEVICE9 pGraphic_Device, const _tchar* pHeightMapFilePath)
{
	CVIBuffer_Terrain* pInstance = new CVIBuffer_Terrain(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype(pHeightMapFilePath)))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CVIBuffer_Terrain"));
	}
	return pInstance;
}

CComponent* CVIBuffer_Terrain::Clone(void* pArg)
{
	CVIBuffer_Terrain* pInstance = new CVIBuffer_Terrain(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CVIBuffer_Terrain"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CVIBuffer_Terrain::Free()
{
	__super::Free();
}
