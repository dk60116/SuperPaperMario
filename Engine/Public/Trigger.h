#pragma once
#include "GameObject.h"

BEGIN(Engine)
class  ENGINE_DLL CTrigger abstract : public CGameObject
{
protected:
	explicit CTrigger(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CTrigger(const CTrigger& Prototype);
	virtual ~CTrigger() = default;

public:
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);

public:
	virtual _bool Find_Object(CGameObject* pGameObject);
	virtual void Add_Object(CGameObject* pGameObject);
	virtual void Remove_Object(CGameObject* pGameObject);

public:
#pragma region 2D
	void On_Overlap_Enter(CCollider* pOther);
	void On_Overlap_Stay(CCollider* pOther);
	void On_Overlap_Exit(CCollider* pOther);
#pragma endregion


	virtual void On_Overlap_Enter(CGameObject* pOther);
	virtual void On_Overlap_Stay(CGameObject* pOther);
	virtual void On_Overlap_Exit(CGameObject* pOther);

public:
	void Set_Enabled(_bool bEnabled);
	const _bool Get_Enabled() const;

protected:
	CCollider* m_pColliderCom2D = { nullptr };
	list<CGameObject*> m_TriggerList = {};
	_bool m_bEnabled = { true };

public:
	virtual CGameObject* Clone(void* pArg) PURE;
	virtual void Free() override;
};

END