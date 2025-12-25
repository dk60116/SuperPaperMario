#include "Trigger.h"

CTrigger::CTrigger(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CGameObject(pGraphic_Device)
{
	m_eCollisionGroup = COLLISIONGROUP::TRIGGER;
}

CTrigger::CTrigger(const CTrigger& Prototype)
	: CGameObject(Prototype)
{
}


void CTrigger::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CTrigger::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CTrigger::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	if (!m_bEnabled)
		return;

	for (auto trigger : m_TriggerList)
		this->On_Overlap_Stay(trigger);
}

_bool CTrigger::Find_Object(CGameObject* pGameObject)
{
	auto it = find(m_TriggerList.begin(), m_TriggerList.end(), pGameObject);
	return it != m_TriggerList.end();
}

void CTrigger::Add_Object(CGameObject* pGameObject)
{
	// 있다면 Return;
	if (Find_Object(pGameObject))
		return;

	if (nullptr != pGameObject)
	{
		Safe_AddRef(pGameObject);			// 트리거 객체의 참조 카운트 증가
		m_TriggerList.push_back(pGameObject);
	}
}

void CTrigger::Remove_Object(CGameObject* pGameObject)
{
	auto it = find(m_TriggerList.begin(), m_TriggerList.end(), pGameObject);

	if (it != m_TriggerList.end())
	{
		m_TriggerList.erase(it);
		if (nullptr != pGameObject)
			Safe_Release(pGameObject); // 트리거 객체의 참조 카운트 감소
	}
}

void CTrigger::On_Overlap_Enter(CCollider* pOther)
{

}

void CTrigger::On_Overlap_Stay(CCollider* pOther)
{

}

void CTrigger::On_Overlap_Exit(CCollider* pOther)
{

}


void CTrigger::On_Overlap_Enter(CGameObject* pOther)
{
	Add_Object(pOther);
}

void CTrigger::On_Overlap_Stay(CGameObject* pOther)
{
}

void CTrigger::On_Overlap_Exit(CGameObject* pOther)
{
	Remove_Object(pOther);
}

void CTrigger::Set_Enabled(_bool bEnabled)
{
	m_bEnabled = bEnabled;
}

const _bool CTrigger::Get_Enabled() const
{
	return m_bEnabled;
}


void CTrigger::Free()
{
	__super::Free();
	Safe_Release(m_pColliderCom2D);
	for (auto* el : m_TriggerList)
		Safe_Release(el);
	m_TriggerList.clear();
}
