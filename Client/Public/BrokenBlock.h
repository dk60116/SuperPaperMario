#pragma once
#include "BaseCube.h"

BEGIN(Engine)
class CVIBuffer_Cube;
class CTransform;
class CTexture;
class CPhysics;
END


BEGIN(Client)
class CBrokenBlock final : public CBaseCube
{
private:
	explicit CBrokenBlock(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CBrokenBlock(const CBrokenBlock& Prototype);
	virtual ~CBrokenBlock() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	virtual void On_Collision_Enter(CGameObject* pOther) override;
	virtual void On_Collision_Enter(CCollider* pOther) override;
	void Destroy();

private:
	_bool m_IsInvincible = { false };

private:
	HRESULT Ready_Components(const CUBE_DESC* pArg);
	HRESULT Initialize_Components(const CUBE_DESC* pArg);


public:
	static CBrokenBlock* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;

};
END