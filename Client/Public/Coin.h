#pragma once
#include "ItemObject.h"

BEGIN(Client)
class CCoin final : public Engine::CItemObject
{
private:
	explicit CCoin(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CCoin(const CMushroom& Prototype);
	virtual ~CCoin() = default;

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
	_float m_fMoveDuration = 1.f; // 총 이동 시간 (초)
	_float m_fMoveElapsed = 0.f;   // 경과 시간
	_float m_fJumpHeight = 1.f;

	_float3 m_vStartPos = { };
	_float3 m_vEndPos = { };

	bool _prevState = { false };
private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components(ITEM_DESC* eMushRoomDesc);

public:
	static CCoin* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;

};
END

