#pragma once

#include "Shader.h"

/*
* hlsl 파일에 전달해줄 쉐이더 .
*/
BEGIN(Client)
class CTitleShader final : public CShader
{
public:
	typedef struct tagTitleShaderInfo : public CShader::SHADER_INFO {
		_float fTimeAcc;		 // 애니메이션 진행률..
		_float fSpread = 1.0f;       // 전체 퍼짐 딜레이 범위
		_float fDuration = 1.0f;     // 전체 애니메이션 지속 시간

		_float2 vNDC = { 0.f, 0.f}; // 이 객체의 NDC 위치 (좌하단 기준)
		_float2 vDir = { 1.f, 1.f};// 날아가는 방향 기준 벡터 (↗ 방향)
	}TITLE_SHADER_INFO;

private:
	CTitleShader(LPDIRECT3DDEVICE9 pGraphic_Device);
	CTitleShader(const CTitleShader& Prototype);

public:
	virtual HRESULT Initialize_Prototype(const _tchar* pShaderFilePath); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.

	void Bind_Shader(void* pArg);
public:
	static CTitleShader* Create(LPDIRECT3DDEVICE9 pGraphic_Device, const _tchar* pShaderFilePath);
	virtual CComponent* Clone(void* pArg);
	virtual void Free() override;


};
END