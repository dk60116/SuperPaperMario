#pragma once
#include "Component.h"

BEGIN(Engine)
class ENGINE_DLL CShader abstract : public CComponent
{
public:
	typedef struct ShaderInfo {
		_float4x4 WorldMatrix;
		_float4x4 ViewMatrix;
		_float4x4 ProjMatrix;
	}SHADER_INFO;

protected:
	explicit CShader(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CShader(const CShader& Prototype);
	virtual ~CShader() = default;

public:
	virtual HRESULT Initialize_Prototype(const _tchar* pShaderFilePath); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	HRESULT Bind_Shader();
	HRESULT Reset_Shader();

protected:
	LPD3DXCONSTANTTABLE		m_pVSConstantTable	= { nullptr };
	LPD3DXCONSTANTTABLE		m_pPSConstantTable	= { nullptr };
	IDirect3DVertexShader9* m_pVertexShader		= { nullptr };
	IDirect3DPixelShader9*	m_pPixelShader		= { nullptr };
		
public:

	virtual CComponent* Clone(void* pArg) PURE;
	virtual void Free() override;
};

END

