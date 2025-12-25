#include "LogoUi_Group.h"

CLogoUi_Group::CLogoUi_Group(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CUIObject{ pGraphic_Device }
{
}

CLogoUi_Group::CLogoUi_Group(const CLogoUi_Group& Prototype)
	: CUIObject(Prototype)
{
}

HRESULT CLogoUi_Group::Initialize(void* pArg)
{
	m_iLevel = ENUM_CLASS(LEVEL::LEVEL_LOGO);
	if (FAILED(Ready_Components()))
		return E_FAIL;
	if (FAILED(Initialize_Components()))
		return E_FAIL;
	return S_OK;
}

HRESULT CLogoUi_Group::Initialize_Prototype()
{
	return S_OK;
}

void CLogoUi_Group::Priority_Update(_float fTimeDelta)
{
}

void CLogoUi_Group::Update(_float fTimeDelta)
{
	if (nullptr != m_pBackground)
	{
		m_pBackground->Update(fTimeDelta);
	}
	if (nullptr != m_pCupa)
	{
		m_pCupa->Update(fTimeDelta);
	}
	if (nullptr != m_plogo)
	{
		m_plogo->Update(fTimeDelta);
	}
	if (nullptr != m_pMario)
	{
		m_pMario->Update(fTimeDelta);
	}
	if (nullptr != m_pPeach)
	{
		m_pPeach->Update(fTimeDelta);
	}
	if (nullptr != m_pbutton)
	{
		m_pbutton->Update(fTimeDelta);
	}

}

void CLogoUi_Group::Late_Update(_float fTimeDelta)
{
	if (nullptr != m_pBackground)
	{
		m_pBackground->Late_Update(fTimeDelta);
	}
	if (nullptr != m_pCupa)
	{
		m_pCupa->Late_Update(fTimeDelta);
	}
	if (nullptr != m_plogo)
	{
		m_plogo->Late_Update(fTimeDelta);
	}

	if (nullptr != m_pMario)
	{
		m_pMario->Late_Update(fTimeDelta);
	}
	if (nullptr != m_pPeach)
	{
		m_pPeach->Late_Update(fTimeDelta);
	}

	if (nullptr != m_pbutton)
	{
		m_pbutton->Late_Update(fTimeDelta);
	}


}

HRESULT CLogoUi_Group::Render()
{
	return S_OK;
}

HRESULT CLogoUi_Group::Ready_Components()
{
	/* Prototype_Component_Texture_main_cupa
		Prototype_Component_Texture_main_logo
		Prototype_Component_Texture_main_luigi
		Prototype_Component_Texture_main_mario
		Prototype_Component_Texture_main_peach
		Prototype_Component_Texture_main_background
		Prototype_Component_Texture_main_background_cloud
		Prototype_Component_Texture_main_bouble
		Prototype_Component_Texture_main_button*/
	CLogoUi::tagLogoUiDesc logoUiDesc;
	logoUiDesc.eLevel = LEVEL::LEVEL_LOGO;
	logoUiDesc.start_pos = _float2(640, 360);
	logoUiDesc.end_pos = _float2(640, 360);
	logoUiDesc.size = _float2(1300, 1300);
	logoUiDesc.flight_time = 0.0f; // 1초 동안 비행 
	logoUiDesc.strTextureTag = TEXT("Prototype_Component_Texture_main_background");
	CBase* pClone{ nullptr };
	pClone = m_pGameInstance
		->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(LEVEL::LEVEL_LOGO)
			, TEXT("Prototype_GameObject_LogoUi"), &logoUiDesc);
	if (nullptr == pClone)
		return E_FAIL;
	m_pBackground = static_cast<CLogoUi*>(pClone);

	// 쿠파
	logoUiDesc.eLevel = LEVEL::LEVEL_LOGO;
	logoUiDesc.start_pos = _float2(840, 1500);
	logoUiDesc.end_pos = _float2(370, 450);
	logoUiDesc.size = _float2(400, 400);
	logoUiDesc.flight_time = 1.3f; // 1초 동안 비행
	logoUiDesc.strTextureTag = TEXT("Prototype_Component_Texture_main_cupa");
	pClone = { nullptr };
	pClone = m_pGameInstance
		->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(LEVEL::LEVEL_LOGO)
			, TEXT("Prototype_GameObject_LogoUi"), &logoUiDesc);
	if (nullptr == pClone)
		return E_FAIL;
	m_pCupa = static_cast<CLogoUi*>(pClone);

	// 로고
	logoUiDesc.eLevel = LEVEL::LEVEL_LOGO;
	logoUiDesc.start_pos = _float2(640, -500);
	logoUiDesc.end_pos = _float2(640, 200);
	logoUiDesc.size = _float2(600, 600);
	logoUiDesc.flight_time = 1.5f; // 1초 동안 비행
	logoUiDesc.strTextureTag = TEXT("Prototype_Component_Texture_main_logo");
	pClone = { nullptr };
	pClone = m_pGameInstance
		->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(LEVEL::LEVEL_LOGO)
			, TEXT("Prototype_GameObject_LogoUi"), &logoUiDesc);
	if (nullptr == pClone)
		return E_FAIL;
	m_plogo = static_cast<CLogoUi*>(pClone);

	// 마리오
	logoUiDesc.eLevel = LEVEL::LEVEL_LOGO;
	logoUiDesc.start_pos = _float2(340, 1500);
	logoUiDesc.end_pos = _float2(670, 500);
	logoUiDesc.size = _float2(350, 350);
	logoUiDesc.flight_time = 1.f; // 1초 동안 비행
	logoUiDesc.strTextureTag = TEXT("Prototype_Component_Texture_main_mario");
	pClone = { nullptr };
	pClone = m_pGameInstance
		->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(LEVEL::LEVEL_LOGO)
			, TEXT("Prototype_GameObject_LogoUi"), &logoUiDesc);
	if (nullptr == pClone)
		return E_FAIL;
	m_pMario = static_cast<CLogoUi*>(pClone);

	// 빗치  Prototype_Component_Texture_main_peach
	logoUiDesc.eLevel = LEVEL::LEVEL_LOGO;
	logoUiDesc.start_pos = _float2(740, 900);
	logoUiDesc.end_pos = _float2(900, 470);
	logoUiDesc.size = _float2(350, 350);
	logoUiDesc.flight_time = 1.6f; // 1초 동안 비행
	logoUiDesc.strTextureTag = TEXT("Prototype_Component_Texture_main_peach");
	pClone = { nullptr };
	pClone = m_pGameInstance
		->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(LEVEL::LEVEL_LOGO)
			, TEXT("Prototype_GameObject_LogoUi"), &logoUiDesc);
	if (nullptr == pClone)
		return E_FAIL;
	m_pPeach = static_cast<CLogoUi*>(pClone);

	//Prototype_Component_Texture_main_button
	logoUiDesc.eLevel = LEVEL::LEVEL_LOGO;
	logoUiDesc.start_pos = _float2(640, -20000);
	logoUiDesc.end_pos = _float2(640, 680);
	logoUiDesc.size = _float2(350, 350);
	logoUiDesc.flight_time = 2.5f; // 1초 동안 비행
	logoUiDesc.strTextureTag = TEXT("Prototype_Component_Texture_main_button");
	pClone = { nullptr };
	pClone = m_pGameInstance
		->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(LEVEL::LEVEL_LOGO)
			, TEXT("Prototype_GameObject_LogoUi"), &logoUiDesc);
	if (nullptr == pClone)
		return E_FAIL;
	m_pbutton = static_cast<CLogoUi*>(pClone);

	return S_OK;
}

HRESULT CLogoUi_Group::Initialize_Components()
{
	return S_OK;
}

CLogoUi_Group* CLogoUi_Group::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CLogoUi_Group* pInstance = new CLogoUi_Group(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Created : CLogoUi_Group"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CLogoUi_Group::Clone(void* pArg)
{
	CLogoUi_Group* pInstance = new CLogoUi_Group(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CLogoUi_Group"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

void CLogoUi_Group::Free()
{
	__super::Free();
	Safe_Release(m_pBackground);
	Safe_Release(m_pCupa);
	Safe_Release(m_plogo);
	Safe_Release(m_pMario);
	Safe_Release(m_pPeach);
	Safe_Release(m_pbutton);
}
