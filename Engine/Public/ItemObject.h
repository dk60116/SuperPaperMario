#pragma once
#include "GameObject.h"

BEGIN(Engine)
class ENGINE_DLL CItemObject abstract : public CGameObject
{
public:
	typedef struct tagItemObjectDesc
	{
		_uint iLevel;
		_float3 vActualPos;
		_float3 vScale;
		_float3 vVirtualPos;
	}ITEM_DESC;

	enum class ITEMTYPE : _uint
	{
		ITEM_COIN = 0,
		ITEM_MUSHROOM = 1,
		ITEM_END
	};

protected:
	explicit CItemObject(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CItemObject(const CItemObject& Prototype);
	virtual ~CItemObject() = default;

public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);
	virtual HRESULT Render();

public:
	// Item이 사용가능해질때 바꿔야 될 것들은 Item마다 다름
	virtual void Enable_Item(); 
	const _bool Check_Enable() const;

public:
	// 가상의 위치에서 옮겨오기.
	virtual void Change_ActualPos();


public:
	virtual void On_Collision_Enter(CGameObject* pOther); // 일반 객체
	virtual void On_Collision_Stay(CGameObject* pOther);
	virtual void On_Collision_Exit(CGameObject* pOther);

protected:
	CTransform* m_pTransformCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	PxRigidActor* m_pActor = { nullptr };
	ITEMTYPE m_eItemType = ITEMTYPE::ITEM_END;
	_bool m_IsEnable = { false };
	_float3 m_vActualPos = {};
	_float3 m_vVirtualPos = {};

public:
	virtual void Free() override;
	virtual void Destroy() override;

};
END

