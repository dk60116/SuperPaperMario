#include "EventBus.h"

CEventBus::CEventBus()
{
}

HRESULT CEventBus::Initialize(_uint iMaxLevel)
{
	m_mapEvents = new BUS[iMaxLevel];

	m_iNumLevels = iMaxLevel;

	return S_OK;
}

void CEventBus::Clear(_uint iCurrentLevelID)
{
	if (m_iNumLevels <= iCurrentLevelID)
		return;

	for (auto& Pair : m_mapEvents[iCurrentLevelID])
	{
		for (auto& SPair : Pair.second)
		{
			CBase* Object = SPair.first;
			Safe_Release(Object);
		}
		Pair.second.clear();
	}
	m_mapEvents[iCurrentLevelID].clear();
}

void CEventBus::Subscribe(_uint iLevelIndex, const _wstring& EventName, CBase* pObject, callback Callback)
{
	(((m_mapEvents[iLevelIndex])[EventName])[pObject]).emplace_back(Callback);
	Safe_AddRef(pObject);
}

void CEventBus::Publish(_uint iLevelIndex, const _wstring& EventName, void* EventData)
{
	auto iter = m_mapEvents[iLevelIndex].find(EventName);

	if (iter == m_mapEvents[iLevelIndex].end())
		return;
	for (auto& Funcs : iter->second)
	{
		auto& Cb = Funcs.second;
		
		if (Funcs.first != nullptr)
		{
			for (auto F : Cb)
				F(EventData);
		}
	}
}

void CEventBus::UnSubscribe(_uint iLevelIndex, const _wstring& EventName, CBase* pObject)
{

	auto Obj = m_mapEvents[iLevelIndex].find(EventName);
	if (Obj == m_mapEvents[iLevelIndex].end())
		return;
	for (auto iter = m_mapEvents[iLevelIndex][EventName].begin(); iter != m_mapEvents[iLevelIndex][EventName].end();)
	{
		if (iter->first == pObject)
		{
			m_mapEvents[iLevelIndex][EventName].erase(pObject);
			Safe_Release(pObject);
			return;
		}
		else
			iter++;
	}
}

CEventBus* CEventBus::Create(_uint iMaxLevel)
{
	CEventBus* pInstance = new CEventBus;
	if (FAILED(pInstance->Initialize(iMaxLevel)))
	{
		MSG_BOX(TEXT("Failed to Create : EventBus"));
		Safe_Release(pInstance);

	}
	return pInstance;
}

void CEventBus::Free()
{
	__super::Free();

	//제일 바깥의 맵

	for(size_t i= 0; i < m_iNumLevels; ++i)
	{
		for (auto& iter : m_mapEvents[i])
		{
			//맵 안의 맵
			for (auto map2 = iter.second.begin(); map2 != iter.second.end(); map2++)
			{
				CBase* object = (*map2).first;
				//벡터 : 그냥 클리어
				Safe_Release(object);
			}
			iter.second.clear();
		}
		m_mapEvents[i].clear();
	}
	Safe_Delete_Array(m_mapEvents);
}
