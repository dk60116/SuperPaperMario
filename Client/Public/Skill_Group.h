#pragma once
class CSkill_Group : public CUIObject
{
public:
	struct SKILL_GROUP_DESC : public BASE_DESC
	{
	};
	struct Event_DESC
	{
		_float fNextGage = { 0.f }; // 다음 게이지
	};
private:
	explicit CSkill_Group(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CSkill_Group(const CSkill_Group& Prototype);
	virtual ~CSkill_Group() = default;
public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;


	void Set_NextGate(void* pArg);
private:
	HRESULT Ready_Components(void* pArg);
	HRESULT Initialize_Components();
private:
	CSkill_Bar_Ui* m_pSkillBarUi = { nullptr };
	array<CSkill_Ui*, 10> m_arr_skill;
	_float m_fGage = { 10.f };
	_float m_fNextGage = { 10.f };
public:
	static CSkill_Group* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

