#pragma once

class CLogoUi_Group : public CUIObject
{
private:
	explicit CLogoUi_Group(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CLogoUi_Group(const CLogoUi_Group& Prototype);
	virtual ~CLogoUi_Group() = default;
public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	HRESULT Ready_Components();
	HRESULT Initialize_Components();
private:
	CLogoUi* m_pBackground = { nullptr };
	CLogoUi* m_pCupa = { nullptr };
	CLogoUi* m_plogo = { nullptr };
	CLogoUi* m_pMario = { nullptr };
	CLogoUi* m_pPeach = { nullptr };
	CLogoUi* m_pbutton = { nullptr };
	// CLogoUi* m_pTitle = { nullptr };


public:
	static CLogoUi_Group* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

