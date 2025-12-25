#pragma once
#include "BaseCube.h"

BEGIN(Engine)
class CVIBuffer_Cube;
class CTransform;
class CTexture;
class CPhysics;
END


BEGIN(Client)
class CQuestionBlock final : public CBaseCube
{
private:
	explicit CQuestionBlock(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CQuestionBlock(const CQuestionBlock& Prototype);
	virtual ~CQuestionBlock() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
#pragma region 2D
	virtual void On_Collision_Enter(CCollider* pOther);
	virtual void On_Collision_Stay(CCollider* pOther);
#pragma endregion

#pragma region 3D
	virtual void On_Collision_Enter(CGameObject* pOther);
	virtual void On_Collision_Stay(CGameObject* pOther);
	virtual void On_Collision_Exit(CGameObject* pOther);
#pragma endregion

private:
	_bool m_IsInvincible = { false };
	_bool m_IsMove = { false };
	_bool m_IsEvent = { false };
	_bool m_IsBounceUp = false;   // 올라가는 중인지
	_bool m_IsBounceDown = false; // 내려오는 중인지
	_float3 m_vPrevPos = {};
	_float m_fBounceHeight = 0.4f; // 들썩임 높이 (예: 20cm)
	_float m_fBounceSpeed = 2.0f;  // 들썩임 속도 (높을수록 빠름)

	_uint m_iTextureIdx = { 0 };
private:

	CItemObject* m_pItem = { nullptr };

private:
	HRESULT Ready_Components(const CUBE_DESC* pArg);
	HRESULT Initialize_Components(const CUBE_DESC* pArg);
	HRESULT Ready_Items(const CUBE_DESC* pArg);

public:
	static CQuestionBlock* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;

};
END