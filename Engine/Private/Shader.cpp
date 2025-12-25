#include "Shader.h"

CShader::CShader(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CComponent{ pGraphic_Device }
{

}

CShader::CShader(const CShader& Prototype)
	: CComponent(Prototype)
	, m_pVSConstantTable(Prototype.m_pVSConstantTable)
	, m_pPSConstantTable(Prototype.m_pPSConstantTable)
	, m_pVertexShader(Prototype.m_pVertexShader)
	, m_pPixelShader(Prototype.m_pPixelShader)
{
	Safe_AddRef(m_pVSConstantTable);
	Safe_AddRef(m_pPSConstantTable);
	Safe_AddRef(m_pVertexShader);
	Safe_AddRef(m_pPixelShader);
}

HRESULT CShader::Initialize_Prototype(const _tchar* pShaderFilePath)
{
	LPD3DXBUFFER pVSCode = nullptr;
	LPD3DXBUFFER pPSCode = nullptr;
	LPD3DXBUFFER pError = nullptr;
	HRESULT hr{};
	
	hr = D3DXCompileShaderFromFile(pShaderFilePath, nullptr, nullptr, "VS_MAIN", "vs_2_0", 0, &pVSCode, &pError, &m_pVSConstantTable);
	if (FAILED(hr)) {
		if (pError)
		{
			MessageBoxA(nullptr, (char*)pError->GetBufferPointer(), "Shader Compile Error", MB_OK);
		}
		return E_FAIL;
	}

	// Shader Code로 Vertex Shader 생성
	m_pGraphic_Device->CreateVertexShader(reinterpret_cast<DWORD*>(pVSCode->GetBufferPointer()), &m_pVertexShader);

	hr = D3DXCompileShaderFromFile(pShaderFilePath, nullptr, nullptr, "PS_MAIN", "ps_2_0", 0, &pVSCode, &pError, &m_pPSConstantTable);

	if (FAILED(hr)) {
		if (pError)
		{
			MessageBoxA(nullptr, (char*)pError->GetBufferPointer(), "Shader Compile Error", MB_OK);
		}
		return E_FAIL;
	}
	
	// Shader Code로 Pixel Shader 생성.
	m_pGraphic_Device->CreatePixelShader(reinterpret_cast<DWORD*>(pVSCode->GetBufferPointer()), &m_pPixelShader);

	Safe_Release(pVSCode);
	Safe_Release(pPSCode);
	
	return S_OK;
}

HRESULT CShader::Initialize(void* pArg)
{
	return S_OK;
}

HRESULT CShader::Bind_Shader()
{
	m_pGraphic_Device->SetVertexShader(m_pVertexShader);
	m_pGraphic_Device->SetPixelShader(m_pPixelShader);
	return S_OK;
}

HRESULT CShader::Reset_Shader()
{
	m_pGraphic_Device->SetVertexShader(nullptr);
	m_pGraphic_Device->SetPixelShader(nullptr);
	return S_OK;
}

void CShader::Free()
{
	__super::Free();
		
	Safe_Release(m_pVSConstantTable);
	Safe_Release(m_pPSConstantTable);
	Safe_Release(m_pVertexShader);
	Safe_Release(m_pPixelShader);
}
