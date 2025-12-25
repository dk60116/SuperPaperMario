#include "Shader_Wave.h"

CShader_Wave::CShader_Wave(LPDIRECT3DDEVICE9 pGraphic_Device)
	:CShader(pGraphic_Device)
{
}

CShader_Wave::CShader_Wave(const CShader_Wave& Prototype)
	:CShader(Prototype)
{
}

HRESULT CShader_Wave::Initialize_Prototype(const _tchar* pShaderFilePath)
{
	if (FAILED(__super::Initialize_Prototype(pShaderFilePath)))
		return E_FAIL;

	return S_OK;
}

HRESULT CShader_Wave::Initialize(void* pArg)
{
	return S_OK;
}

void CShader_Wave::Bind_Shader(void* pArg)
{
	SHADER_WAVE_INFO* pDesc = static_cast<SHADER_WAVE_INFO*>(pArg);

	m_pVSConstantTable->SetFloat(m_pGraphic_Device, "g_fTotalTimeDelta", pDesc->fTotalTimeDelta);
	m_pVSConstantTable->SetFloat(m_pGraphic_Device, "g_Radian", pDesc->fRadian);
	m_pVSConstantTable->SetMatrix(m_pGraphic_Device, "g_WorldMatrix", &pDesc->WorldMatrix);
	m_pVSConstantTable->SetMatrix(m_pGraphic_Device, "g_ViewMatrix", &pDesc->ViewMatrix);
	m_pVSConstantTable->SetMatrix(m_pGraphic_Device, "g_ProjMatrix", &pDesc->ProjMatrix);
	m_pVSConstantTable->SetFloatArray(m_pGraphic_Device, "g_CenterPos", reinterpret_cast<_float*>(&pDesc->vCenterPos), 2);
	m_pVSConstantTable->SetFloat(m_pGraphic_Device, "g_fDeadTime", pDesc->fDeadTime);
	m_pPSConstantTable->SetFloat(m_pGraphic_Device, "g_fTotalTimeDelta", pDesc->fTotalTimeDelta);
	m_pPSConstantTable->SetFloatArray(m_pGraphic_Device, "g_CenterPos", reinterpret_cast<_float*>(&pDesc->vCenterPos), 2);
	__super::Bind_Shader();
}

CShader_Wave* CShader_Wave::Create(LPDIRECT3DDEVICE9 pGraphic_Device, const _tchar* pShaderFilePath)
{
	CShader_Wave* pInstance = new CShader_Wave(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype(pShaderFilePath))) {
		MSG_BOX(TEXT("Failed to Create : PointShader"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

CComponent* CShader_Wave::Clone(void* pArg)
{
	CShader_Wave* pInstance = new CShader_Wave(*this);
	if (FAILED(pInstance->Initialize(pArg))) {
		MSG_BOX(TEXT("Failed to Cloned : PointShader"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

void CShader_Wave::Free()
{
	__super::Free();
}
