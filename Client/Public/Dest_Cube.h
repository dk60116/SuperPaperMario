#pragma once

//#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CVIBuffer_Cube;
class CTransform;
class CTexture;
END

BEGIN(Client)
class CDest_Cube final : public CTrigger
{

protected:
	explicit CDest_Cube(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CDest_Cube(const CDest_Cube& Prototype);
	virtual ~CDest_Cube() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void Compute_CamDistance();

private:
	/* 멤버 변수를 직접 들고 있을 때 */
	CVIBuffer_Cube* m_pVIBufferCom = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	PxRigidActor* m_pActor = { nullptr };

public:
	const int& Get_Index() const;
	const CTransform* Get_Transform() const;
private:
	HRESULT Ready_Components(void* pArg);
	int m_iIndex = { 0 };
	static float 	m_fFrame;
	static bool delta_check;


public:
	static CDest_Cube* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;

};
END
