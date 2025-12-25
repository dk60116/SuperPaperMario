#include "Level_Manager.h"
#include "Level.h"
#include "GameInstance.h"

CLevel_Manager::CLevel_Manager()
	: m_pGameInstance { CGameInstance::GetInstance() }
{
	Safe_AddRef(m_pGameInstance);
}

HRESULT CLevel_Manager::Open_Level(_uint iLevelID, CLevel* pNewLevel)
{
	// 기존 객체 자원 파괴.
	if (FAILED(Clear_Resources()))
		return E_FAIL;

	// 객체 자원 파괴 실패 시.
	if (0 != Safe_Release(m_pCurrentLevel))
		MSG_BOX(TEXT("Failed to Change Level"));

	m_pCurrentLevel = pNewLevel;

	m_iCurrentLevelID = iLevelID;

	return S_OK;
}

void CLevel_Manager::Update(_float fTimeDelta)
{
	if (nullptr == m_pCurrentLevel)
		return;

	m_pCurrentLevel->Update(fTimeDelta);
}

HRESULT CLevel_Manager::Render()
{
	if (nullptr == m_pCurrentLevel)
		return E_FAIL;

	return m_pCurrentLevel->Render();
}


const _uint CLevel_Manager::Get_CurrentLevelID() const
{
	return m_iCurrentLevelID;
}

HRESULT CLevel_Manager::Clear_Resources()
{
	if (nullptr != m_pCurrentLevel)
		return m_pGameInstance->Clear_Resources(m_iCurrentLevelID);

	return S_OK;
}

CLevel_Manager* CLevel_Manager::Create()
{
	return new CLevel_Manager();
}

void CLevel_Manager::Free()
{
	__super::Free();

	Safe_Release(m_pCurrentLevel);
	Safe_Release(m_pGameInstance);
}
