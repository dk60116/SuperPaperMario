#include "ItemObject.h"

CItemObject::CItemObject(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CGameObject{ pGraphic_Device }
{
}

CItemObject::CItemObject(const CItemObject& Prototype)
	: CGameObject(Prototype)
	, m_eItemType {Prototype.m_eItemType }
{
}

HRESULT CItemObject::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CItemObject::Initialize(void* pArg)
{
	ITEM_DESC* pItemDesc{};
	pItemDesc = static_cast<ITEM_DESC*>(pArg);

	m_vVirtualPos = pItemDesc->vVirtualPos;
	m_vActualPos = pItemDesc->vActualPos;

	// 가상의 위치 지정.
	m_pTransformCom->Bind_Matrix();
	m_pTransformCom->Set_State(STATE::POSITION, m_vVirtualPos);

	// Scale 지정.
	m_pTransformCom->Set_State(STATE::SCALE
		, m_pTransformCom->Get_Scaled() * pItemDesc->vScale);

	_float3 vPos = m_pTransformCom->Get_State(STATE::POSITION);
	_float3 vScale = m_pTransformCom->Get_State(STATE::SCALE);
	PxTransform transform(PxVec3(vPos.x, vPos.y, vPos.z));
	PxBoxGeometry geometry(static_cast<PxReal>(vScale.x * 0.5f), static_cast<PxReal>(vScale.y * 0.5f), static_cast<PxReal>(vScale.z * 0.5));
	m_pActor = m_pGameInstance->Create_RigidActor(&transform,
		&geometry,
		PxActorTypeFlag::eRIGID_DYNAMIC,
		nullptr,
		this);

	m_pActor->setActorFlag(PxActorFlag::eDISABLE_GRAVITY, true);
	m_pGameInstance->Add_ActorToScene(m_pActor);


	return S_OK;
}

void CItemObject::Priority_Update(_float fTimeDelta)
{
	if (!m_IsEnable)
		return;

	__super::Priority_Update(fTimeDelta);
}

void CItemObject::Update(_float fTimeDelta)
{
	if (!m_IsEnable)
		return;
	__super::Priority_Update(fTimeDelta);
}

void CItemObject::Late_Update(_float fTimeDelta)
{
	if (!m_IsEnable)
		return;
	__super::Priority_Update(fTimeDelta);
}

HRESULT CItemObject::Render()
{
	if (!m_IsEnable)
		return E_FAIL;

	__super::Render();

	return S_OK;
}

void CItemObject::Enable_Item()
{
	m_IsEnable = true; // Enable만 true

}

const _bool CItemObject::Check_Enable() const
{
	return m_IsEnable;
}

// 실제 위치로 변경.
void CItemObject::Change_ActualPos()
{
	
}

void CItemObject::On_Collision_Enter(CGameObject* pOther)
{
}

void CItemObject::On_Collision_Stay(CGameObject* pOther)
{
}

void CItemObject::On_Collision_Exit(CGameObject* pOther)
{
}


void CItemObject::Free()
{
	__super::Free();
	if (m_pActor)
	{
		m_pGameInstance->Remove_ActorFromScene(m_pActor);
		m_pActor->release();
		m_pActor = nullptr;
	}

	Safe_Release(m_pTransformCom);
	Safe_Release(m_pTextureCom);
}

void CItemObject::Destroy()
{
	__super::Destroy();
	if (m_pActor)
	{
		m_pGameInstance->Remove_ActorFromScene(m_pActor);
		m_pActor->release();
		m_pActor = nullptr;
	}
}
