#include "Cleft.h"

CCleft::CCleft(LPDIRECT3DDEVICE9 pGraphic_Device)
    :CMonster(pGraphic_Device)
{
}

CCleft::CCleft(const CCleft& Prototype)
    :CMonster(Prototype)
{
}

HRESULT CCleft::Initialize_Prototype()
{
    if (FAILED(__super::Initialize_Prototype()))
        return E_FAIL;

    return S_OK;
}

HRESULT CCleft::Initialize(void* pArg)
{
    CLEFT_DESC* pDesc = static_cast<CLEFT_DESC*>(pArg);

    if (FAILED(__super::Initialize(pDesc)))
        return E_FAIL;


    if (FAILED(Ready_Components(pDesc)))
        return E_FAIL;
    //임시
    m_iHp = 1;
    
    m_pGameInstance->Subscribe(m_iLevel, TEXT("ViewChange"), this, [this](void*) {
        this->RotateY90();
        m_IsOrtho = !m_IsOrtho;
        });
    return S_OK;
}

void CCleft::Priority_Update(_float fTimeDelta)
{
    __super::Priority_Update(fTimeDelta);
    if (m_fCamDistance > 32.f)
        return;
    m_vPlayerPos = m_pPlayerTransform->Get_State(STATE::POSITION) - m_pBodyTransform->Get_State(STATE::POSITION);
    _float m_vPlayerDistance{};

    if (m_IsOrtho)
        m_vPlayerPos.z = 0.f;
    _float2 vPos = _float2(m_vPlayerPos.x, m_vPlayerPos.z);
    m_vPlayerDistance = D3DXVec2Length(&vPos);

    _float m_fDetecteDistance{};
    m_IsOrtho ? m_fDetecteDistance = 3.f : m_fDetecteDistance = 2.f;

    _float m_fLeastDistance{};
    m_IsOrtho ? m_fLeastDistance = 1.5f : m_fLeastDistance = 1.5f;

    if (m_fLeastDistance <m_vPlayerDistance &&m_vPlayerDistance <= m_fDetecteDistance )
    {
        m_pAnimator->ChangeAnimation(TEXT("Idle"));
        m_pAnimator->Play(false);
    }
    else if (m_vPlayerDistance <= m_fLeastDistance)
    {
        if(m_pAnimator->Get_PlayingAnimationName()!=TEXT("Run"))
        {
            m_pAnimator->ChangeAnimation(TEXT("Run"));
                m_pAnimator->Play(true);
        }
    }
    else
    {
        m_pAnimator->ChangeAnimation(TEXT("Hide"));
        m_pAnimator->Play(false);

    }
}

void CCleft::Update(_float fTimeDelta)
{
    __super::Update(fTimeDelta);
    if (m_IsDead)
        return;
    if (m_fCamDistance > 32.f)
        return;
    if(m_pAnimator->Get_PlayingAnimationName()==TEXT("Run"))
    {
        __super::Move(fTimeDelta);
    }
}

void CCleft::Late_Update(_float fTimeDelta)
{
    if (m_IsDead)
        return;

    __super::Late_Update(fTimeDelta);

}

HRESULT CCleft::Render()
{
    if (FAILED(__super::Render()))
        return E_FAIL;

    return S_OK;
}

void CCleft::RotateY90()
{
    if (!m_bRotY)
    {
        m_pBodyTransform->Set_Rotation(_float3(0.f, 90.f, 0.f));
    }
    else
    {
        m_pBodyTransform->Set_Rotation(_float3(0.f, 0.f, 0.f));
    }


    m_bRotY = !m_bRotY;

}

void CCleft::Get_Damaged(const _uint damage)
{
    if (m_pAnimator->Get_PlayingAnimationName() == TEXT("Hide"))
        return;
    __super::Get_Damaged(damage);
}

void CCleft::On_Collision_Enter(CGameObject* pOther, const _float3& vPush)
{
    if (!(m_pAnimator->Get_PlayingAnimationName() == TEXT("Hide")))
        __super::On_Collision_Enter(pOther, vPush);
}

HRESULT CCleft::Ready_Components(CLEFT_DESC* eCleftDesc)
{

    m_pPlayerTransform = dynamic_cast<CTransform*>(m_pGameInstance->Find_Component(ENUM_CLASS(eCleftDesc->eLevel), TEXT("Layer_Mario"),TEXT("Com_Transform")));
    if (!m_pPlayerTransform)
        return E_FAIL;

    Safe_AddRef(m_pPlayerTransform);

    HRESULT result = S_OK;
    result = __super::Create_PartsInfo(eCleftDesc->eLevel, Hide,        TEXT("Cleft_Hide"), _float3(0.f, 0.f, 0.f));
    result = __super::Create_PartsInfo(eCleftDesc->eLevel, Foot_Right,  TEXT("Cleft_Foot_Right"), _float3(0.f, 0.f, 0.f));
    result = __super::Create_PartsInfo(eCleftDesc->eLevel, Body,        TEXT("Cleft_Body"), _float3(0.f, 0.f, 0.f));
    result = __super::Create_PartsInfo(eCleftDesc->eLevel, Foot_Left,   TEXT("Cleft_Foot_Left"), _float3(0.f, 0.f, 0.f));
    result = __super::Create_PartsInfo(eCleftDesc->eLevel, Eye_Right,   TEXT("Cleft_Eye_Right"), _float3(0.f, 0.f, 0.f));
    result = __super::Create_PartsInfo(eCleftDesc->eLevel, Eye_Left,    TEXT("Cleft_Eye_Left"), _float3(0.f, 0.f, 0.f));

    CAnimator2D::ANIMATORDESC animatorDesc = { this, L"Animator_Cleft" };

    __super::Create_Animator(animatorDesc);
#pragma region IDLE
    vector<_float2> Parts{};

    int a = 0;
    //오른발
    Parts.push_back(_float2(-0.14f, -0.16f));
    //왼발
    Parts.push_back(_float2(0.1f, -0.16f));
    //몸
    Parts.push_back(_float2(0.f, 0.f));
    //오른눈
    Parts.push_back(_float2(-0.07f, 0.01f));
    //왼눈
    Parts.push_back(_float2(-0.01f, -0.005f));

    CAnimation::ANIMATIONDESC anm_Hide_Desc;
    anm_Hide_Desc.startDuration = 1.f;

    CAnimation::ANIMATIONDESC anm_Idle_Desc;
    anm_Idle_Desc.startDuration = 1.f;
    
    CAnimation::EditAnimationDescription(anm_Hide_Desc, Hide, 7.7f, _float2(-0.02f, -0.02f), _float2(-0.02f, -0.02f));

    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Empty"),
        TEXT("Com_Texture_Hide_All"), reinterpret_cast<CComponent**>(&anm_Idle_Desc.texture[Hide]))))
        return E_FAIL;

    CAnimation::EditAnimationDescription(anm_Idle_Desc, Hide, 7.7f, _float2(-0.02f, -0.02f), _float2(-0.02f, -0.02f));
    CAnimation::EditAnimationDescription(anm_Idle_Desc, Foot_Right, 7.7f, Parts[a], Parts[a]); a++;
    CAnimation::EditAnimationDescription(anm_Idle_Desc, Foot_Left, 7.7f, Parts[a], Parts[a]); a++;
    CAnimation::EditAnimationDescription(anm_Idle_Desc, Body, 7.7f, Parts[a], Parts[a]); a++;
    CAnimation::EditAnimationDescription(anm_Idle_Desc, Eye_Right, 7.7f, Parts[a], Parts[a]); a++;
    CAnimation::EditAnimationDescription(anm_Idle_Desc, Eye_Left, 7.7f, Parts[a], Parts[a]); a++;

    __super::Create_Animation(TEXT("Idle"), anm_Idle_Desc);
    
#pragma endregion
#pragma region RUN

    CAnimation::ANIMATIONDESC anm_Run_Desc;
    anm_Run_Desc.startDuration = 0.6f;
        anm_Run_Desc.endDuration = 0.6f;
    anm_Run_Desc.interval = 0.1f;
    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Empty"),
        TEXT("Com_Texture_Hide_All_2"), reinterpret_cast<CComponent**>(&anm_Run_Desc.texture[Hide]))))
        return E_FAIL;
    if (FAILED(__super::Add_Component(ENUM_CLASS(eCleftDesc->eLevel), TEXT("Prototype_Component_Texture_Cleft_Body_Tilte"),
        TEXT("Com_Texture_Cleft_Body_Tilte"), reinterpret_cast<CComponent**>(&anm_Run_Desc.texture[Body]))))
        return E_FAIL;
    
    CAnimation::EditAnimationDescription(anm_Run_Desc, Hide,        0.6f, _float2(-0.02f, -0.02f), _float2(-0.02f, -0.02f));
    CAnimation::EditAnimationDescription(anm_Run_Desc, Foot_Right,  0.6f, _float2(-0.09f, -0.12f), _float2(-0.15f, -0.12f), 32.f, -0.4f);
    CAnimation::EditAnimationDescription(anm_Run_Desc, Foot_Left,   0.6f, _float2(0.11f, -0.12f), _float2(0.15f, -0.12f),-0.25f,30.f);
    CAnimation::EditAnimationDescription(anm_Run_Desc, Body,        0.6f, _float2(0.f, -0.02f), _float2(0.f, -0.02f));
    CAnimation::EditAnimationDescription(anm_Run_Desc, Eye_Right,   0.6f, _float2(-0.08f, -0.03f), _float2(-0.08f, -0.03f));
    CAnimation::EditAnimationDescription(anm_Run_Desc, Eye_Left,    0.6f, _float2(-0.01f, -0.025f), _float2(-0.01f, -0.025f));

    __super::Create_Animation(TEXT("Run"), anm_Run_Desc);
#pragma endregion

#pragma region HIDE

    a = 0;

    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Empty"),
        TEXT("Com_Texture_Hide_Cleft_Body"), reinterpret_cast<CComponent**>(&anm_Hide_Desc.texture[Body]))))
        return E_FAIL;

    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Empty"),
        TEXT("Com_Texture_Hide_Foot_Left"), reinterpret_cast<CComponent**>(&anm_Hide_Desc.texture[Foot_Left]))))
        return E_FAIL;

    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Empty"),
        TEXT("Com_Texture_Hide_Foot_Right"), reinterpret_cast<CComponent**>(&anm_Hide_Desc.texture[Foot_Right]))))
        return E_FAIL;

    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Empty"),
        TEXT("Com_Texture_Hide_Eye_Left"), reinterpret_cast<CComponent**>(&anm_Hide_Desc.texture[Eye_Left]))))
        return E_FAIL;

    if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Empty"),
        TEXT("Com_Texture_Hide_Eye_Right"), reinterpret_cast<CComponent**>(&anm_Hide_Desc.texture[Eye_Right]))))
        return E_FAIL;

    CAnimation::EditAnimationDescription(anm_Hide_Desc, Foot_Right, 7.7f, Parts[a], Parts[a]); a++;
    CAnimation::EditAnimationDescription(anm_Hide_Desc, Foot_Left, 7.7f, Parts[a], Parts[a]); a++;
    CAnimation::EditAnimationDescription(anm_Hide_Desc, Body, 7.7f, Parts[a], Parts[a]); a++;
    CAnimation::EditAnimationDescription(anm_Hide_Desc, Eye_Right, 7.7f, Parts[a], Parts[a]); a++;
    CAnimation::EditAnimationDescription(anm_Hide_Desc, Eye_Left, 7.7f, Parts[a], Parts[a]); a++;

    __super::Create_Animation(TEXT("Hide"), anm_Hide_Desc);

#pragma endregion

    return S_OK;
}

void CCleft::Destroy()
{
    __super::Destroy();
    m_pGameInstance->UnSubscribe(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("ViewChange"), this);
}

void CCleft::On_Collision_Enter(CCollider* pOther)
{
    if (!(m_pAnimator->Get_PlayingAnimationName() == TEXT("Hide")))
        __super::On_Collision_Enter(pOther);
}

CCleft* CCleft::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
    CCleft* pInstance = new CCleft(pGraphic_Device);
    if (FAILED(pInstance->Initialize_Prototype()))
    {
        MSG_BOX(TEXT("Failed to Create : Cleft"));
        Safe_Release(pInstance);
    }
    return pInstance;
}

CGameObject* CCleft::Clone(void* pArg)
{
    CCleft* pInstance = new CCleft(*this);

    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX(TEXT("Failed to Cloned : Cleft"));
        Safe_Release(pInstance);
    }
    return pInstance;
}

void CCleft::Free()
{
    __super::Free();
    Safe_Release(m_pPlayerTransform);
}