#pragma once
class CSkill_Ui : public CUIObject
{
public:
	struct SKILL_DESC : public BASE_DESC
	{
		int index = 0; // 스킬 UI 인덱스
		_float2 pos = { 0.f, 0.f }; // 스킬 UI 위치
	};
private:
	// 감소 순서 NORMAL -> DECREASE -> NONE  증가 순서 NONE -> NORMAL
	enum class SKILL_STATE
	{
		NORMAL,
		DECREASE,
		NONE
	};
private:
	CSkill_Ui(LPDIRECT3DDEVICE9 pGraphic_Device);
	CSkill_Ui(const CSkill_Ui& Prototype);
	virtual ~CSkill_Ui() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

	void Set_Hide()
	{
		sum_time = 0.f;
	}
	void Set_Show()
	{
		m_fDynamic_SizeX = m_fDynamic_SizeY = 25.f;
		sum_time = duration;
	}
	_float getSmoothValue(_float fTimeDelta);

private:
	CVIBuffer_ColorRect* m_pVIBufferCom = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };

	_float m_fFadeAlpha = { 1.f };
	int m_index = { 0 };
	SKILL_STATE m_eSkillState = SKILL_STATE::NORMAL; // 스킬 UI 상태

	float m_fDynamic_SizeX = 25.f; // 스킬 UI X 크기
	float m_fDynamic_SizeY = 25.f; // 스킬 UI Y 크기
	float duration = 1.0f;
	float sum_time = 1.0f;
private:
	HRESULT Ready_Components();
	HRESULT Initialize_Components();

public:
	static CSkill_Ui* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

