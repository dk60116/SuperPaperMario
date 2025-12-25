#pragma once
#include "BaseCube.h"

BEGIN(Engine)
class CVIBuffer_Cube;
class CTransform;
class CTexture;
class CPhysics;
END


BEGIN(Client)
class CNormalBlock final : public CBaseCube
{
private:
	explicit CNormalBlock(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CNormalBlock(const CNormalBlock& Prototype);
	virtual ~CNormalBlock() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

	virtual void On_Collision_Enter(CCollider* pOther);
	virtual void On_Collision_Stay(CCollider* pOther);

	
private:

	HRESULT Ready_Components(const CUBE_DESC* pArg);
	HRESULT Initialize_Components(const CUBE_DESC* pArg);


public:
	static CNormalBlock* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;

};
END