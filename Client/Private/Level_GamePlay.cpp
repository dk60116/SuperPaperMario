#include "Level_GamePlay.h"


CLevel_GamePlay::CLevel_GamePlay(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CLevel{ pGraphic_Device }
	, m_eLevel{ LEVEL::LEVEL_GAMEPLAY }
{
}

HRESULT CLevel_GamePlay::Initialize()
{
	/* 현재 레벨을 구성해주기 위한 객체들을 생성한다. */
	if (FAILED(Ready_Layer_NormalBlock(TEXT("Layer_NormalBlocks"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_CameraParent(TEXT("Layer_CameraParent"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Mario(TEXT("Layer_Mario"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_OChunk(TEXT("Layer_OChunk"))))
		return E_FAIL;

	return S_OK;
}

void CLevel_GamePlay::Update(_float fTimeDelta)
{

}

HRESULT CLevel_GamePlay::Render()
{
	SetWindowText(g_hWnd, TEXT("게임플레이레벨입니다."));

	return S_OK;
}


HRESULT CLevel_GamePlay::Ready_Layer_Terrain(const _wstring& strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), TEXT("Prototype_GameObject_Terrain"))))
		return E_FAIL;


	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_NormalBlock(const _wstring& strLayerTag)
{
	STATIC_TILE_DESC eNormalBlockDesc;

	eNormalBlockDesc.eLevel = LEVEL::LEVEL_GAMEPLAY;
	eNormalBlockDesc.vPos = { 0.f, 1.f, 0.f };
	eNormalBlockDesc.vScale = { 0.6f, 0.6f, 0.6f };

	eNormalBlockDesc.vPos = { 7.f, 0.7f, 2.1f };
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), TEXT("Prototype_GameObject_NormalBlock"), &eNormalBlockDesc)))
		return E_FAIL;

	for (size_t i = 0; i < 40; i++)
	{
		for (size_t j = 0; j < 1; j++)
		{
			eNormalBlockDesc.vPos = { -1.f + i * eNormalBlockDesc.vScale.x , 0.7f, 0.f + j * eNormalBlockDesc.vScale.z };
			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), strLayerTag,
				ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), TEXT("Prototype_GameObject_NormalBlock"), &eNormalBlockDesc)))
				return E_FAIL;
		}
	}

	//for (size_t i = 0; i < 10; i++)
	//{
	//	eNormalBlockDesc.vPos = { 2.f + 0.6f * i, 3.f, 2.1f };
	//	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), strLayerTag,
	//		ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), TEXT("Prototype_GameObject_NormalBlock"), &eNormalBlockDesc)))
	//		return E_FAIL;

	//}


	for (size_t i = 0; i < 10; i++)
	{
		eNormalBlockDesc.vPos = { 4.f + i * eNormalBlockDesc.vScale.x, -2.f, i * eNormalBlockDesc.vScale.z };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), strLayerTag,
			ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), TEXT("Prototype_GameObject_NormalBlock"), &eNormalBlockDesc)))
			return E_FAIL;
	}

	for (size_t i = 0; i < 10; i++)
	{
		eNormalBlockDesc.vPos = { 4.f + 1.f * i, -2.f, 2.f };
		eNormalBlockDesc.vScale = { 1.f, 1.f, 1.f };
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), strLayerTag,
			ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), TEXT("Prototype_GameObject_NormalBlock"), &eNormalBlockDesc)))
			return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Camera(const _wstring& strLayerTag)
{
	CCamera::CAMERA_DESC CameraDesc{};
	CameraDesc.vEye = _float3(0.f, 0.f, -5.f);
	CameraDesc.vAt = _float3(0.f, 0.f, 0.f);
	CameraDesc.fFovy = D3DXToRadian(60.0f);
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 1000.f;
	CameraDesc.fSpeedPerSec = 10.f;
	CameraDesc.fRotationPerSec = D3DXToRadian(90.0f);
	CameraDesc.fMouseSensor = 0.1f;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_Camera"), &CameraDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_OChunk(const _wstring& strLayerTag)
{
	COChunk::OCHUNK_DESC eOchunkDesc{};

	eOchunkDesc.eLevel = m_eLevel;

	eOchunkDesc.vecPartsDesc = vector<COChunk::OCHUNK_PARTDESC>();
	eOchunkDesc.vecPartsDesc.reserve(8);

	eOchunkDesc.vecPartsDesc.push_back({ COChunk::OChunkBodyParts::Body, TEXT("OChunkPart_Body"), _float3(0.f, 0.f, 0.f) });
	eOchunkDesc.vecPartsDesc.push_back({ COChunk::OChunkBodyParts::Head, TEXT("OChunkPart_Head"), _float3(0.f, 0.4f, 0.f) });
	eOchunkDesc.vecPartsDesc.push_back({ COChunk::OChunkBodyParts::Hand_Left, TEXT("OChunkPart_Hand_Left"), _float3(0.15f, -0.06f, 0.f) });
	eOchunkDesc.vecPartsDesc.push_back({ COChunk::OChunkBodyParts::Hand_Right, TEXT("OChunkPart_Hand_Right"), _float3(-0.1f, -0.06f, 0.f) });
	eOchunkDesc.vecPartsDesc.push_back({ COChunk::OChunkBodyParts::Foot_Right, TEXT("OChunkPart_Foot_Right"), _float3(-0.07f, -0.22f, 0.f) });
	eOchunkDesc.vecPartsDesc.push_back({ COChunk::OChunkBodyParts::Foot_Left, TEXT("OChunkPart_Foot_Left"), _float3(0.06f, -0.22f, 0.f) });

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), TEXT("Prototype_GameObject_OChunk"), &eOchunkDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_Mario(const _wstring& strLayerTag)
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
	
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_Mario"), &eMarioDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_GamePlay::Ready_Layer_CameraParent(const _wstring& strLayerTag)
{
	CCameraParent::CAMERAPARENTDESC camPDesc;
	camPDesc.eLevel = LEVEL::LEVEL_GAMEPLAY;

	CGameObject* camObj = m_pGameInstance->Get_GameObject(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), TEXT("Layer_Camera"));

	if (camObj)
	{
		camPDesc.camera = dynamic_cast<CCamera*>(camObj);
		camPDesc.camTransform = dynamic_cast<CTransform*>(camObj->Get_Component(L"Com_Transform"));
	}
	else
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_CameraParent"), &camPDesc)))
		return E_FAIL;

	return S_OK;
}

CLevel_GamePlay* CLevel_GamePlay::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CLevel_GamePlay* pInstance = new CLevel_GamePlay(pGraphic_Device);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX(TEXT("Failed to Created : CLevel_GamePlay"));
		Safe_Release(pInstance);
	}

	return pInstance;
}


void CLevel_GamePlay::Free()
{
	__super::Free();
}
