#pragma once
#include "GameObject.h"

BEGIN(Engine)
class CVIBuffer_Cube;
class CTransform;
class CTexture;
class CPhysics;
END

BEGIN(Client)
class CRightDoor final : public Engine::CGameObject
{
public:
	typedef struct tagRightDoorDesc : public BASE_DESC
	{
		_float3 vStartPos;
		_uint iTextureNumber;
	}RIGHTDOOR_DESC;

private:
	explicit CRightDoor(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CRightDoor(const CRightDoor& Prototype);
	virtual ~CRightDoor() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	virtual void On_CollisionEnter(class CCollider* pMyCollider, class CCollider* pOtherCollider, const _float3& vPushVector);

public:
	void Open_Door();
	void Close_Door();

public:
	void SetOn_RenderState();
	void Reset_RenderState();
	void Add_Position(const _float3& vPos);
public:
	void Render_Mode_Change();
	bool IsNotTurning();
	bool IsLateRender();
private:
	/* 멤버 변수를 직접 들고 있을 때 */
	CVIBuffer_Cube* m_pVIBufferCom = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	_uint m_iTextureNumber = {};
	_bool m_IsOpen = { false };
	_float m_fOpenTime = { 2.f };
	_float m_fCurTime = { 0.f };
	_float m_fBindTime = { 0.f };

	_bool m_bLateRender = { false };

private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components(RIGHTDOOR_DESC* eDoorDesc);

public:
	static CRightDoor* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
