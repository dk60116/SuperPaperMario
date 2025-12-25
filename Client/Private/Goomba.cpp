#include "Goomba.h"

CGoomba::CGoomba(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CMonster{ pGraphic_Device }
{
}

CGoomba::CGoomba(const CGoomba& Prototype)
	: CMonster(Prototype)
{
}

HRESULT CGoomba::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	return S_OK;
}

HRESULT CGoomba::Initialize(void* pArg)
{
	if (nullptr == pArg)
		return E_FAIL;

	GOOMBA_DESC* pGoombaDesc = static_cast<GOOMBA_DESC*>(pArg);

	if (FAILED(__super::Initialize(pGoombaDesc)))
		return E_FAIL;

	if (FAILED(Ready_Components(pGoombaDesc)))
		return E_FAIL;

	m_pAnimator->Play_LinkedAnimation({ TEXT("Run_Start") ,TEXT("Run_Up"),TEXT("Run_Back") }, 0.5f);

	m_pGameInstance->Subscribe(m_iLevel, TEXT("ViewChange"), this, [this](void*) {
		m_IsChanged = true;
		m_IsOrtho = !m_IsOrtho;
		});

	m_iHp = 1;

	return S_OK;
}

void CGoomba::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CGoomba::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
	if (m_pAnimator->Get_PlayingAnimationName() == TEXT("Damaged"))
		return;
	if (m_fCamDistance > 32.f)
		return;
	if (m_IsChanged && m_fTurnTime >= 4.5f) {
		m_IsChanged = false;
		RotateY90();
		m_fTurnTime = 0.f;
	}
	__super::Move(fTimeDelta);
	m_fTurnTime += fTimeDelta;
}

void CGoomba::Late_Update(_float fTimeDelta)
{
	if (m_IsDead)
		return;
	__super::Late_Update(fTimeDelta);

}

HRESULT CGoomba::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;

	return S_OK;
}

const _uint CGoomba::Get_Hp() const
{
	return m_iHp;
}

void CGoomba::On_Collision_Enter(CGameObject* pOther, const _float3& vPush)
{
	__super::On_Collision_Enter(pOther, vPush);
}

HRESULT CGoomba::Ready_Components(GOOMBA_DESC* eGoombaDesc)
{

	for (_uint i = 0; i < State_Count; ++i)
	{
		m_mStateMap.emplace(i, false);
		m_mPrevStateMap.emplace(i, false);
	}
	m_eLevel = eGoombaDesc->eLevel;
	HRESULT result = S_OK;

	m_vOffset = _float3(0.f, -0.2f, 0.f);

	result = __super::Create_PartsInfo(eGoombaDesc->eLevel, Foot_Right, TEXT("GoombaPart_Foot_Right"), _float3(0.15f, -0.09f, 0.f));
	result = __super::Create_PartsInfo(eGoombaDesc->eLevel, Foot_Left, TEXT("GoombaPart_Foot_Left"), _float3(0.15f, -0.09f, 0.f));
	result = __super::Create_PartsInfo(eGoombaDesc->eLevel, Body, TEXT("GoombaPart_Body"), _float3(0.f, 0.f, 0.f));
	result = __super::Create_PartsInfo(eGoombaDesc->eLevel, Head, TEXT("GoombaPart_Head"), _float3(0.f, 0.1f, 0.f));
	result = __super::Create_PartsInfo(eGoombaDesc->eLevel, Mouth, TEXT("GoombaPart_Mouth"), _float3(0.06f, -0.22f, 0.f));
	result = __super::Create_PartsInfo(eGoombaDesc->eLevel, EyeBrush_Left, TEXT("GoombaPart_EyeBrush_Left"), _float3(0.06f, -0.22f, 0.f));
	result = __super::Create_PartsInfo(eGoombaDesc->eLevel, EyeBrush_Right, TEXT("GoombaPart_EyeBrush_Right"), _float3(0.06f, -0.22f, 0.f));
	CAnimator2D::ANIMATORDESC animatorDesc = { this, L"Animator_Goomba" };
	__super::Create_Animator(animatorDesc);

#pragma region IDLE


	CAnimation::ANIMATIONDESC anm_Idle_Desc;

	anm_Idle_Desc.startDuration = 0.7f;
	anm_Idle_Desc.interval = 0.25f;

	CAnimation::EditAnimationDescription(anm_Idle_Desc, Body, 0.7f, _float2(0.f, 0.f), _float2(0.f, 0.f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Head, 0.7f, _float2(0.f, 0.28f), _float2(0.0f, 0.28f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Foot_Left, 0.7f, _float2(-0.19f, -0.09f), _float2(-0.08f, -0.09f), 0, 0.f);
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Foot_Right, 0.7f, _float2(0.19f, -0.09f), _float2(0.19f, -0.09f), 0, 30.f);
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Mouth, 0.7f, _float2(-0.018f, 0.17f), _float2(-0.018f, 0.17f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, EyeBrush_Left, 0.7f, _float2(-0.13f, 0.48f), _float2(-0.13f, 0.48f),0.f,2.f);
	CAnimation::EditAnimationDescription(anm_Idle_Desc, EyeBrush_Right, 0.7f, _float2(0.11f, 0.48f), _float2(0.11f, 0.48f), 0.f, 2.f);

	__super::Create_Animation(L"Idle",   anm_Idle_Desc);

#pragma endregion 

#pragma region RUN

	CAnimation::ANIMATIONDESC anm_Run_Start_Desc;
	_float RunTime = 0.5f;
	anm_Run_Start_Desc.startDuration = RunTime;
	anm_Run_Start_Desc.interval = 0.25f;

	CAnimation::EditAnimationDescription(anm_Run_Start_Desc, Body, RunTime, _float2(0.f, 0.f), _float2(0.f, 0.f));
	CAnimation::EditAnimationDescription(anm_Run_Start_Desc, Head, RunTime, _float2(0.f, 0.28f), _float2(0.0f, 0.28f));
	CAnimation::EditAnimationDescription(anm_Run_Start_Desc, Foot_Left, RunTime, _float2(-0.19f, -0.09f), _float2(-0.08f, -0.13f), 0, 0.f);
	CAnimation::EditAnimationDescription(anm_Run_Start_Desc, Foot_Right, RunTime, _float2(0.19f, -0.09f), _float2(0.19f, -0.0f), 0, 30.f);
	CAnimation::EditAnimationDescription(anm_Run_Start_Desc, Mouth, RunTime, _float2(-0.018f, 0.17f), _float2(-0.018f, 0.17f));
	CAnimation::EditAnimationDescription(anm_Run_Start_Desc, EyeBrush_Left, RunTime, _float2(-0.13f, 0.48f), _float2(-0.13f, 0.48f));
	CAnimation::EditAnimationDescription(anm_Run_Start_Desc, EyeBrush_Right, RunTime, _float2(0.11f, 0.48f), _float2(0.11f, 0.48f));
	__super::Create_Animation(L"Run_Start", anm_Run_Start_Desc);

	CAnimation::ANIMATIONDESC anm_Run_Up_Desc;

	anm_Run_Up_Desc.startDuration = RunTime;

	CAnimation::EditAnimationDescription(anm_Run_Up_Desc, Body, RunTime, _float2(0.f, 0.f), _float2(0.f, 0.f));
	CAnimation::EditAnimationDescription(anm_Run_Up_Desc, Head, RunTime, _float2(0.f, 0.28f), _float2(0.0f, 0.28f));
	CAnimation::EditAnimationDescription(anm_Run_Up_Desc, Foot_Left, RunTime, _float2(-0.08f, -0.13f), _float2(-0.08f, -0.09f), 0, 0.f);
	CAnimation::EditAnimationDescription(anm_Run_Up_Desc, Foot_Right, RunTime, _float2(0.19f, -0.0f), _float2(0.13f, -0.1f), -31.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Run_Up_Desc, Mouth, RunTime, _float2(-0.018f, 0.17f), _float2(-0.018f, 0.17f));
	CAnimation::EditAnimationDescription(anm_Run_Up_Desc, EyeBrush_Left, RunTime, _float2(-0.13f, 0.48f), _float2(-0.14f, 0.485f), 0.f, 3.f);
	CAnimation::EditAnimationDescription(anm_Run_Up_Desc, EyeBrush_Right, RunTime, _float2(0.11f, 0.48f), _float2(0.115f, 0.48f), 0.f, 3.f);

	__super::Create_Animation(L"Run_Up", anm_Run_Up_Desc);

	CAnimation::ANIMATIONDESC anm_Run_Back_Desc;

	anm_Run_Back_Desc.startDuration = RunTime;

	//오른발 내리는 것을 갖고오기.
	CAnimation::EditAnimationDescription(anm_Run_Back_Desc, Body, RunTime, _float2(0.f, 0.f), _float2(0.f, 0.f));
	CAnimation::EditAnimationDescription(anm_Run_Back_Desc, Head, RunTime, _float2(0.f, 0.28f), _float2(0.0f, 0.28f));
	CAnimation::EditAnimationDescription(anm_Run_Back_Desc, Foot_Left, RunTime, _float2(-0.08f, -0.09f), _float2(-0.19f, -0.09f), 0, 0.f);
	CAnimation::EditAnimationDescription(anm_Run_Back_Desc, Foot_Right, RunTime, _float2(0.13f, -0.1f), _float2(0.19f, -0.1f));
	CAnimation::EditAnimationDescription(anm_Run_Back_Desc, EyeBrush_Left, RunTime, _float2(-0.14f, 0.485f), _float2(-0.13f, 0.48f));
	CAnimation::EditAnimationDescription(anm_Run_Back_Desc, EyeBrush_Right, RunTime, _float2(0.115f, 0.48f), _float2(0.11f, 0.48f));

	__super::Create_Animation(L"Run_Back", anm_Run_Back_Desc);
#pragma endregion


	CAnimation::ANIMATIONDESC anm_Damaged_Desc;

	_float duration = anm_Damaged_Desc.startDuration = anm_Damaged_Desc.endDuration = 0.1f;

	if (FAILED(__super::Add_Component(ENUM_CLASS(eGoombaDesc->eLevel), L"Prototype_Component_Texture_GoombaPart_Body_Hurt",
		L"Com_Texture_GoombaPart_Body_Hurt", reinterpret_cast<CComponent**>(&anm_Damaged_Desc.texture[Foot_Left]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(eGoombaDesc->eLevel), L"Prototype_Component_Texture_GoombaPart_Head_Hurt",
		L"Com_Texture_GoombaPart_Head_Hurt", reinterpret_cast<CComponent**>(&anm_Damaged_Desc.texture[Body]))))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(eGoombaDesc->eLevel), L"Prototype_Component_Texture_GoombaPart_Mouth_Hurt",
		L"Com_Texture_GoombaPart_Mouth_Hurt", reinterpret_cast<CComponent**>(&anm_Damaged_Desc.texture[Head]))))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(eGoombaDesc->eLevel), L"Prototype_Component_Texture_GoombaPart_EyeBrush_Hurt_Left",
		L"Com_Texture_GoombaPart_EyeBrush_Hurt_Left", reinterpret_cast<CComponent**>(&anm_Damaged_Desc.texture[Foot_Right]))))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(eGoombaDesc->eLevel), L"Prototype_Component_Texture_GoombaPart_EyeBrush_Hurt_Right",
		L"Com_Texture_GoombaPart_EyeBrush_Hurt_Right", reinterpret_cast<CComponent**>(&anm_Damaged_Desc.texture[Mouth]))))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(eGoombaDesc->eLevel), L"Prototype_Component_Texture_GoombaPart_Foot_Hurt_Left",
		L"Com_Texture_GoombaPart_Foot_Hurt_Left", reinterpret_cast<CComponent**>(&anm_Damaged_Desc.texture[EyeBrush_Left]))))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(eGoombaDesc->eLevel), L"Prototype_Component_Texture_GoombaPart_Foot_Hurt_Right",
		L"Com_Texture_GoombaPart_Foot_Hurt_Right", reinterpret_cast<CComponent**>(&anm_Damaged_Desc.texture[EyeBrush_Right]))))
		return E_FAIL;

	//꼼수 : 발 두 개를 눈썹들 위치에, 
	//enum GoombaBodyParts { Body,       Head, Mouth, EyeBrush_Left, EyeBrush_Right, Foot_Left,     Foot_Right };
	// 을 아래 위치에 대입
	// enum GoombaBodyParts { Foot_Left, Body, Head,  Foot_Right,    Mouth,		     EyeBrush_Left, EyeBrush_Right };

	CAnimation::EditAnimationDescription(anm_Damaged_Desc, Foot_Left, duration, _float2(0.f, 0.f), _float2(0.f, 0.f));
	CAnimation::EditAnimationDescription(anm_Damaged_Desc, Body, duration, _float2(-0.01f, 0.28f), _float2(0.01f, 0.28f));
	CAnimation::EditAnimationDescription(anm_Damaged_Desc, EyeBrush_Left, duration, _float2(-0.19f, 0.1f), _float2(-0.19f, -0.03f), 0.f, 1.f);
	CAnimation::EditAnimationDescription(anm_Damaged_Desc, EyeBrush_Right, duration, _float2(0.19f, -0.03f), _float2(0.19f, 0.1f));
	CAnimation::EditAnimationDescription(anm_Damaged_Desc, Head, duration, _float2(-0.029f, 0.17f), _float2(-0.007f, 0.17f));
	CAnimation::EditAnimationDescription(anm_Damaged_Desc, Foot_Right, duration, _float2(-0.14f, 0.48f), _float2(-0.12f, 0.48f), 0.f, 2.f);
	CAnimation::EditAnimationDescription(anm_Damaged_Desc, Mouth, duration, _float2(0.10f, 0.48f), _float2(0.12f, 0.48f));

	__super::Create_Animation(L"Damaged", anm_Damaged_Desc);

	m_pBodyTransform->Set_State(STATE::SCALE, _float3(0.7f, 0.7f, 0.7f));

	return result;
}

void CGoomba::RotateY90()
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

void CGoomba::Get_Damaged(const _uint damage)
{
	__super::Get_Damaged(damage);
	if (m_pAnimator->Get_PlayingAnimationName() != TEXT("Damaged"))
	{
		
		m_iHp <= 0 ?
			m_pAnimator->Play_LinkedAnimation({ TEXT("Damaged") }) :
			PlayAnimation(TEXT("Damaged"));
	}
}

void CGoomba::On_Collision_Enter(CCollider* pOther)
{
	__super::On_Collision_Enter(pOther);
}

void CGoomba::Destroy()
{
	__super::Destroy();

}

CGoomba* CGoomba::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CGoomba* pInstance = new CGoomba(pGraphic_Device);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Created : CGoomba"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CGoomba::Clone(void* pArg)
{
	CGoomba* pInstance = new CGoomba(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CGoomba"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CGoomba::Free()
{
	__super::Free();
	
}
