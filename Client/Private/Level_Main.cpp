
#include"MonsterSpawner.h"
#include"Effect_Star.h"
#include"Effect_Monster_Dead.h"

CLevel_Main::CLevel_Main(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CLevel{ pGraphic_Device }
	, m_eLevel{ LEVEL::LEVEL_MAIN }
{
}

HRESULT CLevel_Main::Initialize()
{
	m_pMonsterSpawner = CMonsterSpawner::Create();

	m_pGameInstance->Publish(m_iLevel, TEXT("Set_Light"));

	if (FAILED(Ready_Layer_Elevator(TEXT("Layer_Elevator"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_JumpPlatform(TEXT("Layer_JumpPlatform"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_CameraParent(TEXT("Layer_CameraParent"))))
		return E_FAIL;

	/*if (FAILED(Ready_Layer_Map("../SaveFile/testmap.bin")))
		return E_FAIL;*/

	if (FAILED(Ready_Layer_Map("../SaveFile/stage1-5.bin")))
		return E_FAIL;

	if (FAILED(Ready_Layer_Door(TEXT("Layer_Door"))))
		return E_FAIL;
#ifdef _DEBUG
#endif
	//if (FAILED(Ready_Layer_Door2(TEXT("Layer_Door2"))))
	//	return E_FAIL;

	if (FAILED(Ready_Layer_Door3(TEXT("Layer_Door3"))))
		return E_FAIL;



	if (FAILED(Ready_Layer_Object(TEXT("Layer_Object"))))
		return E_FAIL;
	if (FAILED(Ready_Sky_Box(TEXT("Layer_Sky"))))
		return E_FAIL;
	//	ParallaxDesc.parallaxFactor = _scroll_factor; //움직임 속도
	//  ParallaxDesc.textureId = _texture_id; // 배경 텍스처 ID
	//  ParallaxDesc.fScale = _fScale; // 배경 스케일
	//  ParallaxDesc.fHeight_offset = _fHeight_offset; // 배경 높이 오프셋

	//배경 글씨
	if (FAILED(Ready_BackGround(TEXT("Layer_BackGround"), -0.1f, 4, 9, 0.2f)))
		return E_FAIL;
	if (FAILED(Ready_BackGround(TEXT("Layer_BackGround"), -0.1f, 6, 9, 0.6f)))
		return E_FAIL;

	//배경 구름
	if (FAILED(Ready_BackGround(TEXT("Layer_BackGround"), -0.2f, 7, 8, 1.4f)))
		return E_FAIL;
	if (FAILED(Ready_BackGround(TEXT("Layer_BackGround"), -0.3f, 8, 8, 0.7f)))
		return E_FAIL;

	if (FAILED(Ready_BackGround(TEXT("Layer_BackGround"), -0.3f, 3, 9, -0.3f)))
		return E_FAIL;

	if (FAILED(Ready_Layer_Player(TEXT("Layer_Mario"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_UI(TEXT("Layer_UI"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Monster(TEXT("Layer_Monster"))))
		return E_FAIL;


	if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("Effect_Point"), ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_EffectObject_Effect_Point"), nullptr)))
		return E_FAIL;


	// 카메라 생성되고 나서. 가능.
	//if (FAILED(Ready_Layer_TitleEffect(TEXT("Title_Effect"))))
	//	return E_FAIL;

	if (FAILED(Play_Sound()))
		return E_FAIL;

	return S_OK;
}

void CLevel_Main::Update(_float fTimeDelta)
{
	if (m_pGameInstance->Get_Input()->GetKeyDown(Alpha5))
	{
		_uint iData = -1;
		m_pGameInstance->Publish(ENUM_CLASS(m_eLevel), TEXT("AddHp"), &iData);
	}

	if (m_pGameInstance->Get_Input()->GetKeyUp(Alpha6))
	{
		_uint iScore = 100;
		m_pGameInstance->Publish(ENUM_CLASS(m_eLevel), TEXT("AddScore"), &iScore);
	}

	if (m_pGameInstance->Get_Input()->GetKeyUp(Alpha7))
	{
		m_pGameInstance->Publish(ENUM_CLASS(m_eLevel), TEXT("AddCoin"));
	}


}

HRESULT CLevel_Main::Render()
{
	SetWindowText(g_hWnd, TEXT("맵 에디터 레벨 입니다"));
	return S_OK;
}

// 시작 시 화면 쪼개짐을 보여주고 끝남. => 우선 1장만 렌더해보자.
HRESULT CLevel_Main::Ready_Layer_TitleEffect(const _wstring& strLayerTag)
{


	CTitle_StartUI::TITLE_UI_DESC eDesc{};
	eDesc.eLevel = LEVEL::LEVEL_STATIC;


	_float startX = -0.9f; // 좌측 여백 5%
	_float endX = +0.9f; // 우측 여백 5%
	_float startY = +0.9f; // 상단 여백 5%
	_float endY = -0.9f; // 하단 여백 5%

	_float totalWidthNDC = endX - startX;   // = 1.8f
	_float totalHeightNDC = startY - endY;   // = 1.8f

	_float cellWidthNDC = totalWidthNDC / 5.f; // = 0.36
	_float cellHeightNDC = totalHeightNDC / 5.f; // = 0.36

	_float fZ = 0.1f;

	for (_uint y = 0; y < 1; ++y)
	{
		for (_uint x = 0; x < 1; ++x)
		{
			/*_float centerX = startX + cellWidthNDC * 0.5f + x * cellWidthNDC;
			_float centerY = startY - cellHeightNDC * 0.5f - y * cellHeightNDC;*/
			_float centerX = startX + cellWidthNDC * 0.5f + 2 * cellWidthNDC;
			_float centerY = startY - cellHeightNDC * 0.5f - 2 * cellHeightNDC;


			CTitle_StartUI::TITLE_UI_DESC eDesc{};
			eDesc.eLevel = LEVEL::LEVEL_STATIC;
			eDesc.vNDC = { centerX, centerY, fZ };

			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(
				ENUM_CLASS(LEVEL::LEVEL_STATIC), strLayerTag,
				ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_Tile_Start_UI"), &eDesc)))
				return E_FAIL;
		}
	}


	return S_OK;
}

HRESULT CLevel_Main::Ready_Layer_JumpPlatform(const _wstring& strLayerTag)
{
	CJumpPlatform::JUMPPALTFORM_DESC eJumpPlaformDesc;

	eJumpPlaformDesc.eLevel = m_eLevel;


	eJumpPlaformDesc.vStartPos = { 23.f, 0.85f, 8.5f };
	eJumpPlaformDesc.vVelocity = { 0.f, 2.f, 0.f };

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_JumpPlatform"), &eJumpPlaformDesc)))
		return E_FAIL;



	eJumpPlaformDesc.vStartPos = { 31.f, 4.f + 0.35f, 8.5f };
	eJumpPlaformDesc.vVelocity = { 0.f, 10.f, 0.f };

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_JumpPlatform"), &eJumpPlaformDesc)))
		return E_FAIL;


	eJumpPlaformDesc.vStartPos = { 48.f, 15.4f + 0.35f, 8.5f };
	eJumpPlaformDesc.vVelocity = { 0.f, 10.f, 0.f };

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_JumpPlatform"), &eJumpPlaformDesc)))
		return E_FAIL;


	return S_OK;
}

HRESULT CLevel_Main::Ready_Layer_Elevator(const _wstring& strLayerTag)
{
	CElevatorGroup::ELEVATORGROUP_DESC eDesc{};
	eDesc.eLevel = m_eLevel;
	eDesc.fRotationTime = 2.f;
	eDesc.vStartPos = { 10.f, 0.f, 0.f };


	_float3 vTranslate = { 50.f, 20.f, 0.f };

	vector<pair<_float3, CElevator::ROTATE_TYPE>> vElevatorInfos = {};
	vElevatorInfos.push_back({ _float3(8.5f + 21.f, 1.5f + 4.5f, 2.f) + vTranslate, CElevator::ROTATE_TYPE::ROTATE_Y });
	vElevatorInfos.push_back({ _float3(11.5f + 21.f, 1.5f + 4.5f, 2.f) + vTranslate, CElevator::ROTATE_TYPE::ROTATE_Y });
	vElevatorInfos.push_back({ _float3(14.5f + 21.f, 1.5f + 4.5f, 2.f) + vTranslate, CElevator::ROTATE_TYPE::ROTATE_Y });
	vElevatorInfos.push_back({ _float3(16.f + 21.f, 3.f + 4.5f, 2.f) + vTranslate, CElevator::ROTATE_TYPE::ROTATE_X });
	vElevatorInfos.push_back({ _float3(17.5f + 21.f, 4.5f + 4.5f, 2.f) + vTranslate, CElevator::ROTATE_TYPE::ROTATE_Y });
	vElevatorInfos.push_back({ _float3(20.5f + 21.f, 4.5f + 4.5f, 2.f) + vTranslate, CElevator::ROTATE_TYPE::ROTATE_Y });



	/*vElevatorInfos.push_back({ _float3(10.0f + 23.f, 3.0f + 5.f, 2.f), CElevator::ROTATE_TYPE::ROTATE_X });*/


	vector<_float3> vElevatorSpotInfos = {};
	vElevatorSpotInfos.push_back(_float3(7.f + 21.f, 1.5f + 4.5f, 2.1f) + vTranslate);
	vElevatorSpotInfos.push_back(_float3(22.f + 21.f, 4.5f + 4.5f, 2.1f) + vTranslate);
	//vElevatorSpotInfos.push_back({ 13.f + 21.f, 4.5f + 4.5f, 2.1f });

	eDesc.vElevatorInfos = vElevatorInfos;
	eDesc.vElevatorSpotInfos = vElevatorSpotInfos;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_ElevatorGroup"), &eDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Main::Ready_Layer_Camera(const _wstring& strLayerTag)
{
	CCamera::CAMERA_DESC			CameraDesc{};
	CameraDesc.vEye = _float3(0.f, 0.f, -10.f);
	CameraDesc.vAt = _float3(0.f, 0.f, 0.f);
	CameraDesc.fFovy = D3DXToRadian(60.0f);
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 100.f;
	CameraDesc.fSpeedPerSec = 10.f;
	CameraDesc.fRotationPerSec = D3DXToRadian(90.0f);
	CameraDesc.fMouseSensor = 0.1f;


	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MAIN), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_Camera"), &CameraDesc)))
		return E_FAIL;
	return S_OK;
}

HRESULT CLevel_Main::Ready_Layer_Map(const string& filepath)
{
	m_pTile_Loader = CTile_Loader::Create();
	if (m_pTile_Loader == nullptr)
	{
		MSG_BOX(TEXT("Failed to Create Tile_Loader"));
		return E_FAIL;
	}

	m_pTile_Loader->Load_Tile(filepath, LEVEL::LEVEL_MAIN);
	m_pMonsterSpawner->Save_filepath(filepath, LEVEL::LEVEL_MAIN);
	return S_OK;
}
HRESULT CLevel_Main::Ready_Layer_Door(const _wstring& strLayerTag)
{
	CDoor::DOOR_DESC eDoorDesc;

	eDoorDesc.eLevel = LEVEL::LEVEL_MAIN;

	//eDoorDesc.vPos = { 5.f, 1.4f, 5.2f };
	eDoorDesc.vPos = { 140.f, 20.f + 1.4f, 5.2f };
	eDoorDesc.next_level = LEVEL::LEVEL_MAIN2;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MAIN), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_MAIN), TEXT("Prototype_GameObject_Door"), &eDoorDesc)))
		return E_FAIL;
	return S_OK;
}

HRESULT CLevel_Main::Ready_Layer_Door2(const _wstring& strLayerTag)
{
	CDoor::DOOR_DESC eDoorDesc;

	eDoorDesc.eLevel = LEVEL::LEVEL_MAIN;

	eDoorDesc.vPos = { 5.f, 1.4f, 5.2f };
	//eDoorDesc.vPos = { 140.f, 20.f + 1.4f, 5.2f };
	eDoorDesc.next_level = LEVEL::LEVEL_MAIN2;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MAIN), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_MAIN), TEXT("Prototype_GameObject_Door"), &eDoorDesc)))
		return E_FAIL;
	return S_OK;
}

HRESULT CLevel_Main::Ready_Layer_Door3(const _wstring& strLayerTag)
{
	CDoor::DOOR_DESC eDoorDesc;

	eDoorDesc.eLevel = LEVEL::LEVEL_MAIN;

	eDoorDesc.vPos = { 10.f, 1.4f, 5.2f };
	//eDoorDesc.vPos = { 140.f, 20.f + 1.4f, 5.2f };
	eDoorDesc.next_level = LEVEL::LEVEL_MAIN3;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MAIN), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_MAIN), TEXT("Prototype_GameObject_Door"), &eDoorDesc)))
		return E_FAIL;
	return S_OK;
}

HRESULT CLevel_Main::Ready_Layer_Player(const _wstring& strLayerTag)
{
	CMario::MARIO_DESC eMarioDesc{};

	eMarioDesc.eLevel = m_eLevel;

	eMarioDesc.vecPartsDesc = vector<CMario::MARIO_PARTDESC>();
	eMarioDesc.vecPartsDesc.reserve(8);

	eMarioDesc.vecPartsDesc.push_back({ CMario::MarioBodyParts::Body, TEXT("MarioPart_Body"), _float3(0.f, 0.f, 0.f) });
	eMarioDesc.vecPartsDesc.push_back({ CMario::MarioBodyParts::Head, TEXT("MarioPart_Head"), _float3(0.f, 0.4f, 0.f) });
	eMarioDesc.vecPartsDesc.push_back({ CMario::MarioBodyParts::Arm_Left, TEXT("MarioPart_Arm_Left"), _float3(0.16f, 0.f, 0.f) });
	eMarioDesc.vecPartsDesc.push_back({ CMario::MarioBodyParts::Arm_Right, TEXT("MarioPart_Arm_Right"), _float3(-0.1f, 0.f, 0.f) });
	eMarioDesc.vecPartsDesc.push_back({ CMario::MarioBodyParts::Hand_Left, TEXT("MarioPart_Hand_Left"), _float3(0.15f, -0.06f, 0.f) });
	eMarioDesc.vecPartsDesc.push_back({ CMario::MarioBodyParts::Hand_Right, TEXT("MarioPart_Hand_Right"), _float3(-0.1f, -0.06f, 0.f) });
	eMarioDesc.vecPartsDesc.push_back({ CMario::MarioBodyParts::Foot_Right, TEXT("MarioPart_Foot_Right"), _float3(-0.07f, -0.22f, 0.f) });
	eMarioDesc.vecPartsDesc.push_back({ CMario::MarioBodyParts::Foot_Left, TEXT("MarioPart_Foot_Left"), _float3(0.06f, -0.22f, 0.f) });

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MAIN), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_MAIN), TEXT("Prototype_GameObject_Mario"), &eMarioDesc)))
		return E_FAIL;

	m_pMario = m_pGameInstance->Get_GameObject(ENUM_CLASS(m_eLevel), TEXT("Layer_Mario"));
	Safe_AddRef(m_pMario);
	return S_OK;
}

HRESULT CLevel_Main::Ready_Layer_Monster(const _wstring& strLayerTag)
{
	_float XMin{}, XMax{}, Y;
	_float ZMin{ 1.f }, ZMax{ 8.f };
	//x 5 ~ 22 Y 1.2
	XMin = 8.f;
	XMax = 20.f;
	Y = 3.f;
	for (int i = 0; i < 2; ++i) {
		if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag, false)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;
	}

	//x 26 Y 5 Z 10 Cleft 1

	if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(27.f, 6.f, 10.f), m_eLevel, strLayerTag)))
		return E_FAIL;
	// x 46 y 14 any two

	if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3(45.2f, 14.f, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag, false)))
		return E_FAIL;

	//if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(46.f, 14.f, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
	//	return E_FAIL;
	//x 51 ~84 Y 21

	XMin = 51.f;
	XMax = 84.f;
	Y = 21.f;
	for (int i = 0; i < 2; ++i) {
		if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag, false)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;
	}
	//x 94 ~ 108 Y 21
	XMin = 94.f;
	XMax = 108.f;
	Y = 21.f;
	for (int i = 0; i < 3; ++i) {
		if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag, false)))
			return E_FAIL;
	}
	// x 120 y 21 z 0 Cleft 1
	if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(120.f, 21.f, 0.f), m_eLevel, strLayerTag)))
		return E_FAIL;
	// X 138 ~ 140 Y 21 any one
	XMin = 138.f;
	XMax = 140.f;
	Y = 21.f;
	if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag, false)))
		return E_FAIL;
	return S_OK;
}

HRESULT CLevel_Main::Ready_Layer_UI(const _wstring& strLayerTag)
{
	CPlayerUIGroup::PLAYERUIGROUP_DESC eDesc{};
	eDesc.eLevel = LEVEL::LEVEL_MAIN;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MAIN), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_MAIN), TEXT("Prototype_GameObject_PlayerUIGroup"), &eDesc)))
		return E_FAIL;

	CSkill_Group::SKILL_GROUP_DESC skillDesc{};
	skillDesc.eLevel = LEVEL::LEVEL_MAIN;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MAIN), TEXT("Skill_Group"),
		ENUM_CLASS(LEVEL::LEVEL_MAIN), TEXT("Prototype_GameObject_Skill_Group"), &skillDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Main::Ready_Layer_Object(const _wstring& strLayerTag)
{
	return S_OK;
}

HRESULT CLevel_Main::Ready_Layer_CameraParent(const _wstring& strLayerTag)
{
	CCameraParent::CAMERAPARENTDESC camPDesc;
	camPDesc.eLevel = LEVEL::LEVEL_MAIN;

	CGameObject* camObj = m_pGameInstance->Get_GameObject(ENUM_CLASS(LEVEL::LEVEL_MAIN), TEXT("Layer_Camera"));

	if (camObj)
	{
		camPDesc.camera = dynamic_cast<CCamera*>(camObj);
		camPDesc.camTransform = dynamic_cast<CTransform*>(camObj->Get_Component(L"Com_Transform"));
	}
	else
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MAIN), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_CameraParent"), &camPDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Main::Ready_Layer_Monster_Late(const _wstring& strLayerTag)
{
	for (_uint i = 0; i < 3; ++i)
	{
		if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3((i + 1) * 10.f + 2010.f, 30.f,
			m_pGameInstance->Rand(0.f, 9.f)), m_eLevel, strLayerTag, false)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3((i + 1) * 10.f + 2031.f, 30.f,
			m_pGameInstance->Rand(-0.f, 9.f)), m_eLevel, strLayerTag, false)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3((i + 1) * 10.f + 2070.f, 14.f,
			m_pGameInstance->Rand(-0.f, 9.f)), m_eLevel, strLayerTag, false)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3((i + 1) * 10.f + 2070.f, 20.f,
			m_pGameInstance->Rand(-0.f, 9.f)), m_eLevel, strLayerTag, false)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3((i + 1) * 10.f + 2070.f, 8.f,
			m_pGameInstance->Rand(-0.f, 9.f)), m_eLevel, strLayerTag, false)))
			return E_FAIL;

	}

	for (_uint i = 0; i < 3; ++i)
	{
		if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(i * 5.f + 2005.f, 20.f,
			m_pGameInstance->Rand(-0.f, 9.f)), m_eLevel, strLayerTag)))
			return E_FAIL;
		if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(i * 5.f + 2035.f, 30.f,
			m_pGameInstance->Rand(-0.f, 9.f)), m_eLevel, strLayerTag)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(i * 5.f + 2070.f, 30.f,
			m_pGameInstance->Rand(-0.f, 9.f)), m_eLevel, strLayerTag)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(i * 5.f + 2070.f, 17.f,
			m_pGameInstance->Rand(-0.f, 9.f)), m_eLevel, strLayerTag)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(i * 5.f + 2070.f, 7.f,
			m_pGameInstance->Rand(-0.f, 9.f)), m_eLevel, strLayerTag)))
			return E_FAIL;
	}

	for (_uint i = 0; i < 3; ++i)
	{
		if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(i * 4.f + 2020.f, 20.f,
			m_pGameInstance->Rand(-0.f, 9.f)), m_eLevel, strLayerTag)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(i * 4.f + 2035.f, 30.f,
			m_pGameInstance->Rand(-0.f, 9.f)), m_eLevel, strLayerTag)))
			return E_FAIL;



		if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(i * 4.f + 2070.f, 30.f,
			m_pGameInstance->Rand(-0.f, 9.f)), m_eLevel, strLayerTag)))
			return E_FAIL;



		if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(i * 4.f + 2070.f, 17.f,
			m_pGameInstance->Rand(-0.f, 9.f)), m_eLevel, strLayerTag)))
			return E_FAIL;
		if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(i * 4.f + 2070.f, 8.f,
			m_pGameInstance->Rand(-0.f, 9.f)), m_eLevel, strLayerTag)))
			return E_FAIL;
	}
	return S_OK;
}

HRESULT CLevel_Main::Ready_Sky_Box(const _wstring& strLayerTag)
{
	CSky::SKY_INFO pDesc{};
	pDesc.eLevel = m_eLevel;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MAIN), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_MAIN), TEXT("Prototype_GameObject_Sky"), &pDesc)))
		return E_FAIL;
	return S_OK;
}

HRESULT CLevel_Main::Ready_BackGround(const _wstring& strLayerTag, const float& _scroll_factor, const int& _texture_id, _float _fScale, _float _fHeight_offset)
{
	CBackground_Parallax::ParallaxBackgroundDesc ParallaxDesc{};
	ParallaxDesc.eLevel = LEVEL::LEVEL_MAIN;
	ParallaxDesc.parallaxFactor = _scroll_factor; //움직임 속도
	ParallaxDesc.textureId = _texture_id; // 배경 텍스처 ID
	ParallaxDesc.fScale = _fScale; // 배경 스케일
	ParallaxDesc.fHeight_offset = _fHeight_offset; // 배경 높이 오프셋

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MAIN), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_MAIN), TEXT("Prototype_GameObject_ParallaxBackGround"), &ParallaxDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Main::Ready_Layer_Fade(const _wstring& strLayerTag)
{
	CFadeInOutUI::FADE_DESC eFadeDesc{};
	eFadeDesc.eLevel = LEVEL::LEVEL_MAIN;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MAIN), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_Fade"), &eFadeDesc)))
		return E_FAIL;
	return S_OK;
}

HRESULT CLevel_Main::Ready_Effects(const _wstring& strEffectName)
{
	CBlockBrokenEffect::BLOCK_INFO pBlockDesc;
	pBlockDesc.vPos = _float3(0.f, 0.f, 0.f);
	pBlockDesc.eLevel = m_eLevel;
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
	pDesc.eLevel = m_eLevel;
	for (int i = 0; i < 5; ++i)
	{
		if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("Damaged_Effect_Star"),
			ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_EffectObject_Damaged_Effect_Star"), &pDesc)))
			return E_FAIL;
	}

	CEffect_Monster_Dead::DUST_INFO dDesc;
	dDesc.eLevel = m_eLevel;
	for (int i = 0; i < 30; ++i)
	{
		if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("Effect_Dust"),
			ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_EffectObject_Effect_Dust"), &dDesc)))
			return E_FAIL;
	}

	CEffect_Damage_Player::DAMAGE_PLAYER_INFO sDesc;
	sDesc.eLevel = m_eLevel;

	for (int i = 0; i < 5; ++i)
	{
		if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("Effect_Damage_Player"),
			ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_EffectObject_Effect_Damage_Player"), &dDesc)))
			return E_FAIL;

		if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("Effect_Damage_Monster"),
			ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_EffectObject_Effect_Damage_Monster"), &dDesc)))
			return E_FAIL;
	}


	return S_OK;
}

HRESULT CLevel_Main::Play_Sound()
{
	m_pGameInstance->PlayBGM(L"Stage_1_Bgm.mp3", 0.25f);
	// m_pGameInstance->PlayEffectSound(L"Stage_1_Bgm.mp3", CHANNELID::SOUND_JUMP, 0.5f);
	return S_OK;
}

CLevel_Main* CLevel_Main::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CLevel_Main* pInstance = new CLevel_Main(pGraphic_Device);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX(TEXT("Failed to Created : CLevel_Main"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CLevel_Main::Free()
{
	__super::Free();
	Safe_Release(m_pMonsterSpawner);
	Safe_Release(m_pMario);
}
