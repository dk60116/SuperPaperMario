#pragma once
#include "VIBuffer.h"

BEGIN(Engine)
class ENGINE_DLL CVIBuffer_Fade final : public CVIBuffer
{
private:
	explicit CVIBuffer_Fade(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CVIBuffer_Fade(const CVIBuffer_Fade& Prototype);
	virtual ~CVIBuffer_Fade() = default;

public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.

public:
	void Set_FadeAlpha(_float fFadeAlpha) { m_fFadeAlpha = fFadeAlpha; }
	void Update_VertexColor();
private:
	_float m_fFadeAlpha = 0.f; // 페이드 알파값
public:
	static CVIBuffer_Fade* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CComponent* Clone(void* pArg) override;
	virtual void Free() override;

};

END
