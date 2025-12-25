#include "Layer.h"
#include "GameObject.h"
#include "GameInstance.h"

CLayer::CLayer()
{
}

CComponent* CLayer::Find_Component(const _wstring& strComponentTag, _uint iIndex)
{
	auto iter = m_GameObjects.begin();
	for (size_t i = 0; i < iIndex; ++i)
		++iter;
	if ((*iter) == nullptr)
		return nullptr;

	return (*iter)->Get_Component(strComponentTag);
}


void CLayer::Priority_Update(_float fTimeDelta)
{
	for (auto& pGameObject : m_GameObjects)
	{
		if (nullptr != pGameObject)
			pGameObject->Priority_Update(fTimeDelta);
	}

	// Get_Dead 객체 삭제해주기.
	auto iter = m_GameObjects.begin();
	while (iter != m_GameObjects.end())
	{
		if (nullptr != (*iter) && (*iter)->Get_Dead())
		{
			Safe_Release(*iter);
			iter = m_GameObjects.erase(iter);
		}
		else
		{
			++iter;
		}
	}
}

void CLayer::Update(_float fTimeDelta)
{
	for (auto& pGameObject : m_GameObjects)
	{
		if (nullptr != pGameObject)
			pGameObject->Update(fTimeDelta);
	}
		
}

void CLayer::Late_Update(_float fTimeDelta)
{
	for (auto& pGameObject : m_GameObjects)
	{
		if (nullptr != pGameObject)
		{
			pGameObject->Late_Update(fTimeDelta);
		}
	}	
}

CLayer* CLayer::Create()
{
	return new CLayer();
}

void CLayer::Free()
{
	__super::Free();

	for (auto& pGameObject : m_GameObjects)
		Safe_Release(pGameObject);

	m_GameObjects.clear();
}
