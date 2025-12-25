#include "Loader.h"

CLoader::CLoader(LPDIRECT3DDEVICE9 pGraphic_Device)
	: m_pGraphic_Device{ pGraphic_Device }
	, m_pGameInstance{ CGameInstance::GetInstance() }
{
	Safe_AddRef(m_pGraphic_Device);
	Safe_AddRef(m_pGameInstance);
}

unsigned int APIENTRY LoadingMain(void* pArg)
{
	CLoader* pLoader = static_cast<CLoader*>(pArg);

	// Loading 작업 진행.
	if (FAILED(pLoader->Loading()))
		return 1;

	return 0;
}

HRESULT CLoader::Initailize(LEVEL eLevelID)
{
	m_eNextLevelID = eLevelID;
	InitializeCriticalSection(&m_CriticalSection);

	/* 스레드를 생성하고 */
	/* 생성한 스레드가 로딩을 할 수 있도록 처리한다. */

	/* 스택 메모리를 제외한 기타 다른 메모리공간(힙, 데이터, 코드, ) 은 스레드간 서로 공유한다. */
	m_hThread = (HANDLE)_beginthreadex(nullptr, 0, LoadingMain, this, 0, nullptr);
	if (0 == m_hThread)
		return E_FAIL;

	return S_OK;
}

HRESULT CLoader::Loading()
{
	EnterCriticalSection(&m_CriticalSection);

	HRESULT hr = {};
	switch (m_eNextLevelID)
	{
	case LEVEL::LEVEL_LOGO:
		hr = Loading_For_Logo_Level();
		break;
	case LEVEL::LEVEL_GAMEPLAY:
		hr = Loading_For_GamePlay_Level();
		break;
	case LEVEL::LEVEL_MAPEDIT:
		hr = Loading_For_MapEdit_Level();
		break;
	case LEVEL::LEVEL_MONSTER:
		hr = Loading_For_Monster_Level();
		break;
	case LEVEL::LEVEL_OBJECTEDIT:
		hr = Loading_For_ObjectEdit_Level();
		break;
	case LEVEL::LEVEL_MAIN:
		hr = Loading_For_Main_Level();
		break;
	case LEVEL::LEVEL_MAIN2:
		hr = Loading_For_Main2_Level();
		break;
	case LEVEL::LEVEL_MAIN3:
		hr = Loading_For_Main3_Level();
		break;
	}

	LeaveCriticalSection(&m_CriticalSection);

	if (FAILED(hr))
		return E_FAIL;


	return S_OK;
}


HRESULT CLoader::Loading_For_Logo_Level()
{
	lstrcpy(m_szLoadingText, TEXT("텍스쳐를 로딩중입니다."));
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO)
		, TEXT("Prototype_Component_Texture_BackGround")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Default%d.png"), 2))))
		return E_FAIL;


	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Texture_Empty")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Empty_Texture.png"), 1))))
		return E_FAIL;

#pragma region Mario
	/* Prototype_Component_Texture_Mario */
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Body"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Idle/Body.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Head"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Idle/Head.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Foot_Left"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Idle/Foot_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Foot_Right"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Idle/Foot_Right.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Arm_Left"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Idle/Arm_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Arm_Right"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Idle/Arm_Right.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Hand_Left"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Idle/Hand_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Hand_Right"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Idle/Hand_Right.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Body_Crouch"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Crouch/Body.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Head_Crouch"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Crouch/Head.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Arm_Crouch"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Crouch/Arm.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Hand_Left_Crouch"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Crouch/Hand_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_BodyX"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Idle/BodyX.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_HeadX"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Idle/HeadX.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Arm_LeftX"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Idle/Arm_LeftX.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Arm_RightX"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Idle/Arm_RightX.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Hand_LeftX"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Idle/Hand_LeftX.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Hand_RightX"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Idle/Hand_RightX.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Arm_LeftX_Jump"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Jump/Arm_LeftX.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Hand_Left_ViewChange"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/ViewChange/Hand_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Hand_Right_ViewChange"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/ViewChange/Hand_Right.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Head_Fall"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Fall/Head.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Body_Damage"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Damage/Body.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Head_Damage"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Damage/Head.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Hand_Left_Damage"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Damage/Hand_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Hand_Right_Damage"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Damage/Hand_Right.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_MarioPart_Face"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Face/MarioFace%d.png"), 2))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Player_Dust"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/Effect/Dust.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_TurnRectFrame"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Player/System/TurnRectFrame.png"), 1))))
		return E_FAIL;


#pragma endregion

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO)
		, TEXT("Prototype_Component_Texture_QuestionBlock")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::CUBE
			, TEXT("../Resources/Textures/Objects/Available/Texture1.dds"), 2))))
		return E_FAIL;

	lstrcpy(m_szLoadingText, TEXT("모델을 로딩중입니다."));

	lstrcpy(m_szLoadingText, TEXT("쉐이더를 로딩중입니다."));

	lstrcpy(m_szLoadingText, TEXT("게임오브젝트원형를 로딩중입니다."));

	/* Prototype_GameObject_BackGround */
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO)
		, TEXT("Prototype_GameObject_BackGround")
		, CBackGround::Create(m_pGraphic_Device))))
		return E_FAIL;

	/* Prototype_GameObject_BackGround */
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO)
		, TEXT("Prototype_GameObject_QusetionBlock")
		, CQuestionBlock::Create(m_pGraphic_Device))))
		return E_FAIL;

	/* Prototype_GameObject_Mario*/
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_Mario"),
		CMario::Create(m_pGraphic_Device))))
		return E_FAIL;

	// 로고에 쓸 텍스처 로딩 
#pragma region Logo_Texture
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO)
		, TEXT("Prototype_Component_Texture_main_cupa")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Main/main_cupa.png"), 1))))
		return E_FAIL;
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO)
		, TEXT("Prototype_Component_Texture_main_logo")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Main/main_logo.png"), 1))))
		return E_FAIL;
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO)
		, TEXT("Prototype_Component_Texture_main_luigi")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Main/main_luigi.png"), 1))))
		return E_FAIL;
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO)
		, TEXT("Prototype_Component_Texture_main_mario")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Main/main_mario.png"), 1))))
		return E_FAIL;
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO)
		, TEXT("Prototype_Component_Texture_main_peach")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Main/main_peach.png"), 1))))
		return E_FAIL;
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO)
		, TEXT("Prototype_Component_Texture_main_background")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Main/main_background.png"), 1))))
		return E_FAIL;
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO)
		, TEXT("Prototype_Component_Texture_main_background_cloud")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Main/main_background_cloud.png"), 1))))
		return E_FAIL;
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO)
		, TEXT("Prototype_Component_Texture_main_bouble")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Main/main_bouble.png"), 1))))
		return E_FAIL;
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO)
		, TEXT("Prototype_Component_Texture_main_button")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Main/main_button.png"), 1))))
		return E_FAIL;
#pragma endregion
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO), TEXT("Prototype_GameObject_LogoUi"),
		CLogoUi::Create(m_pGraphic_Device))))
		return E_FAIL;
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_LOGO), TEXT("Prototype_GameObject_LogoUi_Group"),
		CLogoUi_Group::Create(m_pGraphic_Device))))
		return E_FAIL;


	m_bFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_GamePlay_Level()
{
	if (FAILED(m_cLoader_GamePlay
		.Loading_Resource(m_pGraphic_Device, m_pGameInstance)))
		return E_FAIL;

	m_bFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_MapEdit_Level()
{
	if (FAILED(m_cLoader_MapEdit
		.Loading_Resource(m_pGraphic_Device, m_pGameInstance)))
		return E_FAIL;

	m_bFinished = true;
	return S_OK;
}


HRESULT CLoader::Loading_For_Monster_Level()
{
	if (FAILED(m_cLoader_Monster
		.Loading_Resource(m_pGraphic_Device, m_pGameInstance)))
		return E_FAIL;

	m_bFinished = true;
	return S_OK;
}

HRESULT CLoader::Loading_For_ObjectEdit_Level()
{
	if (FAILED(m_cLoader_ObjectEdit
		.Loading_Resource(m_pGraphic_Device, m_pGameInstance)))
		return E_FAIL;

	m_bFinished = true;
	return S_OK;
}

HRESULT CLoader::Loading_For_Main_Level()
{
	if (FAILED(m_cLoader_Main
		.Loading_Resource(m_pGraphic_Device, m_pGameInstance)))
		return E_FAIL;
	m_bFinished = true;
	return S_OK;
}

HRESULT CLoader::Loading_For_Main2_Level()
{
	if (FAILED(m_cLoader_Main2
		.Loading_Resource(m_pGraphic_Device, m_pGameInstance)))
		return E_FAIL;
	m_bFinished = true;
	return S_OK;
}

HRESULT CLoader::Loading_For_Main3_Level()
{
	if (FAILED(m_cLoader_Main3
		.Loading_Resource(m_pGraphic_Device, m_pGameInstance)))
		return E_FAIL;
	m_bFinished = true;
	return S_OK;
}

CLoader* CLoader::Create(LPDIRECT3DDEVICE9 pGraphic_Device, LEVEL eNextLevelID)
{
	CLoader* pInstance = new CLoader(pGraphic_Device);
	if (FAILED(pInstance->Initailize(eNextLevelID)))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CLoader"));
	}

	return pInstance;
}

void CLoader::Free()
{
	__super::Free();

	// 메인 쓰레드 작업이 끝나더라도, 서브 쓰레드 작업이 끝나기를 기다립니다.
	WaitForSingleObject(m_hThread, INFINITE);

	CloseHandle(m_hThread);

	DeleteCriticalSection(&m_CriticalSection);

	Safe_Release(m_pGameInstance);
	Safe_Release(m_pGraphic_Device);
}
