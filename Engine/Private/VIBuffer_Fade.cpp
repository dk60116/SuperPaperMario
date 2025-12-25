#include "VIBuffer_Fade.h"

CVIBuffer_Fade::CVIBuffer_Fade(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CVIBuffer{ pGraphic_Device }
{
}

CVIBuffer_Fade::CVIBuffer_Fade(const CVIBuffer_Fade& Prototype)
	: CVIBuffer(Prototype)
{
}

HRESULT CVIBuffer_Fade::Initialize_Prototype()
{
	// 정점 선언.
	m_iNumVertices = 4;
	m_iVertexStrides = sizeof(tagVertex);
	m_iFVF = D3DFVF_XYZRHW | D3DFVF_DIFFUSE;
	m_ePrimitiveType = D3DPT_TRIANGLELIST;
	m_iNumPrimitive = 2;

	m_iNumIndices = 6;
	m_iIndexStride = 2;
	m_eIndexFormat = D3DFMT_INDEX16;

	if (FAILED(m_pGraphic_Device->CreateVertexBuffer(m_iNumVertices * m_iVertexStrides
		, 0, m_iFVF, D3DPOOL_MANAGED, &m_pVB, nullptr)))
		return E_FAIL;

	tagVertex* pVertices = nullptr;
	m_pVB->Lock(0, 0, reinterpret_cast<void**>(&pVertices), 0);

	pVertices[0].vPosition = _float4{ 0.f, 0.f, 0.f, 1.f };
	pVertices[0].vColor = D3DCOLOR_ARGB((int)(m_fFadeAlpha * 255), 0, 0, 0);

	pVertices[1].vPosition = _float4{ 1280.f, 0.f, 0.f, 1.f };
	pVertices[1].vColor = D3DCOLOR_ARGB((int)(m_fFadeAlpha * 255), 0, 0, 0);

	pVertices[2].vPosition = _float4{ 1280.f, 720.f, 0.f, 1.f };
	pVertices[2].vColor = D3DCOLOR_ARGB((int)(m_fFadeAlpha * 255), 0, 0, 0);

	pVertices[3].vPosition = _float4{ 0.f, 720.f, 0.f, 1.f };
	pVertices[3].vColor = D3DCOLOR_ARGB((int)(m_fFadeAlpha * 255), 0, 0, 0);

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

HRESULT CVIBuffer_Fade::Initialize(void* pArg)
{
	return S_OK;
}

void CVIBuffer_Fade::Update_VertexColor()
{
	tagVertex* pVertices = nullptr;
	if (FAILED(m_pVB->Lock(0, 0, reinterpret_cast<void**>(&pVertices), 0)))
		return;

	DWORD fadeColor = D3DCOLOR_ARGB((int)(m_fFadeAlpha * 255), 0, 0, 0);

	for (int i = 0; i < 4; ++i)
		pVertices[i].vColor = fadeColor;

	m_pVB->Unlock();
}

CVIBuffer_Fade* CVIBuffer_Fade::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CVIBuffer_Fade* pInstance = new CVIBuffer_Fade(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CVIBuffer_Fade"));
	}
	return pInstance;
}

CComponent* CVIBuffer_Fade::Clone(void* pArg)
{
	CVIBuffer_Fade* pInstance = new CVIBuffer_Fade(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CVIBuffer_Fade"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CVIBuffer_Fade::Free()
{
	__super::Free();
}
