#pragma once
#include "Trigger.h"

BEGIN(Engine)
class CVIBuffer_Rect;
class CTransform;
class CTexture;
class CPhysics;
END

BEGIN(Client)
class CElevator final : public Engine::CTrigger
{
public:
	enum class ROTATE_TYPE
	{
		ROTATE_Y, ROTATE_X
	};

	typedef struct tagElvatorDesc : public BASE_DESC
	{
		_float3 vStartPos;
		_float fScaleRate;
		_float fRotationTime;
		ROTATE_TYPE eRotateType;
	}ELEVATOR_DESC;

private:
	explicit CElevator(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CElevator(const CElevator& Prototype);
	virtual ~CElevator() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
#pragma region PhysX
	virtual void On_Overlap_Enter(CGameObject* pOther);
	virtual void On_Overlap_Stay(CGameObject* pOther);
	virtual void On_Overlap_Exit(CGameObject* pOther);
#pragma endregion


public:
	void SetOn_RenderState();
	void Reset_RenderState();

private:
	/* 멤버 변수를 직접 들고 있을 때 */
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	PxRigidActor* m_pActor = { nullptr };

	ROTATE_TYPE m_eRotationType = { };
	_float m_fRotateTime = { 0.f };
	_float m_fCurrentTime = { 0.f };

	_float4x4 m_ProjMat = {};

private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components(ELEVATOR_DESC* pDesc);

public:
	static CElevator* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
	virtual void Destroy();
};

END
