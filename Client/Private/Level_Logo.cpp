#include "Level_Logo.h"

CLevel_Logo::CLevel_Logo(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CLevel{ pGraphic_Device }
	, m_eLevel{ LEVEL::LEVEL_LOGO }
{
}


HRESULT CLevel_Logo::Initialize()
{
	m_eLevel = LEVEL::LEVEL_LOGO;
	if (FAILED(Ready_Layer_BackGround(TEXT("Layer_BackGround"))))
		return E_FAIL;
	if (FAILED(Ready_Layer_LogoUi(TEXT("Layer_LogoUi"))))
		return E_FAIL;


	m_pGameInstance->Publish(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Set_Light"));
	Play_Sound();
	return S_OK;
}

HRESULT CLevel_Logo::Render()
{
	SetWindowText(g_hWnd, TEXT("로고레벨입니다."));
	return S_OK;
}

void CLevel_Logo::Update(_float fTimeDelta)
{
	if (GetKeyState(VK_RETURN) & 0x8000)
	{
		m_eNext_Level = LEVEL::LEVEL_MAIN;
		m_fChange_time = 1.f;
		m_pGameInstance->Publish(m_iLevel, TEXT("Set_Dark"));
		/*if (FAILED(m_pGameInstance->Open_Level(static_cast<_uint>(LEVEL::LEVEL_LOADING)
			, CLevel_Loading::Create(m_pGraphic_Device
				, LEVEL::LEVEL_MAIN))))
			return;*/
	}
	if (m_eNext_Level != LEVEL::LEVEL_END)
	{
		m_fChange_time -= fTimeDelta;
		if (m_fChange_time < 0)
		{
			if (FAILED(m_pGameInstance->Open_Level(static_cast<_uint>(LEVEL::LEVEL_LOADING)
				, CLevel_Loading::Create(m_pGraphic_Device
					, m_eNext_Level))))
				return;
		}
	}
	//// MAP Editor
	//if (GetKeyState('L') & 0x8000)
	//{
	//	if (FAILED(m_pGameInstance->Open_Level(static_cast<_uint>(LEVEL::LEVEL_LOADING)
	//		, CLevel_Loading::Create(m_pGraphic_Device
	//			, LEVEL::LEVEL_MAPEDIT))))
	//		return;
	//}
	//// Monster
	//if (GetKeyState('M') & 0x8000)
	//{
	//	if (FAILED(m_pGameInstance->Open_Level(static_cast<_uint>(LEVEL::LEVEL_LOADING)
	//		, CLevel_Loading::Create(m_pGraphic_Device
	//			, LEVEL::LEVEL_MONSTER))))
	//		return;

	//}

	//// Object Editor
	//if (GetKeyState('E') & 0x8000)
	//{
	//	if (FAILED(m_pGameInstance->Open_Level(static_cast<_uint>(LEVEL::LEVEL_LOADING)
	//		, CLevel_Loading::Create(m_pGraphic_Device
	//			, LEVEL::LEVEL_OBJECTEDIT))))
	//		return;
	//}
}


HRESULT CLevel_Logo::Ready_Layer_TitleShader(const _wstring& strLayerTag)
{
	CTitle_StartUI::TITLE_UI_DESC eDesc{};
	eDesc.eLevel = LEVEL::LEVEL_STATIC;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_STATIC), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_Tile_Start_UI"), &eDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Logo::Ready_Layer_BackGround(const _wstring& strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_LOGO), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_LOGO), TEXT("Prototype_GameObject_BackGround"))))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Logo::Ready_Layer_LogoUi(const _wstring& strLayerTag)
{
	// Prototype_GameObject_LogoUi_Group
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_LOGO), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_LOGO), TEXT("Prototype_GameObject_LogoUi_Group"))))
		return E_FAIL;
	return S_OK;
}

HRESULT CLevel_Logo::Play_Sound()
{
	m_pGameInstance->PlayBGM(L"Stage_0_Bgm.mp3", 0.5f);
	return S_OK;
}



//HRESULT CLevel_Logo::Ready_ImGui(HWND hWnd, LPDIRECT3DDEVICE9 pOut)
//{
//	//m_pImgui_Manage = CImgui_Manager::Create(hWnd, pOut);
//	//if (m_pImgui_Manage == nullptr)
//	//{
//	//	MSG_BOX(TEXT("Failed to Created : CImgui_Manager"));
//	//	return E_FAIL;
//	//}
//	//return S_OK;
// }



CLevel_Logo* CLevel_Logo::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CLevel_Logo* pInstance = new CLevel_Logo(pGraphic_Device);
	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX(TEXT("Failed to Created : CLevel_Loading"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CLevel_Logo::Free()
{
	__super::Free();
}


