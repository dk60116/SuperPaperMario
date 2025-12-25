#include "Level_Loading.h"

CLevel_Loading::CLevel_Loading(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CLevel{ pGraphic_Device }
{
}


HRESULT CLevel_Loading::Initialize(LEVEL eNextLevelID)
{
	m_eNextLevelID = eNextLevelID;

	if (FAILED(Ready_GameObjects()))
		return E_FAIL;

	if (FAILED(Ready_LoadingThread()))
		return E_FAIL;

	m_pGameInstance->StopAll();
	return S_OK;
}

void CLevel_Loading::Update(_float fTimeDelta)
{
	if (m_pLoader->IsFinished()) //&&
		//(GetKeyState(VK_SPACE) & 0x8000))
	{
		CLevel* pNewLevel = nullptr;

		switch (m_eNextLevelID)
		{
		case LEVEL::LEVEL_LOGO:
			pNewLevel = CLevel_Logo::Create(m_pGraphic_Device);
			break;
		case LEVEL::LEVEL_GAMEPLAY:
			pNewLevel = CLevel_GamePlay::Create(m_pGraphic_Device);
			break;
		case LEVEL::LEVEL_MAPEDIT:
			pNewLevel = CLevel_MapEdit::Create(m_pGraphic_Device);
			break;
		case LEVEL::LEVEL_MONSTER:
			pNewLevel = CLevel_Monster::Create(m_pGraphic_Device);
			break;
		case LEVEL::LEVEL_OBJECTEDIT:
			pNewLevel = CLevel_ObjectEdit::Create(m_pGraphic_Device);
			break;
		case LEVEL::LEVEL_MAIN:
			pNewLevel = CLevel_Main::Create(m_pGraphic_Device);
			break;
		case LEVEL::LEVEL_MAIN2:
			pNewLevel = CLevel_Main2::Create(m_pGraphic_Device);
			break;
		case LEVEL::LEVEL_MAIN3:
			pNewLevel = CLevel_Main3::Create(m_pGraphic_Device);
			break;
		}

		if (pNewLevel != nullptr)
		{
			m_pGameInstance->Open_Level(
				static_cast<_uint>(m_eNextLevelID)
				, pNewLevel);
		}
	}
}

HRESULT CLevel_Loading::Render()
{
	m_pLoader->Show_LoadingText();
	return S_OK;
}


HRESULT CLevel_Loading::Ready_GameObjects()
{
	return S_OK;
}

HRESULT CLevel_Loading::Ready_LoadingThread()
{
	m_pLoader = CLoader::Create(m_pGraphic_Device, m_eNextLevelID);
	if (nullptr == m_pLoader)
		return E_FAIL;

	return S_OK;
}

CLevel_Loading* CLevel_Loading::Create(LPDIRECT3DDEVICE9 pGraphic_Device, LEVEL eNextLevelID)
{
	CLevel_Loading* pInstance = new CLevel_Loading(pGraphic_Device);
	if (FAILED(pInstance->Initialize(eNextLevelID)))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Failed to Created : CLevel_Loading"));
	}

	return pInstance;
}

void CLevel_Loading::Free()
{
	__super::Free();
	Safe_Release(m_pLoader);
}
