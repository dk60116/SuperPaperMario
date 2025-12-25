#include "BlendObject.h"
#include "Transform.h"

CBlendObject::CBlendObject(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CGameObject{ pGraphic_Device }
{
}

CBlendObject::CBlendObject(const CBlendObject& Prototype)
	: CGameObject( Prototype )
{
}

HRESULT CBlendObject::Initialize_Prototype()
{
	

	return S_OK;
}

HRESULT CBlendObject::Initialize(void* pArg)
{

	return S_OK;
}

void CBlendObject::Priority_Update(_float fTimeDelta)
{
}

void CBlendObject::Update(_float fTimeDelta)
{
}

void CBlendObject::Late_Update(_float fTimeDelta)
{
}

HRESULT CBlendObject::Render()
{
	__super::Render();
	
	return S_OK;
}

void CBlendObject::Free()
{
	__super::Free();
}