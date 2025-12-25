#pragma once

#include "GameObject.h"
#include "Mario.h"
#include "ModularCreature.h"

BEGIN(Client)

class CCameraParent :
    public CGameObject
{
public:
	typedef struct tagCamParentDescription : CModularCreature::MODULAR_DESC
	{
		class CCamera* camera;
		class CTransform* camTransform;
	}CAMERAPARENTDESC;

private:
	explicit CCameraParent(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CCameraParent(const CCameraParent& Prototype);
	virtual ~CCameraParent() = default;

public:
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	HRESULT Ready_Static_Components(void* pArg);
	HRESULT Ready_Components(void* pArg);

public:
	static CCameraParent* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;

	CTransform* Get_Transform();
	void OnTurnProjectionHandler(CMario::ViewMode viewMode);

private:
	class CTransform* m_pTransform = nullptr;
	class CCamera* m_pCamera = nullptr;
	class CTransform* m_pCamTransform = nullptr;

private:
	CMario::ViewMode m_eViewMode = CMario::XView;
	_bool m_bFreeMode = { false };
	//_bool m_b
	_float4x4 m_vCamOldMatrix = {};
	
	_float3 m_vCamOffset = {};
	_float3 m_vCamInitialWorldPos{}, m_vPlayerInitialPos{};
};

END

