#include "Level_ObjectEdit.h"

CLevel_ObjectEdit::CLevel_ObjectEdit(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CLevel{ pGraphic_Device }
	, m_eLevel{ LEVEL::LEVEL_OBJECTEDIT }
{
}


HRESULT CLevel_ObjectEdit::Initialize()
{
	if (FAILED(Ready_Layer_Elevator(TEXT("Layer_Elevator"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Door(TEXT("Layer_Door"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_JumpPlatform(TEXT("Layer_JumpPlatform"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_QuestionBlock(TEXT("Layer_QuestionBlock"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_NormalBlock(TEXT("Layer_NormalBlock"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_BrokenBlock(TEXT("Layer_BrokenBlock"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_BrokenBlock_Effects(TEXT("Layer_BrokenBlock_Effect"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_CameraParent(TEXT("Layer_CameraParent"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Mario(TEXT("Layer_Mario"))))
		return E_FAIL;

	//Player 생성 이후. 필수.
	if (FAILED(Ready_Layer_PlayerUI(TEXT("Layer_UI"))))
		return E_FAIL;


	return S_OK;
}

void CLevel_ObjectEdit::Update(_float fTimeDelta)
{

}

HRESULT CLevel_ObjectEdit::Render()
{
	return S_OK;
}

HRESULT CLevel_ObjectEdit::Ready_Layer_Elevator(const _wstring& strLayerTag)
{
	CElevatorGroup::ELEVATORGROUP_DESC eDesc{};
	eDesc.eLevel = LEVEL::LEVEL_OBJECTEDIT;
	eDesc.fRotationTime = 2.f;
	eDesc.vStartPos = { 10.f, 0.f, 0.f };

	vector<pair<_float3, CElevator::ROTATE_TYPE>> vElevatorInfos = {};
	vElevatorInfos.push_back({ _float3(8.5f, 1.5f, 2.f), CElevator::ROTATE_TYPE::ROTATE_Y });
	vElevatorInfos.push_back({ _float3(10.0f, 3.0f, 2.f), CElevator::ROTATE_TYPE::ROTATE_X });
	vElevatorInfos.push_back({ _float3(11.5f, 4.5f, 2.f), CElevator::ROTATE_TYPE::ROTATE_Y });

	vector<_float3> vElevatorSpotInfos = {};
	vElevatorSpotInfos.push_back({ 7.f, 1.5f, 2.1f });
	vElevatorSpotInfos.push_back({ 13.f, 4.5f, 2.1f });

	eDesc.vElevatorInfos = vElevatorInfos;
	eDesc.vElevatorSpotInfos = vElevatorSpotInfos;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Prototype_GameObject_ElevatorGroup"), &eDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_ObjectEdit::Ready_Layer_Door(const _wstring& strLayerTag)
{
	STATIC_TILE_DESC eDoorDesc;

	eDoorDesc.eLevel = LEVEL::LEVEL_OBJECTEDIT;

	eDoorDesc.vPos = { 10.f, -0.6f, 2.f };

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Prototype_GameObject_Door"), &eDoorDesc)))
		return E_FAIL;
	return S_OK;
}


HRESULT CLevel_ObjectEdit::Ready_Layer_JumpPlatform(const _wstring& strLayerTag)
{
	CJumpPlatform::JUMPPALTFORM_DESC eJumpPlaformDesc;

	eJumpPlaformDesc.eLevel = LEVEL::LEVEL_OBJECTEDIT;

	eJumpPlaformDesc.vStartPos = { -2.f, 1.5f, 0.f };

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Prototype_GameObject_JumpPlatform"), &eJumpPlaformDesc)))
		return E_FAIL;

	for (size_t i = 0; i < 5; i++)
	{
		eJumpPlaformDesc.vStartPos.x -= 2.f;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
			ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Prototype_GameObject_JumpPlatform"), &eJumpPlaformDesc)))
			return E_FAIL;
	}


	return S_OK;
}

HRESULT CLevel_ObjectEdit::Ready_Layer_QuestionBlock(const _wstring& strLayerTag)
{
	STATIC_TILE_DESC eQuestionBlockDesc;

	eQuestionBlockDesc.eLevel = LEVEL::LEVEL_OBJECTEDIT;
	eQuestionBlockDesc.vScale = { 0.6f, 0.6f, 0.6f };
	eQuestionBlockDesc.vPos = { -1.f, 3.5f, 2.f };
	eQuestionBlockDesc.iIndex = static_cast<_uint>(CItemObject::ITEMTYPE::ITEM_COIN);

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Prototype_GameObject_QusetionBlock"), &eQuestionBlockDesc)))
		return E_FAIL;

	for (size_t i = 0; i < 5; i++)
	{
		eQuestionBlockDesc.vPos = { -2.f + 2.5f * i, 5.f, 2.f };
		eQuestionBlockDesc.iIndex = static_cast<_uint>(CItemObject::ITEMTYPE::ITEM_COIN);
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
			ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Prototype_GameObject_QusetionBlock"), &eQuestionBlockDesc)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_ObjectEdit::Ready_Layer_NormalBlock(const _wstring& strLayerTag)
{
	STATIC_TILE_DESC eNormalBlockDesc;

	eNormalBlockDesc.eLevel = LEVEL::LEVEL_OBJECTEDIT;
	eNormalBlockDesc.vPos = { 0.f, 1.f, 0.f };
	eNormalBlockDesc.vScale = { 0.6f, 0.6f, 0.6f };

	eNormalBlockDesc.vPos = { 7.f, 0.7f, 2.1f };
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Prototype_GameObject_NormalBlock"), &eNormalBlockDesc)))
		return E_FAIL;

	for (size_t i = 0; i < 10; i++)
	{
		for (size_t j = 0; j < 10; j++)
		{
			eNormalBlockDesc.vPos = { -1.f + i * eNormalBlockDesc.vScale.x , 0.f, 0.f + j * eNormalBlockDesc.vScale.z };
			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
				ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Prototype_GameObject_NormalBlock"), &eNormalBlockDesc)))
				return E_FAIL;

		}
	}

	for (size_t i = 0; i < 10; i++)
	{
		eNormalBlockDesc.vPos = { 2.f + 0.6f * i, 4.0f, 2.1f };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
			ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Prototype_GameObject_NormalBlock"), &eNormalBlockDesc)))
			return E_FAIL;

	}


	for (size_t i = 0; i < 15; i++)
	{
		eNormalBlockDesc.vPos = { 4.f + i * eNormalBlockDesc.vScale.x, -1.8f, i * eNormalBlockDesc.vScale.z };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
			ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Prototype_GameObject_NormalBlock"), &eNormalBlockDesc)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_ObjectEdit::Ready_Layer_BrokenBlock(const _wstring& strLayerTag)
{
	STATIC_TILE_DESC eBrokenBlockDesc;

	eBrokenBlockDesc.eLevel = LEVEL::LEVEL_OBJECTEDIT;
	eBrokenBlockDesc.vScale = { 0.6f, 0.6f, 0.6f };

	/*for (_uint i = 0; i < 10; i++)
	{
		eBrokenBlockDesc.vPos = { 2.f + 0.6f * i, 3.f, 2.1f };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
			ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Prototype_GameObject_BrokenBlock"), &eBrokenBlockDesc)))
			return E_FAIL;
	}*/

	eBrokenBlockDesc.vPos = { 2.f, 6.f, 2.1f };
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Prototype_GameObject_BrokenBlock"), &eBrokenBlockDesc)))
		return E_FAIL;
  
	return S_OK;
}

HRESULT CLevel_ObjectEdit::Ready_Layer_BrokenBlock_Effects(const _wstring& strEffectName)
{
	CBlockBrokenEffect::BLOCK_INFO pDesc;
	pDesc.vPos = _float3(0.f, 0.f, 0.f);
	pDesc.eLevel = m_eLevel;
	pDesc.vScale = { 0.3f, 0.3f, 0.3f };

	// 16개 생성.
	for (size_t i = 0; i < 100; i++)
	{
		if (FAILED(m_pGameInstance->Add_EffectObject(TEXT("BrokenBlockEffect"),
			ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_BrokenBlockEffect"), &pDesc)))
			return E_FAIL;
	}


	return S_OK;
}

HRESULT CLevel_ObjectEdit::Ready_Layer_Camera(const _wstring& strLayerTag)
{
	CCamera::CAMERA_DESC			CameraDesc{};
	CameraDesc.vEye = _float3(0.f, 0.f, -5.f);
	CameraDesc.vAt = _float3(0.f, 0.f, 0.f);
	CameraDesc.fFovy = D3DXToRadian(60.0f);
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 1000.f;
	CameraDesc.fSpeedPerSec = 10.f;
	CameraDesc.fRotationPerSec = D3DXToRadian(90.0f);
	CameraDesc.fMouseSensor = 0.1f;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_Camera"), &CameraDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_ObjectEdit::Ready_Layer_Mario(const _wstring& strLayerTag)
{
	CMario::MARIO_DESC eMarioDesc{};

	eMarioDesc.eLevel = LEVEL::LEVEL_OBJECTEDIT;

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

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Prototype_GameObject_Mario"), &eMarioDesc)))
		return E_FAIL;



	return S_OK;
}

HRESULT CLevel_ObjectEdit::Test(const _wstring& strLayerTag)
{
	CKoopa::KOOPA_DESC eKoopaDesc{};
	eKoopaDesc.eLevel = m_eLevel;

	eKoopaDesc.vecPartsDesc = vector<CKoopa::KOOPA_PARTDESC>();
	eKoopaDesc.vecPartsDesc.reserve(CKoopa::KoopaBodyParts::BodyPart_Count);
	eKoopaDesc.vStartPos = _float3(0.f, 3.f, 0.f);
	eKoopaDesc.isWinged = true;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_Koopa"), &eKoopaDesc)))
		return E_FAIL;

	CKoopaShell::KOOPASHELL_DESC eShell{};
	eShell.eLevel = m_eLevel;
	eShell.vStartPos = _float3(2.f, 2.f, 0.f);
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_KoopaShell"), &eShell)))
		return E_FAIL;
	return S_OK;
}


HRESULT CLevel_ObjectEdit::Ready_Layer_CameraParent(const _wstring& strLayerTag)
{
	CCameraParent::CAMERAPARENTDESC camPDesc;
	CGameObject* camObj = m_pGameInstance->Get_GameObject(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Layer_Camera"));
	camPDesc.eLevel = LEVEL::LEVEL_OBJECTEDIT;

	if (camObj)
	{
		camPDesc.camera = dynamic_cast<CCamera*>(camObj);
		camPDesc.camTransform = dynamic_cast<CTransform*>(camObj->Get_Component(L"Com_Transform"));
	}
	else
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_CameraParent"), &camPDesc)))
		return E_FAIL;
	return S_OK;
}


HRESULT CLevel_ObjectEdit::Ready_Layer_PlayerUI(const _wstring& strLayerTag)
{
	CPlayerUIGroup::PLAYERUIGROUP_DESC eDesc{};
	eDesc.eLevel = LEVEL::LEVEL_OBJECTEDIT;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_OBJECTEDIT), TEXT("Prototype_GameObject_PlayerUIGroup"), &eDesc)))
		return E_FAIL;


	return S_OK;
}



CLevel_ObjectEdit* CLevel_ObjectEdit::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CLevel_ObjectEdit* pInstance = new CLevel_ObjectEdit(pGraphic_Device);
	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX(TEXT("Failed to Created : CLevel_ObjectEdit"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CLevel_ObjectEdit::Free()
{
	__super::Free();
}
