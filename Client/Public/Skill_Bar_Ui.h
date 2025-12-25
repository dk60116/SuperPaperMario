#pragma once

class CSkill_Bar_Ui : public CUIObject
{
public:
	struct SKILLBAR_DESC : public BASE_DESC
	{
		_float2 pos = { 0.f, 0.f }; // 스킬 UI 위치
	};

private:
	CSkill_Bar_Ui(LPDIRECT3DDEVICE9 pGraphic_Device);
	CSkill_Bar_Ui(const CSkill_Bar_Ui& Prototype);
	virtual ~CSkill_Bar_Ui() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CVIBuffer_ColorRect* m_pVIBufferCom = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };

	_float m_fFadeAlpha = { 1.f };
private:
	HRESULT Ready_Components();
	HRESULT Initialize_Components();

public:
	static CSkill_Bar_Ui* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};
