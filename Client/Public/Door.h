#pragma once
#include "GameObject.h"
#include "LeftDoor.h"
#include "RightDoor.h"
#include "BlackDoor.h"

BEGIN(Engine)
class CVIBuffer_Cube;
class CTransform;
class CTexture;
class CPhysics;
END

BEGIN(Client)
class CDoor final : public Engine::CTrigger
{
	enum tagDoorState
	{
		DOOR_CLOSE, // NONE 
		DOOR_OPENING,
		DOOR_CLOSING,
		DOOR_OPEN,
		DOOR_TELEPORT
	};
public:
	typedef struct tagDoorDesc : public STATIC_TILE_DESC
	{
		LEVEL next_level = LEVEL::LEVEL_END; // 다음 레벨
	}DOOR_DESC;

private:
	explicit CDoor(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CDoor(const CDoor& Prototype);
	virtual ~CDoor() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;



#pragma region 2D
public:
	virtual void On_Overlap_Enter(CCollider* pOther);
	virtual void On_Overlap_Stay(CCollider* pOther);
	virtual void On_Overlap_Exit(CCollider* pOther);
#pragma endregion

#pragma region PhysX
public:
	virtual void On_Overlap_Enter(CGameObject* pOther);
	virtual void On_Overlap_Stay(CGameObject* pOther);
	virtual void On_Overlap_Exit(CGameObject* pOther);
#pragma endregion
public:
	void SetOn_RenderState();
	void Reset_RenderState();
	void Teleport();
private:
	/* 멤버 변수를 직접 들고 있을 때 */
	CClientInstance* m_pClientInstance = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CLeftDoor* m_pLeftDoor = { nullptr };
	CRightDoor* m_pRightDoor = { nullptr };
	CBlackDoor* m_pBlackDoor = { nullptr };

	PxRigidActor* m_pActor = { nullptr };

	_bool m_IsOpen = { false };
	_float m_IsOpenTime = { 0.f };
	_float m_IsLateTime = { 0.f };
	tagDoorState m_eDoorState = DOOR_OPENING;
	array<_float3, 2> m_vDoorAddVec = { _float3{1913.f, 0.f, 0.f}, _float3{-1913.f, 0.f, 0.f} };
	_uint door_id = { 0 };

	LEVEL m_eNext_Level;
private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Child_Objects(STATIC_TILE_DESC* eDoorDesc);

public:
	static CDoor* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
	virtual void Destroy();
};

END
