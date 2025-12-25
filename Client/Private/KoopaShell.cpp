#include "KoopaShell.h"

CKoopaShell::CKoopaShell(LPDIRECT3DDEVICE9 pGraphic_Device)
	:CMonster(pGraphic_Device)
{
}

CKoopaShell::CKoopaShell(const CKoopaShell& Prototype)
	:CMonster(Prototype)
{
}



HRESULT CKoopaShell::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	return S_OK;
}

HRESULT CKoopaShell::Initialize(void* pArg)
{
	KOOPASHELL_DESC* pDesc = static_cast<KOOPASHELL_DESC*>(pArg);

	if (FAILED(__super::Initialize(pDesc)))
		return E_FAIL;

	if (FAILED(Ready_Components(pDesc)))
		return E_FAIL;

	m_eLevel = pDesc->eLevel;
	m_fDeadLimit = 1.f;
	m_iHp = 1;
	
	if (!pDesc->IsOrtho)
	{
		auto myPos = ToPxExVec3(m_pBodyTransform->Get_State(STATE::POSITION));

		m_pCollider->setPosition(myPos);
		m_pPhysics->Change_Collider(m_pCollider);
		m_IsOrtho = !m_IsOrtho;
		m_pBodyTransform->Set_Rotation(_float3(0.f, 90.f, 0.f));
	}
	m_pGameInstance->Subscribe(m_iLevel, TEXT("ViewChange"), this, [this](void*) {
		m_IsOrtho = !m_IsOrtho;
		});
	return S_OK;
}

void CKoopaShell::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
	if (m_fCamDistance > 32.f)
		return;
}

void CKoopaShell::Update(_float fTimeDelta)
{
	CTransform* pTransform = m_pBodyTransform;

	__super::Update(fTimeDelta);
	if (m_IsDead)
		return;
	if (m_fCamDistance > 32.f)
		return;
	if (m_bIsTurn && m_iHp > 0)
	{
		m_pBodyTransform->Turn(_float3(0.f, 1.f, 0.f), fTimeDelta * 8);
		m_pPhysics->Translate(m_vDir);
	}

}

void CKoopaShell::Late_Update(_float fTimeDelta)
{
	if (m_IsDead)
		return;
	__super::Late_Update(fTimeDelta);
	if (m_fCamDistance > 32.f)
		return;

#ifdef _DEBUG

#endif

}

HRESULT CKoopaShell::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;

	return S_OK;
}

void CKoopaShell::On_Collision_Enter(CGameObject* pOther, const _float3& vPush)
{
	//3D때 충돌
	__super::On_Collision_Enter(pOther, vPush);

	CMario* pPlayer = dynamic_cast<CMario*>(pOther);
	if (pPlayer)
	{
		m_iHp += 1;
		CTransform* pTransform = dynamic_cast<CTransform*>(pPlayer->Get_Component(TEXT("Com_Transform")));

		!m_bIsTurn
			? Object_OverlapEnter(pTransform->Get_State(STATE::POSITION))
			: Shell_Stop();
	}
	else if (dynamic_cast<CKoopaShell*>(pOther))
	{
		m_iHp = 0;
		Get_Damaged(1);
		_float3 vPos = dynamic_cast<CTransform*>(pOther->Get_Component(TEXT("Com_Transform")))->Get_State(STATE::POSITION);
		_float3 MyPos = m_pBodyTransform->Get_State(STATE::POSITION);
		
		_float3 EffectPos = (vPos - MyPos) / 3.f + MyPos;
		m_pGameInstance->PlayEffects(TEXT("Damaged_Effect_Star"), EffectPos);

		_float3 DamagePos = EffectPos + _float3(m_pGameInstance->Rand(-0.3f, 0.4f), 0.6f, 0.f);
		m_pGameInstance->PlayEffects(TEXT("Effect_Damage_Player"), DamagePos);
	}
	else if(CMonster* Monster = dynamic_cast<CMonster*>(pOther))
	{
		_float3 vPos = dynamic_cast<CTransform*>(Monster->Get_Component(TEXT("Com_Transform")))->Get_State(STATE::POSITION);
		_float3 MyPos = m_pBodyTransform->Get_State(STATE::POSITION);
		Object_OverlapEnter(vPos);
		Monster->Damage_With_Effect(vPos, MyPos);

	}
}

void CKoopaShell::On_Collision_Enter(CGameObject* pOther)
{
	//3D 때 벽이랑 충돌?
	//__super::On_Collision_Enter(pOther);
	if (!dynamic_cast<CCollider_Cube*>(pOther) && 
		dynamic_cast<CTransform*>(pOther->Get_Component(TEXT("Com_Transform")))->Get_State(STATE::POSITION).y 
		> m_pBodyTransform->Get_State(STATE::POSITION).y)
	{
		_float3 vPos = dynamic_cast<CTransform*>(pOther->Get_Component(TEXT("Com_Transform")))->Get_State(STATE::POSITION);
		Object_OverlapEnter(vPos);
	}
}

void CKoopaShell::On_Collision_Enter(CCollider* pOther)
{
	if (!dynamic_cast<CCleft*>(pOther->Get_Owner()))
		__super::On_Collision_Enter(pOther);
	//2D 충돌
	CTransform* pTransform = dynamic_cast<CTransform*>(pOther->Get_Owner()->Get_Component(TEXT("Com_Transform")));
	_float3 vPos = pTransform->Get_State(STATE::POSITION);
	_float3 MyPos = m_pBodyTransform->Get_State(STATE::POSITION);

	if (CMario* pPlayer = dynamic_cast<CMario*>(pOther->Get_Owner()))
	{
		!m_bIsTurn
			? Object_OverlapEnter(vPos)
			: Shell_Stop();
	}
	else if (CMonster* pMonster = dynamic_cast<CMonster*>(pOther->Get_Owner()))
	{
		if (CCleft* Cleft = dynamic_cast<CCleft*>(pMonster))
			if (Cleft->Get_PlayAniName() == TEXT("Hide"))
				Object_OverlapEnter(vPos);
	}
	else
	{
		if (vPos.y > MyPos.y)
			Object_OverlapEnter(vPos);
	}
}

void CKoopaShell::Object_OverlapEnter(const _float3& pOtherVec3)
{
	if (m_eMyMode == CCamera::CameraType::PERSPECTIVE && m_pCam->Get_Type() == CCamera::CameraType::OTHORGRAPHIC)
		return;

	m_vDir = m_pBodyTransform->Get_State(STATE::POSITION) - pOtherVec3;
	
	if (m_IsOrtho)
	{
		if (m_vDir.x < 0.f)
			m_vDir.x = -1 * m_vDir.x / m_vDir.x;
		else
			m_vDir.x = m_vDir.x / m_vDir.x;

		m_bisOrtho = true;
		m_vDir /= 10.f;
		m_vDir.y = m_vDir.z = 0.f;
	}
	else
	{
		_float2 v2Distance = _float2(m_vDir.x, m_vDir.z);
		D3DXVec2Normalize(&v2Distance, &v2Distance);
		m_vDir = _float3(v2Distance.x, 0, v2Distance.y);
		m_vDir /= 5.f;
		m_bisOrtho = false;

	}
	m_bIsTurn = true;
}

void CKoopaShell::Shell_Stop()
{
	m_bIsTurn = false;

	m_pCam->Get_Type() == CCamera::CameraType::OTHORGRAPHIC
		? m_pBodyTransform->Set_Rotation(_float3(0.f, 0.f, 0.f))
		: m_pBodyTransform->Set_Rotation(_float3(0.f, 90.f, 0.f));
	m_eMyMode = m_pCam->Get_Type();
}

HRESULT CKoopaShell::Ready_Components(KOOPASHELL_DESC* eKoopaShellDesc)
{
	eKoopaShellDesc->vStartPos.y += 0.3f;
	m_pBodyTransform->Set_State(STATE::POSITION, eKoopaShellDesc->vStartPos);

	m_pCam = dynamic_cast<CCamera*>(m_pGameInstance->Get_GameObject(ENUM_CLASS(eKoopaShellDesc->eLevel), TEXT("Layer_Camera")));
	if (!m_pCam)
		return E_FAIL;
	Safe_AddRef(m_pCam);

	HRESULT result = S_OK;
	result = __super::Create_PartsInfo(eKoopaShellDesc->eLevel, 0, TEXT("KoopaPart_Shell"), _float3(0.f, 0.f, 0.f));

	CAnimator2D::ANIMATORDESC animatorDesc = { this, L"Animator_KoopaShell" };

	__super::Create_Animator(animatorDesc);


	CAnimation::ANIMATIONDESC anm_Idle_Desc;
	anm_Idle_Desc.startDuration = 9999.f;
	CAnimation::EditAnimationDescription(anm_Idle_Desc, 0, 9999.f, _float2(0.f, 0.f), _float2(0.f, 0.f));
	__super::Create_Animation(L"Idle", anm_Idle_Desc);

	m_pBodyTransform->Set_Scale(_float3(0.6f, 0.6f, 0.6f));
	return S_OK;
}

void CKoopaShell::Destroy()
{
	__super::Destroy();

}

CKoopaShell* CKoopaShell::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CKoopaShell* pInstance = new CKoopaShell(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Create : KoopaShell"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

CGameObject* CKoopaShell::Clone(void* pArg)
{
	CKoopaShell* pInstance = new CKoopaShell(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : KoopaShell"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

void CKoopaShell::Free()
{
	__super::Free();

	Safe_Release(m_pCam);
}