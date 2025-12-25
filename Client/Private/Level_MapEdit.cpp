#include "Level_MapEdit.h"

CLevel_MapEdit::CLevel_MapEdit(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CLevel(pGraphic_Device)
	, m_eLevel{ LEVEL::LEVEL_MAPEDIT }
{
}

HRESULT CLevel_MapEdit::Initialize()
{

	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera"))))
		return E_FAIL;
	if (FAILED(Ready_Map_Tool(m_pGraphic_Device)))
		return E_FAIL;

	m_pTile_Loader = CTile_Loader::Create();

	m_pGameInstance->Publish(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Set_Light"));
	// m_pTile_Loader->Load_Tile("../SaveFile/testmap.bin", LEVEL::LEVEL_MAPEDIT);

	return S_OK;
}

void CLevel_MapEdit::Update(_float fTimeDelta)
{
	// m_pMap_Tool->Crafting();

}

HRESULT CLevel_MapEdit::Render()
{
	SetWindowText(g_hWnd, TEXT("맵 에디터 레벨 입니다"));
	m_pMap_Tool->Imgui_Render();
	return S_OK;
}

HRESULT CLevel_MapEdit::Ready_Layer_Camera(const _wstring& strLayerTag)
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


	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_GameObject_Camera"), &CameraDesc)))
		return E_FAIL;
	return S_OK;
}

HRESULT CLevel_MapEdit::Ready_Map_Tool(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	m_pMap_Tool = CMap_Tool::Create(pGraphic_Device);
	if (m_pMap_Tool == nullptr)
	{
		MSG_BOX(TEXT("Failed to Created : CMap_Tool"));
		return E_FAIL;
	}
	return S_OK;
}



HRESULT CLevel_MapEdit::Ready_BackGround(const _wstring& strLayerTag, const float& _scroll_factor, const int& _texture_id)
{
	CBackground_Parallax::ParallaxBackgroundDesc ParallaxDesc{};
	ParallaxDesc.eLevel = m_eLevel;
	ParallaxDesc.parallaxFactor = _scroll_factor;
	ParallaxDesc.textureId = _texture_id; // 배경 텍스처 ID

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(m_eLevel), strLayerTag,
		ENUM_CLASS(m_eLevel), TEXT("Prototype_GameObject_ParallaxBackGround"), &ParallaxDesc)))
		return E_FAIL;
	return S_OK;
}

HRESULT CLevel_MapEdit::Ready_TestPlayer(const _wstring& strLayerTag)
{
	return S_OK;
}


CLevel_MapEdit* CLevel_MapEdit::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CLevel_MapEdit* pInstance = new CLevel_MapEdit(pGraphic_Device);
	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX(TEXT("Failed to Created : CLevel_MapEdit"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CLevel_MapEdit::Free()
{
	__super::Free();
}
