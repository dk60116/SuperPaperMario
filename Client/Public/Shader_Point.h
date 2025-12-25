#pragma once

#include"Shader.h"

BEGIN(Client)
class CShader_Point final : public CShader
{
public:
	typedef struct ShaderPointInfo : public CShader::SHADER_INFO {
		_float fTimeDelta;
		_float fTotalTimeDelta;
		_float3 vTargetStopWorldPos;
		_float3 vTargetWorldPos;
		_float3 vCenterPos;
		_float fRadian;
	}SHADER_POINT_INFO;

private:
	CShader_Point(LPDIRECT3DDEVICE9 pGraphic_Device);
	CShader_Point(const CShader_Point& Prototype);

public:
	virtual HRESULT Initialize_Prototype(const _tchar* pShaderFilePath); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.

	void Bind_Shader(void* pArg);
public:
	static CShader_Point* Create(LPDIRECT3DDEVICE9 pGraphic_Device, const _tchar* pShaderFilePath);
	virtual CComponent* Clone(void* pArg);
	virtual void Free() override;


};
END