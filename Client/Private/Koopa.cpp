#include"KoopaShell.h"

CKoopa::CKoopa(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CMonster{ pGraphic_Device }
{
}

CKoopa::CKoopa(const CKoopa& Prototype)
	: CMonster(Prototype)
{
}

HRESULT CKoopa::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	return S_OK;
}

HRESULT CKoopa::Initialize(void* pArg)
{
	if (nullptr == pArg)
		return E_FAIL;

	KOOPA_DESC* pKoopaDesc = static_cast<KOOPA_DESC*>(pArg);

	if (FAILED(__super::Initialize(pKoopaDesc)))
		return E_FAIL;

	if (FAILED(Ready_Components(pKoopaDesc)))
		return E_FAIL;

	m_fDeadLimit = 0.01f;
	m_pAnimator->Play_LinkedAnimation({ TEXT("Run1"),TEXT("Run2") });
	pKoopaDesc->isWinged ? m_iHp = 2 : m_iHp = 1;

	m_pGameInstance->Subscribe(m_iLevel, TEXT("ViewChange"), this, [this](void*) {
		m_IsOrtho = !m_IsOrtho;
		});

	return S_OK;
}

void CKoopa::Priority_Update(_float fTimeDelta)
{

	__super::Priority_Update(fTimeDelta);

	m_fTimeDelta = fTimeDelta;
}

void CKoopa::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
	if (m_fCamDistance > 30.f)
		return;

	__super::Move(fTimeDelta);
	m_fTime += fTimeDelta;
}

void CKoopa::Late_Update(_float fTimeDelta)
{
	if (m_IsDead)
		return;
	__super::Late_Update(fTimeDelta);
	if (m_fCamDistance > 30.f)
		return;


}

HRESULT CKoopa::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;

	return S_OK;
}

const _uint CKoopa::Get_Hp() const
{
	return m_iHp;
}

void CKoopa::On_Collision_Enter(CCollider* pOther)
{
	__super::On_Collision_Enter(pOther);
}

HRESULT CKoopa::Ready_Components(KOOPA_DESC* eKoopaDesc)
{
	for (_uint i = 0; i < State_Count; ++i)
	{
		m_mStateMap.emplace(i, false);
		m_mPrevStateMap.emplace(i, false);
	}
	HRESULT result = S_OK;

	m_vOffset = _float3(0.f, -0.2f, 0.f);

	result = __super::Create_PartsInfo(eKoopaDesc->eLevel, Foot_Left, TEXT("KoopaPart_Foot_Left"), _float3(0.15f, -0.09f, 0.f));
	result = __super::Create_PartsInfo(eKoopaDesc->eLevel, Arm_Left, TEXT("KoopaPart_Arm_Left"), _float3(0.f, 0.1f, 0.f));
	result = __super::Create_PartsInfo(eKoopaDesc->eLevel, Body, TEXT("KoopaPart_Body"), _float3(0.f, 0.1f, 0.f));
	result = __super::Create_PartsInfo(eKoopaDesc->eLevel, Chin, TEXT("KoopaPart_Chin"), _float3(0.f, 0.1f, 0.f));
	result = __super::Create_PartsInfo(eKoopaDesc->eLevel, Head, TEXT("KoopaPart_Head"), _float3(0.f, 0.1f, 0.f));
	result = __super::Create_PartsInfo(eKoopaDesc->eLevel, Neck, TEXT("KoopaPart_Neck"), _float3(0.f, 0.1f, 0.f));
	result = __super::Create_PartsInfo(eKoopaDesc->eLevel, Foot_Right, TEXT("KoopaPart_Foot_Right"), _float3(0.f, 0.1f, 0.f));
	result = __super::Create_PartsInfo(eKoopaDesc->eLevel, Arm_Right, TEXT("KoopaPart_Arm_Right"), _float3(0.15f, -0.09f, 0.f));
	if (eKoopaDesc->isWinged)
	{
		result = __super::Create_PartsInfo(eKoopaDesc->eLevel, Wing_Left, TEXT("KoopaPart_Wing_Left"), _float3(0.f, 0.f, 0.f));
		result = __super::Create_PartsInfo(eKoopaDesc->eLevel, Wing_Right, TEXT("KoopaPart_Wing_Right"), _float3(0.f, 0.1f, 0.f));
	}
	CAnimator2D::ANIMATORDESC animatorDesc = { this, L"Animator_Koopa" };
	__super::Create_Animator(animatorDesc);
	CAnimation::ANIMATIONDESC anm_Idle_With_Wing_Desc;
#pragma region Idle
	anm_Idle_With_Wing_Desc.startDuration = 7.7f;
	anm_Idle_With_Wing_Desc.endDuration = 7.7f;
	vector<_float2> asd{};
	asd.reserve(10);
	//왼발
	asd.push_back(_float2(0.12f, -0.03f));
	//왼팔
	asd.push_back(_float2(0.108f, 0.12f));
	//왼날개
	asd.push_back(_float2(0.33f, 0.28f));
	//몸통
	asd.push_back(_float2(0.143f, 0.14f));
	//턱
	asd.push_back(_float2(0.f, 0.295f));
	//머리
	asd.push_back(_float2(0.f, 0.39f));
	//목
	asd.push_back(_float2(0.07f, 0.27f));
	//오른발
	asd.push_back(_float2(0.04f, -0.03f));
	//오른팔
	asd.push_back(_float2(0.03f, 0.12f));
	//오른날개
	asd.push_back(_float2(0.25f, 0.28f));

	CAnimation::EditAnimationDescription(anm_Idle_With_Wing_Desc, Foot_Left, 7.7f, asd[0], asd[0]);
	CAnimation::EditAnimationDescription(anm_Idle_With_Wing_Desc, Arm_Left, 7.7f, asd[1], asd[1] - _float2(0.f, 0.02f));
	CAnimation::EditAnimationDescription(anm_Idle_With_Wing_Desc, Wing_Left, 7.7f, asd[2], asd[2] - _float2(0.f, 0.02f));
	CAnimation::EditAnimationDescription(anm_Idle_With_Wing_Desc, Body, 7.7f, asd[3], asd[3] - _float2(0.f, 0.02f));
	CAnimation::EditAnimationDescription(anm_Idle_With_Wing_Desc, Chin, 7.7f, asd[4], asd[4] - _float2(0.f, 0.02f));
	CAnimation::EditAnimationDescription(anm_Idle_With_Wing_Desc, Head, 7.7f, asd[5], asd[5] - _float2(0.f, 0.02f));
	CAnimation::EditAnimationDescription(anm_Idle_With_Wing_Desc, Neck, 7.7f, asd[6], asd[6] - _float2(0.f, 0.02f));
	CAnimation::EditAnimationDescription(anm_Idle_With_Wing_Desc, Foot_Right, 7.7f, asd[7], asd[7]);
	CAnimation::EditAnimationDescription(anm_Idle_With_Wing_Desc, Arm_Right, 7.7f, asd[8], asd[8] - _float2(0.f, 0.02f));
	CAnimation::EditAnimationDescription(anm_Idle_With_Wing_Desc, Wing_Right, 7.7f, asd[9], asd[9] - _float2(0.f, 0.02f));
	__super::Create_Animation(L"Idle_With_Wing", anm_Idle_With_Wing_Desc);
	CAnimation::ANIMATIONDESC anm_Idle_Desc{};

	anm_Idle_Desc.startDuration = 7.7f;
	anm_Idle_Desc.endDuration = 7.7f;
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Foot_Left, 7.7f, asd[0], asd[0]);
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Arm_Left, 7.7f, asd[1], asd[1] - _float2(0.f, 0.02f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Body, 7.7f, asd[3], asd[3] - _float2(0.f, 0.02f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Chin, 7.7f, asd[4], asd[4] - _float2(0.f, 0.02f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Head, 7.7f, asd[5], asd[5] - _float2(0.f, 0.02f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Neck, 7.7f, asd[6], asd[6] - _float2(0.f, 0.02f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Foot_Right, 7.7f, asd[7], asd[7]);
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Arm_Right, 7.7f, asd[8], asd[8] - _float2(0.f, 0.02f));
	__super::Create_Animation(L"Idle", anm_Idle_Desc);
#pragma endregion

#pragma region Run
	CAnimation::ANIMATIONDESC anm_Run1_Desc;

	_float duration = anm_Run1_Desc.startDuration
		= anm_Run1_Desc.endDuration = 0.2f;

	CAnimation::EditAnimationDescription(anm_Run1_Desc, Foot_Left, duration, _float2(0.12f, -0.03f), _float2(-0.06f, 0.03f), 0.f, -30.f);
	CAnimation::EditAnimationDescription(anm_Run1_Desc, Foot_Right, duration, _float2(0.04f, -0.03f), _float2(0.24f, 0.01f), 0.f, 20.f);
	CAnimation::EditAnimationDescription(anm_Run1_Desc, Arm_Left, duration, _float2(0.108f, 0.12f), _float2(0.108f, 0.12f));
	CAnimation::EditAnimationDescription(anm_Run1_Desc, Body, duration, _float2(0.143f, 0.14f), _float2(0.143f, 0.14f));
	CAnimation::EditAnimationDescription(anm_Run1_Desc, Chin, duration, _float2(0.f, 0.295f), _float2(0.f, 0.294f));
	CAnimation::EditAnimationDescription(anm_Run1_Desc, Head, duration, _float2(0.f, 0.39f), _float2(0.f, 0.38f));
	CAnimation::EditAnimationDescription(anm_Run1_Desc, Neck, duration, _float2(0.07f, 0.27f), _float2(0.07f, 0.27f));
	CAnimation::EditAnimationDescription(anm_Run1_Desc, Arm_Right, duration, _float2(0.03f, 0.12f), _float2(0.03f, 0.12f));

	__super::Create_Animation(L"Run1", anm_Run1_Desc);

	CAnimation::ANIMATIONDESC anm_Run2_Desc;

	anm_Run2_Desc.startDuration = anm_Run2_Desc.endDuration = duration;

	CAnimation::EditAnimationDescription(anm_Run2_Desc, Foot_Left, duration, _float2(0.12f, -0.03f), _float2(0.24f, 0.01f), 0.f, 20.f);
	CAnimation::EditAnimationDescription(anm_Run2_Desc, Foot_Right, duration, _float2(0.04f, -0.03f), _float2(-0.06f, 0.03f), 0.f, -30.f);
	CAnimation::EditAnimationDescription(anm_Run2_Desc, Arm_Left, duration, _float2(0.108f, 0.12f), _float2(0.108f, 0.12f));
	CAnimation::EditAnimationDescription(anm_Run2_Desc, Body, duration, _float2(0.143f, 0.14f), _float2(0.143f, 0.14f));
	CAnimation::EditAnimationDescription(anm_Run2_Desc, Chin, duration, _float2(0.f, 0.295f), _float2(0.f, 0.294f));
	CAnimation::EditAnimationDescription(anm_Run2_Desc, Head, duration, _float2(0.f, 0.39f), _float2(0.f, 0.38f));
	CAnimation::EditAnimationDescription(anm_Run2_Desc, Neck, duration, _float2(0.07f, 0.27f), _float2(0.07f, 0.27f));
	CAnimation::EditAnimationDescription(anm_Run2_Desc, Arm_Right, duration, _float2(0.03f, 0.12f), _float2(0.03f, 0.12f));

	__super::Create_Animation(L"Run2", anm_Run2_Desc);
#pragma endregion
	m_fSize = _float3(1.f, 1.f, 1.f);
	return S_OK;
}

void CKoopa::Destroy()
{
	__super::Destroy();

	CKoopaShell::KOOPASHELL_DESC pDesc{};
	pDesc.iLevel = m_iLevel;
	pDesc.eLevel = static_cast<LEVEL>(m_iLevel);
	pDesc.vStartPos = m_pBodyTransform->Get_State(STATE::POSITION);
	pDesc.IsOrtho = m_IsOrtho;
	FAILED(m_pGameInstance->Add_GameObject_ToLayer(m_iLevel, TEXT("Layer_Monster"), m_iLevel, TEXT("Prototype_GameObject_KoopaShell"), &pDesc));
	return;
}

void CKoopa::RotateY90()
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

CKoopa* CKoopa::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CKoopa* pInstance = new CKoopa(pGraphic_Device);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Created : CKoopa"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CKoopa::Clone(void* pArg)
{
	CKoopa* pInstance = new CKoopa(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CKoopa"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CKoopa::Free()
{
	__super::Free();

}
