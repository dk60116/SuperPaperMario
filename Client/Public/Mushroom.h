#pragma once
#include "ItemObject.h"

BEGIN(Engine)
class CVIBuffer_Rect;
END

BEGIN(Client)
class CMushroom final : public Engine::CItemObject
{
private:
	explicit CMushroom(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CMushroom(const CMushroom& Prototype);
	virtual ~CMushroom() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	virtual void Enable_Item();

#pragma region PhysX
	virtual void On_Collision_Enter(CGameObject* pOther);
	virtual void On_Collision_Stay(CGameObject* pOther);
	virtual void On_Collision_Exit(CGameObject* pOther);
#pragma endregion

public:
	virtual void Destroy();

public:
	void Rotate();

public:
	void SetOn_RenderState();
	void Reset_RenderState();

private:
	/* 멤버 변수를 직접 들고 있을 때 */
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	

	// 움직임.
	_bool m_bRotated = { false };
	_bool m_IsMove = { false };
	_bool m_IsEvent = { false };
	_float  m_fMoveDuration = 5.0f; // 총 이동 시간 (초)
	_float  m_fMoveElapsed = 0.f;   // 경과 시간

private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components(ITEM_DESC* eMushRoomDesc);

public:
	static CMushroom* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
