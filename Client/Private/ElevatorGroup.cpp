#include "ElevatorGroup.h"


CElevatorGroup::CElevatorGroup(LPDIRECT3DDEVICE9 pGraphic_Device)
    : CGameObject { pGraphic_Device }
{
}

CElevatorGroup::CElevatorGroup(const CElevatorGroup& Prototype)
    : CGameObject( Prototype )
{
}

HRESULT CElevatorGroup::Initialize(void* pArg)
{
    if (nullptr == pArg)
        return E_FAIL;

    ELEVATORGROUP_DESC* pDesc = static_cast<ELEVATORGROUP_DESC*>(pArg);

    if (FAILED(Ready_Static_Components()))
        return E_FAIL;
    
    m_fRotationTime = pDesc->fRotationTime;
    m_fCurrentTime = m_fRotationTime;

    m_iLevel = ENUM_CLASS(pDesc->eLevel);

    /* 하위 객체들 정의해주기.*/
    if (FAILED(Ready_Child_Objects(pDesc)))
        return E_FAIL;


    m_iLevel = ENUM_CLASS(pDesc->eLevel);
    return S_OK;
}

HRESULT CElevatorGroup::Initialize_Prototype()
{
    return S_OK;
}

void CElevatorGroup::Priority_Update(_float fTimeDelta)
{
    __super::Priority_Update(fTimeDelta);
    
    if (m_fCurrentTime <= 0.f)
    {
        // 2초에 한번씩만 Enabled 허용. => 엘리베이터 해제 후 바로 탑승 방지.
        if (!m_ElevatorSpots[0]->Get_Enabled())
            m_ElevatorSpots[0]->Set_Enabled(true);

        m_fCurrentTime = m_fRotationTime;
        m_IsPossible_Sync = true;

        if (m_IsRide)
        {
            Execute_Elevator(m_iCurrentIdx);
            m_iCurrentIdx++;
        }
    }
    else
    {
        m_fCurrentTime -= fTimeDelta;
        m_IsPossible_Sync = false;
        for (_uint i = 0; i < m_iElevatorCount; i++)
            m_ElevatorGroups[i]->Priority_Update(fTimeDelta);
        for (_uint i = 0; i < 2; ++i)
            m_ElevatorSpots[i]->Priority_Update(fTimeDelta);

    }
        

}

void CElevatorGroup::Update(_float fTimeDelta)
{
    __super::Update(fTimeDelta);
    for (_uint i = 0; i < m_iElevatorCount; i++)
        m_ElevatorGroups[i]->Update(fTimeDelta);

    for (_uint i = 0; i < 2; ++i)
        m_ElevatorSpots[i]->Update(fTimeDelta);
}

void CElevatorGroup::Late_Update(_float fTimeDelta)
{
    for (_uint i = 0; i < m_iElevatorCount; i++)
        m_ElevatorGroups[i]->Late_Update(fTimeDelta);

    for (_uint i = 0; i < 2; ++i)
        m_ElevatorSpots[i]->Late_Update(fTimeDelta);
}

HRESULT CElevatorGroup::Render()
{

    return S_OK;
}

void CElevatorGroup::Sync_Elevator(CTransform* pTransform)
{
    // 탑승. => 연동.
    if (!m_IsRide)
    {
        m_pRideTransform = pTransform;
        Safe_AddRef(m_pRideTransform);

        CConsole::Log(m_pRideTransform->Get_State(STATE::POSITION));
        
        m_IsRide = true;
        m_iCurrentIdx = 0;
    }
}

void CElevatorGroup::Execute_Elevator(_uint iIdx)
{
    if (iIdx >= m_ElevatorGroups.size())
    {
        GetOff_Elevator();
        return;
    }
        
    CTransform* pElevatorTransform = nullptr;
    pElevatorTransform = static_cast<CTransform*>(
    m_ElevatorGroups[iIdx]->Get_Component(L"Com_Transform"));

    m_pRideTransform->Set_Parent(pElevatorTransform);
    _float3 vScale = pElevatorTransform->Get_State(STATE::SCALE);
    m_pRideTransform->Set_PositionZ(0.f);
    m_pRideTransform->Set_Scale({ 0.8f / vScale.x, 0.8f / vScale.y, 0.8f / vScale.z });
}


void CElevatorGroup::GetOff_Elevator()
{
    
    if (m_pRideTransform)
    {
        m_iCurrentIdx = 0;
        CTransform* pTransform = static_cast<CTransform*>(m_ElevatorSpots[1]->Get_Component(TEXT("Com_Transform")));
        
        m_pRideTransform->Set_State(STATE::SCALE, _float3{ 0.85f, 0.85f, 0.85f });

        m_pRideTransform->Set_Parent(nullptr);
        m_IsRide = false;
        m_ElevatorSpots[0]->Set_Enabled(false);
        m_pGameInstance->Publish(m_iLevel ,TEXT("GetOffPlatform"));
        Safe_Release(m_pRideTransform);
        m_pRideTransform = nullptr;
    }
}

const _bool CElevatorGroup::Get_PossibleSync() const
{
    return m_IsPossible_Sync;
}

const _bool CElevatorGroup::Is_Ride() const
{
    return m_IsRide;
}


HRESULT CElevatorGroup::Ready_Static_Components()
{
    return S_OK;
}

HRESULT CElevatorGroup::Ready_Child_Objects(ELEVATORGROUP_DESC* pDesc)
{
    CElevatorSpot::ELEVATORSPOT_DESC eElevatorSpotDesc{};
    CElevator::ELEVATOR_DESC eElevatorDesc{};
    CElevatorSpot* pElevatorSpot{ nullptr };
    CElevator* pElevator{ nullptr };
    CBase* pClone{ nullptr };

    m_ElevatorSpots[0] = nullptr;
    m_ElevatorSpots[1] = nullptr;


    eElevatorSpotDesc.pElevatorGroup = this;

    eElevatorSpotDesc.eLevel = pDesc->eLevel;
    eElevatorSpotDesc.iIndex = 0;
    eElevatorSpotDesc.vStartPos = pDesc->vElevatorSpotInfos[0];

    pClone = m_pGameInstance
        ->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(pDesc->eLevel)
            , TEXT("Prototype_GameObject_ElevatorSpot"), &eElevatorSpotDesc);

    if (nullptr == pClone)
        return E_FAIL;

    m_ElevatorSpots[0] = dynamic_cast<CElevatorSpot*>(pClone);

    eElevatorSpotDesc.eLevel = pDesc->eLevel;
    eElevatorSpotDesc.iIndex = 1;
    eElevatorSpotDesc.vStartPos = pDesc->vElevatorSpotInfos[1];
    

    pClone = m_pGameInstance
        ->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(pDesc->eLevel)
            , TEXT("Prototype_GameObject_ElevatorSpot"), &eElevatorSpotDesc);

    if (nullptr == pClone)
        return E_FAIL;

    m_ElevatorSpots[1] = dynamic_cast<CElevatorSpot*>(pClone);
    m_iElevatorCount = static_cast<_uint>(pDesc->vElevatorInfos.size());

    for (_uint i = 0; i < m_iElevatorCount; i++)
    {
        eElevatorDesc.eLevel = pDesc->eLevel;
        eElevatorDesc.fScaleRate = 4.f;
        eElevatorDesc.fRotationTime = m_fRotationTime * 2.f;
        eElevatorDesc.vStartPos = pDesc->vElevatorInfos[i].first;
        eElevatorDesc.eRotateType = pDesc->vElevatorInfos[i].second;

        pClone = m_pGameInstance
            ->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(pDesc->eLevel)
                , TEXT("Prototype_GameObject_Elevator"), &eElevatorDesc);

        if (nullptr == pClone)
            return E_FAIL;

        pElevator = dynamic_cast<CElevator*>(pClone);
        m_ElevatorGroups.push_back(pElevator);
    }

    return S_OK;
}

CElevatorGroup* CElevatorGroup::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
    CElevatorGroup* pInstance = new CElevatorGroup(pGraphic_Device);
    if (FAILED(pInstance->Initialize_Prototype()))
    {
        Safe_Release(pInstance);
        MSG_BOX(TEXT("Create Failed : CElevatorGroup"));
    }
    return pInstance;
}

CGameObject* CElevatorGroup::Clone(void* pArg)
{
    CElevatorGroup* pInstance = new CElevatorGroup(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX(TEXT("Failed to Cloned : CElevatorGroup"));
        Safe_Release(pInstance);
    }

    return pInstance;
}

void CElevatorGroup::Free()
{
    __super::Free();
    if (m_pRideTransform)
        Safe_Release(m_pRideTransform);

    for (auto& Elevator : m_ElevatorGroups)
        Safe_Release(Elevator);

    m_ElevatorGroups.clear();

    for (size_t i = 0; i < 2; i++)
        Safe_Release(m_ElevatorSpots[i]);

}
