CTitleShader::CTitleShader(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CShader(pGraphic_Device)
{
}

CTitleShader::CTitleShader(const CTitleShader& Prototype)
	: CShader(Prototype)
{
}

HRESULT CTitleShader::Initialize_Prototype(const _tchar* pShaderFilePath)
{
	if (FAILED(__super::Initialize_Prototype(pShaderFilePath)))
		return E_FAIL;

	return S_OK;
}

HRESULT CTitleShader::Initialize(void* pArg)
{
	return S_OK;
}

void CTitleShader::Bind_Shader(void* pArg)
{
	TITLE_SHADER_INFO* pDesc = static_cast<TITLE_SHADER_INFO*>(pArg);

	m_pVSConstantTable->SetMatrix(m_pGraphic_Device, "g_WorldMatrix", &pDesc->WorldMatrix);
	m_pVSConstantTable->SetMatrix(m_pGraphic_Device, "g_ViewMatrix", &pDesc->ViewMatrix);
	m_pVSConstantTable->SetMatrix(m_pGraphic_Device, "g_ProjMatrix", &pDesc->ProjMatrix);

	m_pVSConstantTable->SetFloat(m_pGraphic_Device, "g_fTimeAcc", pDesc->fTimeAcc);
	m_pVSConstantTable->SetFloat(m_pGraphic_Device, "g_fSpread", pDesc->fSpread);
	m_pVSConstantTable->SetFloat(m_pGraphic_Device, "g_fDuration", pDesc->fDuration);

	m_pPSConstantTable->SetFloat(m_pGraphic_Device, "g_fTimeAcc", pDesc->fTimeAcc);
	m_pPSConstantTable->SetFloat(m_pGraphic_Device, "g_fSpread", pDesc->fSpread);
	m_pPSConstantTable->SetFloat(m_pGraphic_Device, "g_fDuration", pDesc->fDuration);

	
	__super::Bind_Shader();
}

CTitleShader* CTitleShader::Create(LPDIRECT3DDEVICE9 pGraphic_Device, const _tchar* pShaderFilePath)
{
	CTitleShader* pInstance = new CTitleShader(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype(pShaderFilePath))) {
		MSG_BOX(TEXT("Failed to Create : CTitleShader"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

CComponent* CTitleShader::Clone(void* pArg)
{
	CTitleShader* pInstance = new CTitleShader(*this);
	if (FAILED(pInstance->Initialize(pArg))) {
		MSG_BOX(TEXT("Failed to Cloned : CTitleShader"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

void CTitleShader::Free()
{
	__super::Free();
}
