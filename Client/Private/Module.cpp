#include "Module.h"

CModule::CModule(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CComponent { pGraphic_Device }
{
}

CModule::CModule(const CModule& Prototype)
	: CComponent( Prototype )
	, m_pParent { Prototype.m_pParent }
	, m_iPart { Prototype.m_iPart }
	, m_pBufferCom { Prototype.m_pBufferCom }
	, m_pTexture { Prototype.m_pTexture }
	, m_pParentTransform { Prototype.m_pParentTransform }
	, m_pTransform { Prototype.m_pTransform }
	, m_iSpriteIndex{ Prototype.m_iSpriteIndex }
{
	Safe_AddRef(m_pBufferCom);
	Safe_AddRef(m_pTexture);
	Safe_AddRef(m_pParentTransform);
	Safe_AddRef(m_pTransform);
}

HRESULT CModule::Initialize(void* pArg)
{
	MODULE_DESC* pModuleDesc = static_cast<MODULE_DESC*>(pArg);
	
	if (FAILED(Ready_Components(pModuleDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CModule::Initialize_Prototype()
{
	return S_OK;
}

CModule* CModule::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CModule* pInstance = new CModule(pGraphic_Device);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Created : CMoudle"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

CComponent* CModule::Clone(void* pArg)
{
	CModule* pInstance = new CModule(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CMoudle"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CModule::Free()
{
	__super::Free();

	Safe_Release(m_pBufferCom);
	Safe_Release(m_pTexture);
	Safe_Release(m_pParentTransform);
	Safe_Release(m_pTransform);
}

const _uint CModule::Get_TexutureIndex() const
{
	return m_iSpriteIndex;
}

HRESULT CModule::Change_SpriteIndex(const _uint index)
{
	m_iSpriteIndex = index;

	return S_OK;
}

HRESULT CModule::Change_Texture(CTexture* texture)
{
	if (texture == m_pTexture)
		return S_OK;

	Safe_Release(m_pTexture);

	if (!texture)
		m_pTexture = m_pDefaultTexture;
	else
		m_pTexture = texture;
	
	Safe_AddRef(m_pTexture);

	return S_OK;
}

const _bool CModule::Get_AbleAnimation() const
{
	return m_bAbleAnimation;
}

const void CModule::Set_AbleAnimation(const _bool able)
{
	m_bAbleAnimation = able;
}

HRESULT CModule::Change_SpriteColor(const D3DCOLOR color)
{
	m_pBufferCom->Set_VertexColor(color);

	return S_OK;
}

HRESULT CModule::Ready_Components(MODULE_DESC* pModuleDesc)
{
	CTransform::TRANSFORM_DESC eTransformDesc{};
	eTransformDesc.fRotationPerSec = pModuleDesc->fRotationPerSec;
	eTransformDesc.fSpeedPerSec = pModuleDesc->fSpeedPerSec;

	m_pParent = pModuleDesc->parent;
	m_iPart = pModuleDesc->iPart;
	m_pTransform = pModuleDesc->transform;
	m_pBufferCom = pModuleDesc->buffer;
	m_pDefaultTexture = pModuleDesc->texture;
	m_pTexture = m_pDefaultTexture;

	return S_OK;
}
