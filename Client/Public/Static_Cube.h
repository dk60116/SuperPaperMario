
#pragma once
//#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CVIBuffer_Cube;
class CTransform;
class CTexture;
END


BEGIN(Client)
class CStatic_Cube final : public CBaseCube
{

protected:
	explicit CStatic_Cube(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CStatic_Cube(const CStatic_Cube& Prototype);
	virtual ~CStatic_Cube() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	HRESULT Ready_Components(const CUBE_DESC* pArg);
	HRESULT Initialize_Components(const CUBE_DESC* pArg);
public:
	static CStatic_Cube* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;

};
END