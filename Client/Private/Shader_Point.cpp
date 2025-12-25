#include "Shader_Point.h"

CShader_Point::CShader_Point(LPDIRECT3DDEVICE9 pGraphic_Device)
	:CShader(pGraphic_Device)
{
}

CShader_Point::CShader_Point(const CShader_Point& Prototype)
	:CShader(Prototype)
{
}

HRESULT CShader_Point::Initialize_Prototype(const _tchar* pShaderFilePath)
{
	if (FAILED(__super::Initialize_Prototype(pShaderFilePath)))
		return E_FAIL;

	return S_OK;
}

HRESULT CShader_Point::Initialize(void* pArg)
{
	return S_OK;
}

void CShader_Point::Bind_Shader(void* pArg)
{
	SHADER_POINT_INFO* pDesc = static_cast<SHADER_POINT_INFO*>(pArg);
	
	m_pVSConstantTable->SetMatrix(m_pGraphic_Device, "g_WorldMatrix", &pDesc->WorldMatrix);
	m_pVSConstantTable->SetMatrix(m_pGraphic_Device, "g_ViewMatrix", &pDesc->ViewMatrix);
	m_pVSConstantTable->SetMatrix(m_pGraphic_Device, "g_ProjMatrix", &pDesc->ProjMatrix);
	m_pVSConstantTable->SetVector(m_pGraphic_Device, "g_TargetStopWorldPos", reinterpret_cast<_float4*> (&pDesc->vTargetStopWorldPos));
	m_pVSConstantTable->SetVector(m_pGraphic_Device, "g_TargetWorldPos", reinterpret_cast<_float4*> (&pDesc->vTargetWorldPos));
	m_pVSConstantTable->SetVector(m_pGraphic_Device, "g_CenterPos", reinterpret_cast<_float4*>(&pDesc->vCenterPos));
	m_pVSConstantTable->SetFloat(m_pGraphic_Device, "g_Radian", pDesc->fRadian);
	m_pVSConstantTable->SetFloat(m_pGraphic_Device, "g_fTimeDelta", pDesc->fTimeDelta);
	m_pVSConstantTable->SetFloat(m_pGraphic_Device, "g_fTotalTimeDelta", pDesc->fTotalTimeDelta);
	
	m_pPSConstantTable->SetFloat(m_pGraphic_Device, "g_fTimeDelta", pDesc->fTimeDelta);
	m_pPSConstantTable->SetFloat(m_pGraphic_Device, "g_fTotalTimeDelta", pDesc->fTotalTimeDelta);
	
	__super::Bind_Shader();
}

CShader_Point* CShader_Point::Create(LPDIRECT3DDEVICE9 pGraphic_Device, const _tchar* pShaderFilePath)
{
	CShader_Point* pInstance = new CShader_Point(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype(pShaderFilePath))) {
		MSG_BOX(TEXT("Failed to Create : PointShader"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

CComponent* CShader_Point::Clone(void* pArg)
{
	CShader_Point* pInstance = new CShader_Point(*this);
	if (FAILED(pInstance->Initialize(pArg))) {
		MSG_BOX(TEXT("Failed to Cloned : PointShader"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

void CShader_Point::Free()
{
	__super::Free();
}
