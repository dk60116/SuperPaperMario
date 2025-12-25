#pragma once

#include"Shader.h"

BEGIN(Client)
class CShader_Wave final : public CShader
{
public:
	typedef struct ShaderWaveInfo : public CShader::SHADER_INFO {
		_float  fTotalTimeDelta;
		_float2 vCenterPos;
		_float  fPower;
		IDirect3DTexture9* pTexture;
		_float fRadian;
		_float fDeadTime;
	}SHADER_WAVE_INFO;

private:
	CShader_Wave(LPDIRECT3DDEVICE9 pGraphic_Device);
	CShader_Wave(const CShader_Wave& Prototype);

public:
	virtual HRESULT Initialize_Prototype(const _tchar* pShaderFilePath); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.

	void Bind_Shader(void* pArg);
public:
	static CShader_Wave* Create(LPDIRECT3DDEVICE9 pGraphic_Device, const _tchar* pShaderFilePath);
	virtual CComponent* Clone(void* pArg);
	virtual void Free() override;


};
END