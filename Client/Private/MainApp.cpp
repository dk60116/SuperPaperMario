#include "MainApp.h"

CMainApp::CMainApp()
	: m_pGameInstance{ CGameInstance::GetInstance() }
	, m_pClientInstance{ CClientInstance::GetInstance() }
{
	Safe_AddRef(m_pGameInstance);
	Safe_AddRef(m_pClientInstance);
}

HRESULT CMainApp::Initialize()
{
	ENGINE_DESC		EngineDesc{};

	EngineDesc.hWnd = g_hWnd;
	EngineDesc.eWinMode = WINMODE::MODE_WIN;
	EngineDesc.iWinSizeX = g_iWinSizeX;
	EngineDesc.iWinSizeY = g_iWinSizeY;
	EngineDesc.iNumLevels = ENUM_CLASS(LEVEL::LEVEL_END);

	if (FAILED(m_pGameInstance->Initialize_Engine(EngineDesc, &m_pGraphic_Device)))
		return E_FAIL;

	if (FAILED(Ready_DefaultSetting()))
		return E_FAIL;

	// 임시로 양면 보임 
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);

	if (FAILED(Ready_Client_Data()))
		return E_FAIL;

	if (FAILED(Ready_Prototype_ForStatic()))
		return E_FAIL;
	if (FAILED(REady_FadeInOutSystem()))
		return E_FAIL;
	if (FAILED(Start_Level(LEVEL::LEVEL_LOGO)))
		return E_FAIL;

	if (FAILED(Ready_ImguiManager(m_pGraphic_Device)))
		return E_FAIL;
	if (FAILED(Ready_Effects()))
		return E_FAIL;

	m_pGameInstance->Subscribe(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Set_Next_Level"), this,
		[this](void* pArg) { this->Set_Next_Level(pArg); });
	return S_OK;
}

void CMainApp::Update(_float fTimeDelta)
{
	m_pGameInstance->Update_Engine(fTimeDelta);
}

HRESULT CMainApp::Render()
{
	m_pGameInstance->Render_Begin(D3DXCOLOR(0.f, 0.f, 1.f, 1.f));
#ifdef  _DEBUG

	m_pImgui_Manager.lock()->Render_Begin();
	m_pImgui_Manager.lock()->Change_Level();
#endif
	m_pGameInstance->Draw();
#ifdef  _DEBUG

	m_pImgui_Manager.lock()->Render_End();
#endif



	m_pGameInstance->Render_End();
	if (NEXT_LEVEL != LEVEL::LEVEL_END)
	{
		if (FAILED(m_pGameInstance->Open_Level(static_cast<_uint>(LEVEL::LEVEL_LOADING)
			, CLevel_Loading::Create(m_pGraphic_Device, NEXT_LEVEL))))
			return E_FAIL;
		NEXT_LEVEL = LEVEL::LEVEL_END;
	}

	return S_OK;
}

HRESULT CMainApp::Ready_DefaultSetting()
{
	m_pGraphic_Device->SetRenderState(D3DRS_LIGHTING, FALSE);

	m_pGraphic_Device->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
	m_pGraphic_Device->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);

	m_pGraphic_Device->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
	m_pGraphic_Device->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
	m_pGraphic_Device->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);

	return S_OK;
}

HRESULT CMainApp::Ready_Prototype_ForStatic()
{



#pragma region Buffer

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_VIBuffer_Rect")
		, CVIBuffer_Rect::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_VIBuffer_ColorRect")
		, CVIBuffer_ColorRect::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_VIBuffer_Fade")
		, CVIBuffer_Fade::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_VIBuffer_Cube"),
		CVIBuffer_Cube::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_VIBuffer_Terrain"),
		CVIBuffer_Terrain::Create(m_pGraphic_Device, 200, 200))))
		return E_FAIL;
#pragma endregion

#pragma region Essential
	// static Level에 Transform Component 추가
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Transform")
		, CTransform::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_BoxCollider")
		, CBoxCollider::Create(m_pGraphic_Device))))
		return E_FAIL;
#pragma endregion

#pragma region Texture

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Terrain"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Terrain/Tile0.jpg"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Texture_Fade")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Fade.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Texture_NumberFont")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Font/Number/Number%d.png"), 12))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Damaged_Effect_Star"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Effects/Damaged_Effect_Star.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Effect_Dust"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Effects/Effect_Dust.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Effect_Damage_Player"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Effects/Damage/Effect_Damage_Player.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Effect_Damage_Monster"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Effects/Damage/Effect_Damage_Monster.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Damage_Font"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Effects/Damage/Font/Damage_Font%d.png"), 10))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_BrokenBlock_Effect")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Objects/Block/BrokenBlockEffect%d.png"), 1))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Effect_Point_Font"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Effects/Point/Point_Font%d.png"), 3))))
		return E_FAIL;
#pragma endregion
#pragma region Cube
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Texture_QuestionBlockBase")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::CUBE
			, TEXT("../Resources/Textures/Tile/cube%d.dds"), 8))))
		return E_FAIL;

	// Sand Cube
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Texture_SandCube")
		, CTexture::Create(m_pGraphic_Device, TEXTURE::CUBE
			, TEXT("../Resources/Textures/Tile/Sand/sand%d.dds"), 31))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Tile"),
		CTexture::Create(m_pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Tile/Tile%d.png"), 22))))
		return E_FAIL;
#pragma endregion

#pragma region ETC
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_CameraParent"),
		CCameraParent::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_Camera"),
		CCamera::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Physics"),
		CPhysics::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Animator2D"),
		CAnimator2D::Create(m_pGraphic_Device))))
		return E_FAIL;


#pragma endregion

#pragma region TITLE

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Title_Shader")
		, CTitleShader::Create(m_pGraphic_Device, TEXT("../Resources/Shader/Title.hlsl")))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_GameObject_Tile_Start_UI"),
		CTitle_StartUI::Create(m_pGraphic_Device))))
		return E_FAIL;

#pragma endregion



#pragma region SHADER

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Shader_Point"),
		CShader_Point::Create(m_pGraphic_Device, TEXT("../Resources/Shader/PointShader.hlsl")))))
		return E_FAIL;

#pragma endregion

	// Static Tile Texture
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_Static_Tile"),
		CStatic_Tile::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_GameObject_Static_Cube")
		, CStatic_Cube::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_GameObject_Collider_Cube")
		, CCollider_Cube::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_GameObject_Dest_Cube")
		, CDest_Cube::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_GameObject_Fade")
		, CFadeInOutUI::Create(m_pGraphic_Device))))
		return E_FAIL;

	// Module
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Module")
		, CModule::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_ScreenToTexture"),
		CScreenToTexture::Create(m_pGraphic_Device))))
		return E_FAIL;

	// Effects
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_EffectObject_Damaged_Effect_Star")
		, CEffect_Star::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_EffectObject_Effect_Dust")
		, CEffect_Monster_Dead::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_EffectObject_Effect_Damage_Player")
		, CEffect_Damage_Player::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_EffectObject_Effect_Damage_Monster")
		, CEffect_Damage_Monster::Create(m_pGraphic_Device))))
		return E_FAIL;
	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_BrokenBlockEffect"),
		CBlockBrokenEffect::Create(m_pGraphic_Device))))
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_EffectObject_Effect_Point"),
		CEffect_Point::Create(m_pGraphic_Device))))
		return E_FAIL;

	return S_OK;

}

HRESULT CMainApp::Ready_Client_Data()
{
	PLAYER_DATA_INFO* pPlayerInfo = new PLAYER_DATA_INFO;
	pPlayerInfo->iMaxHp = 10;
	pPlayerInfo->iHp = 10;
	pPlayerInfo->iCoin = 0;
	pPlayerInfo->iScore = 0;

	if (FAILED(m_pClientInstance->Add_data(TEXT("Player_Data"), CClientData::Create(pPlayerInfo))))
		return E_FAIL;

	return S_OK;
}

HRESULT CMainApp::Start_Level(LEVEL eStartLevelID)
{
	if (FAILED(m_pGameInstance->Open_Level(static_cast<_uint>(LEVEL::LEVEL_LOADING), CLevel_Loading::Create(m_pGraphic_Device, eStartLevelID))))
		return E_FAIL;

	return S_OK;
}

HRESULT CMainApp::Ready_ImguiManager(LPDIRECT3DDEVICE9 pOut)
{
	m_pImgui_Manager = CImgui_Manager::GetInstance(pOut);
	if (auto manager = m_pImgui_Manager.lock())
	{
		return S_OK;
	}
	MSG_BOX(TEXT("Failed to Created : CImgui_Manager"));
	return E_FAIL;
}

HRESULT CMainApp::Ready_Effects()
{
	CBlockBrokenEffect::BLOCK_INFO pBlockDesc;
	pBlockDesc.vPos = _float3(0.f, 0.f, 0.f);
	pBlockDesc.vScale = { 0.3f, 0.3f, 0.3f };

	// 16개 생성.
	for (size_t i = 0; i < 100; i++)
	{
		if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("BrokenBlockEffect"),
			ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_BrokenBlockEffect"), &pBlockDesc)))
			return E_FAIL;
	}

	CEffect_Star::STAR_INFO pDesc;
	pDesc.vPos = _float3(-1.f, 3.f, 0.f);
	for (int i = 0; i < 5; ++i)
	{
		if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("Damaged_Effect_Star"),
			ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_EffectObject_Damaged_Effect_Star"), &pDesc)))
			return E_FAIL;
	}

	CEffect_Monster_Dead::DUST_INFO dDesc;
	for (int i = 0; i < 120; ++i)
	{
		if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("Effect_Dust"),
			ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_EffectObject_Effect_Dust"), &dDesc)))
			return E_FAIL;
	}

	CEffect_Damage_Player::DAMAGE_PLAYER_INFO sDesc;

	for (int i = 0; i < 5; ++i)
	{
		if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("Effect_Damage_Player"),
			ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_EffectObject_Effect_Damage_Player"), &sDesc)))
			return E_FAIL;

		if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("Effect_Damage_Monster"),
			ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_EffectObject_Effect_Damage_Monster"), &sDesc)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CMainApp::REady_FadeInOutSystem()
{
	CFadeInOutUI::FADE_DESC temp;
	temp.eLevel = LEVEL::LEVEL_STATIC;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("FADE SYSTEM"),
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_Fade"), &temp)))
		return E_FAIL;

	return S_OK;
}

void CMainApp::Set_Next_Level(void* pArg)
{
	BASE_DESC* pBaseDesc = static_cast<BASE_DESC*>(pArg);
	if (pBaseDesc == nullptr)
		return;
	NEXT_LEVEL = pBaseDesc->eLevel;
}

CMainApp* CMainApp::Create()
{
	CMainApp* pInstance = new CMainApp();

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX(TEXT("Failed to Created : CMainApp"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CMainApp::Free()
{
	__super::Free();
	m_pClientInstance->Release();
	Safe_Release(m_pClientInstance);
	Safe_Release(m_pGraphic_Device);

	m_pGameInstance->Release_Engine();

	Safe_Release(m_pGameInstance);
}