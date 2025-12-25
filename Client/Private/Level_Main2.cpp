#include "Level_Main2.h"

CLevel_Main2::CLevel_Main2(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CLevel(pGraphic_Device), m_eLevel{ LEVEL::LEVEL_MAIN2 }
{
}

HRESULT CLevel_Main2::Initialize()
{
	m_pMonsterSpawner = CMonsterSpawner::Create();

	// 밝아져라 
	m_pGameInstance->Publish(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Set_Light"));


	// Set Camera
	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_CameraParent(TEXT("Layer_CameraParent"))))
		return E_FAIL;

	if (FAILED(Ready_Sky_Box(TEXT("Layer_Sky"))))
		return E_FAIL;

	if (FAILED(Ready_BackGround(TEXT("Layer_BackGround"), -0.1f, 0, 15.f, 2.f)))
		return E_FAIL;

	if (FAILED(Ready_BackGround(TEXT("Layer_BackGround"), -0.2f, 1, 15.f, 2.f)))
		return E_FAIL;

	if (FAILED(Ready_BackGround(TEXT("Layer_BackGround"), -0.3f, 2, 15.f, 2.f)))
		return E_FAIL;

	// Set Map
	if (FAILED(Ready_Layer_Map("../SaveFile/stage2.bin")))
		return E_FAIL;
	if (FAILED(Ready_Layer_JumpPlatform(TEXT("Layer_JumpPlatform"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Door(TEXT("Layer_Door"))))
		return E_FAIL;

	// Set Player
	if (FAILED(Ready_Layer_Player(TEXT("Layer_Mario"))))
		return E_FAIL;
	if (FAILED(Ready_Layer_Monster(TEXT("Layer_Monster"))))
		return E_FAIL;
	// Set UI
	if (FAILED(Ready_Layer_UI(TEXT("Layer_UI"))))
		return E_FAIL;
	/*if (FAILED(Ready_Effects(TEXT("Effcts"))))
		return E_FAIL;*/
	if (FAILED(Play_Sound()))
		return E_FAIL;
	return S_OK;
}

void CLevel_Main2::Update(_float fTimeDelta)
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

HRESULT CLevel_Main2::Render()
{
	SetWindowText(g_hWnd, TEXT("레벨 2 입니다"));
	return S_OK;
}

HRESULT CLevel_Main2::Ready_Layer_Elevator(const _wstring& strLayerTag)
{
	CElevatorGroup::ELEVATORGROUP_DESC eDesc{};
	eDesc.eLevel = m_eLevel;
	eDesc.fRotationTime = 2.f;
	eDesc.vStartPos = { 10.f, 0.f, 0.f };

	vector<pair<_float3, CElevator::ROTATE_TYPE>> vElevatorInfos = {};
	vElevatorInfos.push_back({ _float3(8.5f + 21.f, 1.5f + 4.5f, 2.f), CElevator::ROTATE_TYPE::ROTATE_Y });
	vElevatorInfos.push_back({ _float3(11.5f + 21.f, 1.5f + 4.5f, 2.f), CElevator::ROTATE_TYPE::ROTATE_Y });
	vElevatorInfos.push_back({ _float3(14.5f + 21.f, 1.5f + 4.5f, 2.f), CElevator::ROTATE_TYPE::ROTATE_Y });
	vElevatorInfos.push_back({ _float3(16.f + 21.f, 3.f + 4.5f, 2.f), CElevator::ROTATE_TYPE::ROTATE_X });
	vElevatorInfos.push_back({ _float3(17.5f + 21.f, 4.5f + 4.5f, 2.f), CElevator::ROTATE_TYPE::ROTATE_Y });
	vElevatorInfos.push_back({ _float3(20.5f + 21.f, 4.5f + 4.5f, 2.f), CElevator::ROTATE_TYPE::ROTATE_Y });



	/*vElevatorInfos.push_back({ _float3(10.0f + 23.f, 3.0f + 5.f, 2.f), CElevator::ROTATE_TYPE::ROTATE_X });*/


	vector<_float3> vElevatorSpotInfos = {};
	vElevatorSpotInfos.push_back({ 7.f + 21.f, 1.5f + 4.5f, 2.1f });
	vElevatorSpotInfos.push_back({ 22.f + 21.f, 4.5f + 4.5f, 2.1f });
	//vElevatorSpotInfos.push_back({ 13.f + 21.f, 4.5f + 4.5f, 2.1f });

	eDesc.vElevatorInfos = vElevatorInfos;
	eDesc.vElevatorSpotInfos = vElevatorSpotInfos;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_ElevatorGroup"), &eDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Main2::Ready_Layer_JumpPlatform(const _wstring& strLayerTag)
{
	CJumpPlatform::JUMPPALTFORM_DESC eJumpPlaformDesc;

	eJumpPlaformDesc.eLevel = m_eLevel;


	eJumpPlaformDesc.vStartPos = { 103.f, 1.f, 4.f };
	eJumpPlaformDesc.vVelocity = { 0.f, 10.f, 0.f };

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_JumpPlatform"), &eJumpPlaformDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Main2::Ready_Layer_Camera(const _wstring& strLayerTag)
{
	CCamera::CAMERA_DESC			CameraDesc{};
	CameraDesc.vEye = _float3(0.f, 0.f, -5.f);
	CameraDesc.vAt = _float3(0.f, 0.f, 0.f);
	CameraDesc.fFovy = D3DXToRadian(60.0f);
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 100.f;
	CameraDesc.fSpeedPerSec = 10.f;
	CameraDesc.fRotationPerSec = D3DXToRadian(90.0f);
	CameraDesc.fMouseSensor = 0.1f;


	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_Camera"), &CameraDesc)))
		return E_FAIL;
	return S_OK;
}

HRESULT CLevel_Main2::Ready_Layer_Map(const string& filepath)
{
	m_pTile_Loader = CTile_Loader::Create();
	if (m_pTile_Loader == nullptr)
	{
		MSG_BOX(TEXT("Failed to Create Tile_Loader"));
		return E_FAIL;
	}

	m_pTile_Loader->Load_Tile(filepath, m_eLevel);
	m_pMonsterSpawner->Save_filepath(filepath, m_eLevel);
	return S_OK;
}

HRESULT CLevel_Main2::Ready_Layer_Player(const _wstring& strLayerTag)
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

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_Mario"), &eMarioDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Main2::Ready_Layer_Monster(const _wstring& strLayerTag)
{
	_float XMin{}, XMax{}, Y;
	_float ZMin{ 1.f }, ZMax{ 8.f };
	//x 5 ~ 29 Y 6
	XMin = 5.f;
	XMax = 14.f;
	Y = 6.f;
	for (int i = 0; i < 1; ++i) {
		if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag, false)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;
	}

	XMin = 24.f;
	XMax = 29.f;
	Y = 6.f;
	for (int i = 0; i < 1; ++i) {
		if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag, false)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;
	}

	//x 32 ~ 40 Y 22
	XMin = 32.f;
	XMax = 40.f;
	Y = 22.f;
	for (int i = 0; i < 2; ++i) {
		if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag, false)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;
	}
	//x 54 Y 22 Cleft 1마리
	if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(m_pGameInstance->Rand(53.f, 55.f), 22.f, m_pGameInstance->Rand(0.f, 2.f)), m_eLevel, strLayerTag)))
		return E_FAIL;
	//x 68 ~ 81 Y 21
	XMin = 68.f;
	XMax = 81.f;
	Y = 21.f;
	for (int i = 0; i < 2; ++i) {
		if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag, false)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;
	}
	//Y 10
	Y = 10.f;
	for (int i = 0; i < 3; ++i) {
		if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag, false)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;
	}
	//Y 2
	Y = 2.f;
	for (int i = 0; i < 3; ++i) {
		if (FAILED(m_pMonsterSpawner->Spawn_Koopa(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag, false)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Goomba(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;

		if (FAILED(m_pMonsterSpawner->Spawn_Cleft(_float3(m_pGameInstance->Rand(XMin, XMax), Y, m_pGameInstance->Rand(ZMin, ZMax)), m_eLevel, strLayerTag)))
			return E_FAIL;
	}
	return S_OK;
}

HRESULT CLevel_Main2::Ready_Layer_UI(const _wstring& strLayerTag)
{
	CPlayerUIGroup::PLAYERUIGROUP_DESC eDesc{};
	eDesc.eLevel = m_eLevel;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_PlayerUIGroup"), &eDesc)))
		return E_FAIL;

	CSkill_Group::SKILL_GROUP_DESC skillDesc{};
	skillDesc.eLevel = m_eLevel;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), TEXT("Skill_Group"),
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_Skill_Group"), &skillDesc)))
		return E_FAIL;
	return S_OK;
}

HRESULT CLevel_Main2::Ready_Layer_Object(const _wstring& strLayerTag)
{
	return S_OK;
}

HRESULT CLevel_Main2::Ready_Layer_CameraParent(const _wstring& strLayerTag)
{
	CCameraParent::CAMERAPARENTDESC camPDesc;
	camPDesc.eLevel = m_eLevel;

	CGameObject* camObj = m_pGameInstance->Get_GameObject(ENUM_CLASS(m_eLevel), TEXT("Layer_Camera"));

	if (camObj)
	{
		camPDesc.camera = dynamic_cast<CCamera*>(camObj);
		camPDesc.camTransform = dynamic_cast<CTransform*>(camObj->Get_Component(L"Com_Transform"));
	}
	else
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_CameraParent"), &camPDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Main2::Ready_Layer_Monster_Late(const _wstring& strLayerTag)
{
	return S_OK;
}

HRESULT CLevel_Main2::Ready_Layer_Door(const _wstring& strLayerTag)
{
	CDoor::DOOR_DESC eDoorDesc;

	eDoorDesc.eLevel = m_eLevel;

	eDoorDesc.vPos = { 109.f, 9.4f, 5.2f };
	eDoorDesc.next_level = LEVEL::LEVEL_MAIN3;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_Door"), &eDoorDesc)))
		return E_FAIL;
	return S_OK;
}

HRESULT CLevel_Main2::Ready_Sky_Box(const _wstring& strLayerTag)
{
	CSky::SKY_INFO pDesc{};
	pDesc.eLevel = m_eLevel;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_Sky"), &pDesc)))
		return E_FAIL;
	return S_OK;
}

HRESULT CLevel_Main2::Ready_BackGround(const _wstring& strLayerTag, const float& _scroll_factor, const int& _texture_id, _float _fScale, _float _fHeight_offset)
{
	CBackground_Parallax::ParallaxBackgroundDesc ParallaxDesc{};
	ParallaxDesc.eLevel = m_eLevel;
	ParallaxDesc.parallaxFactor = _scroll_factor; //움직임 속도
	ParallaxDesc.textureId = _texture_id; // 배경 텍스처 ID
	ParallaxDesc.fScale = _fScale; // 배경 스케일
	ParallaxDesc.fHeight_offset = _fHeight_offset; // 배경 높이 오프셋

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_ParallaxBackGround"), &ParallaxDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Main2::Ready_Effects(const _wstring& strEffectName)
{
	//CBlockBrokenEffect::BLOCK_INFO pBlockDesc;
	//pBlockDesc.vPos = _float3(0.f, 0.f, 0.f);
	//pBlockDesc.eLevel = m_eLevel;
	//pBlockDesc.vScale = { 0.3f, 0.3f, 0.3f };

	//// 16개 생성.
	//for (size_t i = 0; i < 100; i++)
	//{
	//	if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("BrokenBlockEffect"),
	//		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_BrokenBlockEffect"), &pBlockDesc)))
	//		return E_FAIL;
	//}

	//CEffect_Star::STAR_INFO pDesc;
	//pDesc.vPos = _float3(-1.f, 3.f, 0.f);
	//pDesc.eLevel = m_eLevel;
	//for (int i = 0; i < 5; ++i)
	//{
	//	if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("Damaged_Effect_Star"),
	//		ENUM_CLASS(m_eLevel), TEXT("Prototype_EffectObject_Damaged_Effect_Star"), &pDesc)))
	//		return E_FAIL;
	//}

	//CEffect_Monster_Dead::DUST_INFO dDesc;
	//dDesc.eLevel = m_eLevel;
	//for (int i = 0; i < 30; ++i)
	//{
	//	if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("Effect_Dust"),
	//		ENUM_CLASS(m_eLevel), TEXT("Prototype_EffectObject_Effect_Dust"), &dDesc)))
	//		return E_FAIL;
	//}

	//CEffect_Damage_Player::DAMAGE_PLAYER_INFO sDesc;
	//sDesc.eLevel = m_eLevel;

	//for (int i = 0; i < 5; ++i)
	//{
	//	if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("Effect_Damage_Player"),
	//		ENUM_CLASS(m_eLevel), TEXT("Prototype_EffectObject_Effect_Damage_Player"), &dDesc)))
	//		return E_FAIL;

	//	if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("Effect_Damage_Monster"),
	//		ENUM_CLASS(m_eLevel), TEXT("Prototype_EffectObject_Effect_Damage_Monster"), &dDesc)))
	//		return E_FAIL;
	//}


	return S_OK;
}

HRESULT CLevel_Main2::Play_Sound()
{
	m_pGameInstance->PlayBGM(L"Stage_2_Bgm.mp3", 0.25f);
	return S_OK;
}

CLevel_Main2* CLevel_Main2::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CLevel_Main2* pInstance = new CLevel_Main2(pGraphic_Device);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX(TEXT("Failed to Created : CLevel_Main2"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CLevel_Main2::Free()
{
	__super::Free();
	Safe_Release(m_pMonsterSpawner);
}
