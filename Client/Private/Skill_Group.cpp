#include "Skill_Group.h"

CSkill_Group::CSkill_Group(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CUIObject{ pGraphic_Device }
{
}

CSkill_Group::CSkill_Group(const CSkill_Group& Prototype)
	: CUIObject(Prototype)
{
}

HRESULT CSkill_Group::Initialize(void* pArg)
{
	SKILL_GROUP_DESC* pSkillGroupDesc = static_cast<SKILL_GROUP_DESC*>(pArg);

	if (pSkillGroupDesc == nullptr)
		return E_FAIL;
	m_iLevel = ENUM_CLASS(pSkillGroupDesc->eLevel);

	if (FAILED(Ready_Components(pArg)))
		return E_FAIL;
	if (FAILED(Initialize_Components()))
		return E_FAIL;
	// 구독
	m_pGameInstance->Subscribe(m_iLevel, TEXT("Set_Next_Gage"), this, [this](void* pArg) {
		this->Set_NextGate(pArg);
		});
	return S_OK;
}

HRESULT CSkill_Group::Initialize_Prototype()
{
	return S_OK;
}

void CSkill_Group::Priority_Update(_float fTimeDelta)
{
}

void CSkill_Group::Update(_float fTimeDelta)
{
	if (m_pSkillBarUi)
	{
		m_pSkillBarUi->Update(fTimeDelta);
	}
	for (auto& el : m_arr_skill)
	{
		if (el)
			el->Update(fTimeDelta);
	}
	if (int(m_fNextGage) < (int(m_fGage)))
	{
		m_arr_skill[int(m_fNextGage)]->Set_Hide();
	}
	if (int(m_fNextGage) > (int(m_fGage)))
	{

		m_fNextGage = min(10.9, m_fNextGage);
		cout << m_fNextGage << endl;
		for (int i = 0; i<int(m_fNextGage); ++i)
		{
			if (m_arr_skill[i])
				m_arr_skill[i]->Set_Show();
		}
		// m_arr_skill[int(m_fNextGage) - 1]->Set_Show();
	}

	m_fGage = m_fNextGage;
}

void CSkill_Group::Late_Update(_float fTimeDelta)
{
	if (m_pSkillBarUi)
	{
		m_pSkillBarUi->Late_Update(fTimeDelta);
	}
	for (auto& el : m_arr_skill)
	{
		if (el)
			el->Late_Update(fTimeDelta);
	}

}

HRESULT CSkill_Group::Render()
{
	return S_OK;
}

void CSkill_Group::Set_NextGate(void* pArg)
{
	Event_DESC* pEventDesc = static_cast<Event_DESC*>(pArg);
	if (pEventDesc == nullptr)
		return;
	m_fNextGage = pEventDesc->fNextGage;
}

HRESULT CSkill_Group::Ready_Components(void* pArg)
{
	SKILL_GROUP_DESC* pSkillGroupDesc = static_cast<SKILL_GROUP_DESC*>(pArg);

	if (pSkillGroupDesc == nullptr)
		return E_FAIL;
	m_iLevel = ENUM_CLASS(pSkillGroupDesc->eLevel);


	CSkill_Bar_Ui::SKILLBAR_DESC skillBarDesc;
	skillBarDesc.eLevel = pSkillGroupDesc->eLevel;
	skillBarDesc.pos = _float2(150.f, 130.f);

	CBase* pClone{ nullptr };
	pClone = m_pGameInstance
		->Clone_Prototype(PROTOTYPE::GAMEOBJECT, m_iLevel
			, TEXT("Prototype_GameObject_Skill_Bar_Ui"), &skillBarDesc);
	if (nullptr == pClone)
		return E_FAIL;
	m_pSkillBarUi = static_cast<CSkill_Bar_Ui*>(pClone);


	CSkill_Ui::SKILL_DESC skillDesc;
	skillDesc.eLevel = pSkillGroupDesc->eLevel;
	for (int i = 0; i < 10; ++i)
	{
		skillDesc.index = i;
		skillDesc.pos = _float2(31.f + (i * 26.f), 130.f);
		pClone = m_pGameInstance
			->Clone_Prototype(PROTOTYPE::GAMEOBJECT, m_iLevel
				, TEXT("Prototype_GameObject_Skill_Ui"), &skillDesc);
		if (nullptr == pClone)
			return E_FAIL;
		m_arr_skill[i] = static_cast<CSkill_Ui*>(pClone);
	}

	return S_OK;
}

HRESULT CSkill_Group::Initialize_Components()
{
	return S_OK;
}

CSkill_Group* CSkill_Group::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CSkill_Group* pInstance = new CSkill_Group(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Created : CSkill_Group"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CSkill_Group::Clone(void* pArg)
{
	CSkill_Group* pInstance = new CSkill_Group(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CSkill_Group"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

void CSkill_Group::Free()
{
	__super::Free();
	Safe_Release(m_pSkillBarUi);
	for (auto& el : m_arr_skill)
		Safe_Release(el);
}
