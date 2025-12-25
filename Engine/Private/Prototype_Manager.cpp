#include "Prototype_Manager.h"
#include "GameObject.h"
#include "EffectObject.h"

CPrototype_Manager::CPrototype_Manager()
{
}

HRESULT CPrototype_Manager::Initialize(_uint iNumLevels)
{
    m_mapProtoTypes = new PROTOTYPES[iNumLevels];

    m_iNumLevels = iNumLevels;
    
    return S_OK;
}

HRESULT CPrototype_Manager::Add_Prototype(_uint iPrototpyeLevelIndex, const _wstring& strProtoTypeTag, CBase* pBase)
{
    if (nullptr == m_mapProtoTypes ||
        m_iNumLevels <= iPrototpyeLevelIndex || 
        nullptr != Find_Prototype(iPrototpyeLevelIndex, strProtoTypeTag))
        return E_FAIL;

    m_mapProtoTypes[iPrototpyeLevelIndex].emplace(strProtoTypeTag, pBase);

    return S_OK;
}

CBase* CPrototype_Manager::Clone_Prototype(PROTOTYPE ePrototype, _uint iPrototypeLevelIndex, const _wstring& strProtoTypeTag, void* pArg)
{
    /* 이진 탐색. */
    CBase* pPrototype = Find_Prototype(iPrototypeLevelIndex, strProtoTypeTag);

    // 찾았는데 Prototype이 없다면?
    if (nullptr == pPrototype)
        return nullptr;

    // Clone 객체.
    CBase* pClone = nullptr;

    if (ePrototype == PROTOTYPE::GAMEOBJECT)
        pClone = dynamic_cast<CGameObject*>(pPrototype)->Clone(pArg);
    else if (ePrototype == PROTOTYPE::COMPONENT)
        pClone = dynamic_cast<CComponent*>(pPrototype)->Clone(pArg);
    else if (ePrototype == PROTOTYPE::EFFECT)
        pClone = dynamic_cast<CEffectObject*>(pPrototype)->Clone(pArg);

    if (nullptr == pClone)
        return nullptr;

    return pClone;
}

void CPrototype_Manager::Clear(_uint iPrototypeLevelIndex)
{
    // 예외 처리
    if (iPrototypeLevelIndex >= m_iNumLevels)
        return;

    for (auto& Pair : m_mapProtoTypes[iPrototypeLevelIndex])
        Safe_Release(Pair.second);

    m_mapProtoTypes[iPrototypeLevelIndex].clear();
}

CBase* CPrototype_Manager::Find_Prototype(_uint iPrototypeLevelIndex, const _wstring& strProtoTypeTag)
{
    if (iPrototypeLevelIndex >= m_iNumLevels)
        return nullptr;

    auto iter = m_mapProtoTypes[iPrototypeLevelIndex].find(strProtoTypeTag);
    if (iter == m_mapProtoTypes[iPrototypeLevelIndex].end())
        return nullptr;

    return iter->second;
}

CPrototype_Manager* CPrototype_Manager::Create(_uint iNumLevels)
{
    CPrototype_Manager* pInstance = new CPrototype_Manager();
    if (FAILED(pInstance->Initialize(iNumLevels)))
    {
        Safe_Release(pInstance);
        MSG_BOX(TEXT("Create Failed : CPrototype_Manager"));
    }

    return pInstance;
}

void CPrototype_Manager::Free()
{
    __super::Free();

    for (size_t i = 0; i < m_iNumLevels; i++)
    {
        for (auto& Pair : m_mapProtoTypes[i])
            Safe_Release(Pair.second);
        m_mapProtoTypes[i].clear();
    }

    Safe_Delete_Array(m_mapProtoTypes);
}
