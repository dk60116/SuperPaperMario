#include "Level_Monster.h"

CLevel_Monster::CLevel_Monster(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CLevel{ pGraphic_Device }
	, m_eLevel { LEVEL::LEVEL_MONSTER }
{
}

HRESULT CLevel_Monster::Initialize()
{
	/* 현재 레벨을 구성해주기 위한 객체들을 생성한다. */
	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"))))
		return E_FAIL;
	
	if (FAILED(Ready_Layer_Cleft(TEXT("Layer_Mario"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_CameraParent(TEXT("Layer_CameraParent"))))
		return E_FAIL;

	if (FAILED(Ready_Tile_Loader("../SaveFile/testmap.bin")))
		return E_FAIL;

	if (FAILED(Ready_Layer_Goomba(TEXT("Layer_Goomba"))))
		return E_FAIL;

	if (FAILED(Ready_Layer_Koopa(TEXT("Layer_Koopa"))))
		return E_FAIL;

	//if (FAILED(Ready_Layer_Damage(TEXT("Layer_DamageStar"))))
	//	return E_FAIL;
	
	return S_OK;
}

void CLevel_Monster::Update(_float fTimeDelta)
{

}

HRESULT CLevel_Monster::Render()
{
	SetWindowText(g_hWnd, TEXT("몬스터 생성 테스트 레벨입니다."));

	return S_OK;
}

HRESULT CLevel_Monster::Ready_Layer_Camera(const _wstring& strLayerTag)
{
	CCamera::CAMERA_DESC			CameraDesc{};
	CameraDesc.vEye = _float3(0.f, 2.f, -5.f);
	CameraDesc.vAt = _float3(0.f, 0.f, 0.f);
	CameraDesc.fFovy = D3DXToRadian(60.0f);
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 100.f;
	CameraDesc.fSpeedPerSec = 10.f;
	CameraDesc.fRotationPerSec = D3DXToRadian(90.0f);
	CameraDesc.fMouseSensor = 0.1f;
	
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MONSTER), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_Camera"), &CameraDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Monster::Ready_Layer_Cleft(const _wstring& strLayerTag)
{
	CCleft::CLEFT_DESC eCLeftDesc{};

	eCLeftDesc.eLevel = LEVEL::LEVEL_MONSTER;

	eCLeftDesc.vecPartsDesc = vector<CCleft::CLEFT_PARTDESC>();

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MONSTER), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_GameObject_Cleft"), &eCLeftDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Monster::Ready_Layer_CameraParent(const _wstring& strLayerTag)

{
	CCameraParent::CAMERAPARENTDESC camPDesc;

	CGameObject* camObj = m_pGameInstance->Get_GameObject(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Layer_Camera"));
	camPDesc.eLevel = LEVEL::LEVEL_MONSTER;

	if (camObj)
	{
		camPDesc.camera = dynamic_cast<CCamera*>(camObj);
		camPDesc.camTransform = dynamic_cast<CTransform*>(camObj->Get_Component(L"Com_Transform"));
	}
	else
		return E_FAIL;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MONSTER), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_CameraParent"), &camPDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CLevel_Monster::Ready_Layer_Goomba(const _wstring& strLayerTag)
{
	CGoomba::GOOMBA_DESC eGoombaDesc{};

	eGoombaDesc.eLevel = m_eLevel;

	eGoombaDesc.vecPartsDesc = vector<CGoomba::GOOMBA_PARTDESC>();
	eGoombaDesc.vecPartsDesc.reserve(CGoomba::GoombaBodyParts::BodyPart_Count);
	eGoombaDesc.vStartPos = _float3(5.f, 2.f, 3.f);
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MONSTER), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_GameObject_Goomba"), &eGoombaDesc)))
		return E_FAIL;


	return S_OK;
}

HRESULT CLevel_Monster::Ready_Layer_Koopa(const _wstring& strLayerTag)
{
	CKoopa::KOOPA_DESC eKoopaDesc{};
	eKoopaDesc.eLevel = m_eLevel;

	eKoopaDesc.vecPartsDesc = vector<CKoopa::KOOPA_PARTDESC>();
	eKoopaDesc.vecPartsDesc.reserve(CKoopa::KoopaBodyParts::BodyPart_Count);
	eKoopaDesc.vStartPos = _float3(3.f, 3.f, 3.f);
	eKoopaDesc.isWinged = false;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MONSTER), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_GameObject_Koopa"), &eKoopaDesc)))
		return E_FAIL;

	CKoopaShell::KOOPASHELL_DESC eShell{};
	eShell.eLevel = m_eLevel;
	eShell.vStartPos = _float3(2.f, 2.f, 2.f);
	if(FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(LEVEL::LEVEL_MONSTER), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_GameObject_KoopaShell"), &eShell)))
		return E_FAIL;
	return S_OK;
}


HRESULT CLevel_Monster::Ready_Tile_Loader(const string& filepath)
{
	m_pTile_Loader = CTile_Loader::Create();
	if (m_pTile_Loader == nullptr)
	{
		MSG_BOX(TEXT("Failed to Created : CTile_Loader"));
		return E_FAIL;
	}

	m_pTile_Loader->Load_Tile(filepath, (LEVEL::LEVEL_MONSTER));
	return S_OK;
}

CLevel_Monster* CLevel_Monster::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CLevel_Monster* pInstance = new CLevel_Monster(pGraphic_Device);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX(TEXT("Failed to Created : CLevel_Monster"));
		Safe_Release(pInstance);
	}

	return pInstance;
}


void CLevel_Monster::Free()
{
	__super::Free();
}
