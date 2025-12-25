#pragma once
#include "Trigger.h"

BEGIN(Engine)
class CVIBuffer_Rect;
class CTransform;
class CTexture;
class CPhysics;
END

BEGIN(Client)
class CElevatorSpot final : public Engine::CTrigger
{
public:
	typedef struct tagElvatorSpotDesc : public BASE_DESC
	{
		_float3 vStartPos;
		_uint iIndex;
		class CElevatorGroup* pElevatorGroup;
	}ELEVATORSPOT_DESC;

private:
	explicit CElevatorSpot(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CElevatorSpot(const CElevatorSpot& Prototype);
	virtual ~CElevatorSpot() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
#pragma region 2D
	virtual void On_Overlap_Enter(CCollider* pOther);
	virtual void On_Overlap_Stay(CCollider* pOther);
	virtual void On_Overlap_Exit(CCollider* pOther);
#pragma endregion


	virtual void On_Overlap_Enter(CGameObject* pOther);
	virtual void On_Overlap_Stay(CGameObject* pOther);
	virtual void On_Overlap_Exit(CGameObject* pOther);

public:
	void SetOn_RenderState();
	void Reset_RenderState();

private:
	//void Sync_Elevator(class CTransform* pTransform);
	void Sync_Elevator(class CCollider* pCollider, class CTransform* pTransform);
	void GetOff_Elevator();

private:
	/* 멤버 변수를 직접 들고 있을 때 */
	class CElevatorGroup* m_pElevatorGroup = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	PxRigidActor* m_pActor = nullptr;
	_uint m_iIndex = {}; // 시작과 끗
	_uint m_iEnd = {};   // 시작과 끗.


private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components(ELEVATORSPOT_DESC* pDesc);

public:
	static CElevatorSpot* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
	virtual void Destroy();
};

END
