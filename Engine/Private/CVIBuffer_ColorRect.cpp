#include "VIBuffer_ColorRect.h"

CVIBuffer_ColorRect::CVIBuffer_ColorRect(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CVIBuffer{ pGraphic_Device }
{
}

CVIBuffer_ColorRect::CVIBuffer_ColorRect(const CVIBuffer_ColorRect& Prototype)
	: CVIBuffer(Prototype)
{
}

HRESULT CVIBuffer_ColorRect::Initialize_Prototype()
{
	// 정점 선언.
	m_iNumVertices = 4;
	m_iVertexStrides = sizeof(VTXPOSCOLTEX);
	m_iFVF = D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1;
	m_ePrimitiveType = D3DPT_TRIANGLELIST;
	m_iNumPrimitive = 2;

	m_iNumIndices = 6;
	m_iIndexStride = 2;
	m_eIndexFormat = D3DFMT_INDEX16;

	if (FAILED(m_pGraphic_Device->CreateVertexBuffer(m_iNumVertices * m_iVertexStrides
		, 0, m_iFVF, D3DPOOL_MANAGED, &m_pVB, nullptr)))
		return E_FAIL;

	VTXPOSCOLTEX* pVertices = nullptr;
	m_pVB->Lock(0, 0, reinterpret_cast<void**>(&pVertices), 0);

	pVertices[0].vPosition = _float3{ -0.5f, 0.5f, 0.f };
	pVertices[0].dwColor = 0xFFFFFFFF;
	pVertices[0].vTexcoord = _float2{ 0.f, 0.f };

	pVertices[1].vPosition = _float3{ 0.5f, 0.5f, 0.f };
	pVertices[1].dwColor = 0xFFFFFFFF;
	pVertices[1].vTexcoord = _float2{ 1.f, 0.f };

	pVertices[2].vPosition = _float3{ 0.5f, -0.5f, 0.f };
	pVertices[2].dwColor = 0xFFFFFFFF;
	pVertices[2].vTexcoord = _float2{ 1.f, 1.f };

	pVertices[3].vPosition = _float3{ -0.5f, -0.5f, 0.f };
	pVertices[3].dwColor = 0xFFFFFFFF;
	pVertices[3].vTexcoord = _float2{ 0.f, 1.f };

	m_pVB->Unlock();

	if (FAILED(m_pGraphic_Device->CreateIndexBuffer(
		m_iNumIndices * m_iIndexStride, 0, m_eIndexFormat, D3DPOOL_MANAGED, &m_pIB, nullptr)))
		return E_FAIL;

	_ushort* pIndices = nullptr;
	m_pIB->Lock(0, 0, reinterpret_cast<void**>(&pIndices), 0);

	pIndices[0] = 0;
	pIndices[1] = 1;
	pIndices[2] = 2;

	pIndices[3] = 0;
	pIndices[4] = 2;
	pIndices[5] = 3;

	m_pIB->Unlock();


	return S_OK;
}

HRESULT CVIBuffer_ColorRect::Initialize(void* pArg)
{
	return S_OK;
}

void CVIBuffer_ColorRect::Set_VertexColor(const D3DCOLOR color)
{
	if (!m_pVB)
		return;

	VTXPOSCOLTEX* pVertices = nullptr;
	if (FAILED(m_pVB->Lock(0, 0, reinterpret_cast<void**>(&pVertices), 0)))
		return;

	for (int i = 0; i < 4; ++i)
		pVertices[i].dwColor = color;

	m_pVB->Unlock();
}

CVIBuffer_ColorRect* CVIBuffer_ColorRect::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CVIBuffer_ColorRect* pInstance = new CVIBuffer_ColorRect(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CVIBuffer_ColorRect"));
	}
	return pInstance;
}

CComponent* CVIBuffer_ColorRect::Clone(void* pArg)
{
	CVIBuffer_ColorRect* pInstance = new CVIBuffer_ColorRect(*this);

	// --- 깊은 복사: 새 VB/IB 만들기 ---
	if (FAILED(pInstance->Create_DeepCopyBuffers(*this)))
	{
		MSG_BOX(TEXT("Failed DeepCopy : CVIBuffer_ColorRect"));
		Safe_Release(pInstance);
		return nullptr;
	}
	// ----------------------------------

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Initialize : CVIBuffer_ColorRect"));
		Safe_Release(pInstance);
		return nullptr;
	}
	return pInstance;
}

void CVIBuffer_ColorRect::Free()
{
	__super::Free();
}

HRESULT CVIBuffer_ColorRect::Create_DeepCopyBuffers(const CVIBuffer_ColorRect& Prototype)
{
	if (FAILED(m_pGraphic_Device->CreateVertexBuffer(
		m_iNumVertices * m_iVertexStrides, 0, m_iFVF, D3DPOOL_MANAGED, &m_pVB, nullptr)))
		return E_FAIL;

	if (FAILED(m_pGraphic_Device->CreateIndexBuffer(
		m_iNumIndices * m_iIndexStride, 0, m_eIndexFormat, D3DPOOL_MANAGED, &m_pIB, nullptr)))
		return E_FAIL;

	if (Prototype.m_pVB && m_pVB)
	{
		BYTE* pSrc = nullptr; BYTE* pDst = nullptr;
		Prototype.m_pVB->Lock(0, 0, reinterpret_cast<void**>(&pSrc), D3DLOCK_READONLY);
		m_pVB->Lock(0, 0, reinterpret_cast<void**>(&pDst), 0);
		memcpy(pDst, pSrc, m_iNumVertices * m_iVertexStrides);
		Prototype.m_pVB->Unlock(); m_pVB->Unlock();
	}
	if (Prototype.m_pIB && m_pIB)
	{
		BYTE* pSrc = nullptr; BYTE* pDst = nullptr;
		Prototype.m_pIB->Lock(0, 0, reinterpret_cast<void**>(&pSrc), D3DLOCK_READONLY);
		m_pIB->Lock(0, 0, reinterpret_cast<void**>(&pDst), 0);
		memcpy(pDst, pSrc, m_iNumIndices * m_iIndexStride);
		Prototype.m_pIB->Unlock(); m_pIB->Unlock();
	}

	return S_OK;
}
