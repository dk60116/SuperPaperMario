#include "ClientInstance.h"


IMPLEMENT_SINGLETON(CClientInstance)

CClientInstance::CClientInstance()
	: m_pGameInstance{ CGameInstance::GetInstance()}
{
	Safe_AddRef(m_pGameInstance);
}

// 매개 변수로 들어오면서 생성됩니다.
HRESULT CClientInstance::Add_data(const _wstring& strDataTag, CClientData* pData)
{
	if (pData == nullptr)
		return E_FAIL;
	
	auto iter = m_PlayerData.find(strDataTag);
	if (iter != m_PlayerData.end())
		return E_FAIL; // 이미 존재하는 키

	m_PlayerData[strDataTag] = pData; 
	return S_OK;
}

HRESULT CClientInstance::Confirm_Data(const _wstring& strDataTag, CClientData* pData)
{
	if (pData == nullptr)
		return E_FAIL;

	auto iter = m_PlayerData.find(strDataTag);
	if (iter == m_PlayerData.end())
	{
		Safe_Release(pData); // Create로 생성되므로 Confirm이 안일어날 경우 제거.
		return E_FAIL;
	}
		

	// 기존 객체 제거.
	Safe_Release(m_PlayerData[strDataTag]);

	m_PlayerData[strDataTag] = pData;
	return S_OK;
}

void CClientInstance::Free()
{
	__super::Free();
	for (auto it : m_PlayerData)
		Safe_Release(it.second);

	m_PlayerData.clear();

	Safe_Release(m_pGameInstance);

}
