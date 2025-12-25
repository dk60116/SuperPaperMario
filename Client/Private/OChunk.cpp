#include "OChunk.h"
#include "Mario.h"
#include "Collider.h"

COChunk::COChunk(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CModularCreature{ pGraphic_Device }
{
}

COChunk::COChunk(const COChunk& Prototype)
	: CModularCreature(Prototype)
{
}

HRESULT COChunk::Initialize_Prototype()
{
	m_eObjectType = CGameObject::OBJECTTYPE::OBJECT_MONSTER;
	m_eCollisionGroup = COLLISIONGROUP::ENEMY;

	return S_OK;
}

HRESULT COChunk::Initialize(void* pArg)
{
	OCHUNK_DESC* pOChunkDesc = static_cast<OCHUNK_DESC*>(pArg);

	if (FAILED(__super::Initialize(pOChunkDesc)))
		return E_FAIL;

	if (FAILED(Ready_Static_Components()))
		return E_FAIL;

	if (FAILED(Ready_Components(pOChunkDesc)))
		return E_FAIL;

	m_pPhysics->Set_Position(_float3(2.f, 1.f, 2.f));
	m_pMario->Get_Physics()->Set_Position(_float3(15.f, 1.f, 0.f));

	m_iMaxHp = 4;
	m_iHp = m_iMaxHp;

	return S_OK;
}

void COChunk::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void COChunk::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);

	m_bNotAction = m_mStateMap[Crouch] || 
		m_mStateMap[TonadoPre] || m_mStateMap[Tonado] ||
		m_mStateMap[Stun] ||
		m_mStateMap[PistolPre] ||
		m_mStateMap[Dead];

	_float3 myPos = m_pBodyTransform->Get_State(STATE::POSITION);
	_float3 marioPos = m_pMario->Get_Transform()->Get_State(STATE::POSITION);

	_float distX = abs(myPos.x - marioPos.x);

	m_mStateMap[IsGround] = m_pPhysics->Is_Ground();
	m_mStateMap[Obserbe] = distX > m_fObserbeDist &&
		m_mStateMap[IsGround] && 
		!m_mStateMap[Punch_Ready] && !m_mStateMap[Punch] &&
		!m_bNotAction;

	if (m_mStateMap[Obserbe])
	{
		if (!m_mPrevStateMap[Obserbe])
		{
			m_pAnimator->Play_LinkedAnimation({ L"Run_First", L"Run_Second" });
		}

		Update_Move(fTimeDelta);
	}
	else if (!m_mStateMap[Obserbe])
	{
		if (m_mPrevStateMap[Obserbe] && !m_bNotAction)
		{
			m_pAnimator->StopLink();
			m_pAnimator->ChangeAnimation(L"Idle");
			m_pAnimator->Play();
			m_mStateMap[Combat] = true;
			m_mStateMap[Punch_Ready] = true;
			m_fPunchCool = 0.3f;
			m_fPunchReadyTime = 0.f;
		}
	}

	Update_Turn(fTimeDelta);

	if (m_mStateMap[Combat])
		Update_Combat(fTimeDelta);
	
	Update_Mario(fTimeDelta);

	if (m_iPunchCount >= 3)
		Update_Skill(fTimeDelta);

	Update_Tonado(fTimeDelta);
	Update_Pistol(fTimeDelta);
	Update_Stun(fTimeDelta);
	Update_HitDelay(fTimeDelta);
	Update_Dead(fTimeDelta);

	Transform_To_Collider();

	Update_Particle(fTimeDelta);

	for (_int i = 0; i < OChunkState_Count; ++i)
		m_mPrevStateMap[i] = m_mStateMap[i];
}

void COChunk::Late_Update(_float fTimeDelta)
{
	if (m_IsDead)
		return;

	__super::Late_Update(fTimeDelta);
}

HRESULT COChunk::Render()
{
	m_bAlphaBlend = false;

	__super::Render();

	if (m_pGameInstance->Is2D())
		m_pColliderCom2D->Render();

	for (auto it = m_mPartsColliders.begin(); it != m_mPartsColliders.end(); ++it)
		(*it).second->Render();

	Render_Particle();

	return S_OK;
}

void COChunk::On_Collision_Enter(CCollider* pOther)
{
	__super::On_Collision_Enter(pOther);
}

void COChunk::On_Collision_Stay(CCollider* pOther)
{
	_float fEpsilon = 0.0001f;
	_float3 vPushVector = {};
	_float fDiff = {};
	_float3 vPos{}, vResult{};
	_float3 vVelocity = m_pPhysics->Get_Velocity();

	if (!m_pGameInstance->Is2D())
		return;

	if (pOther->Get_Owner()->Get_ObjectType() == CGameObject::OBJECTTYPE::OBJECT_MAP ||
		pOther->Get_Owner()->Get_ObjectType() == CGameObject::OBJECTTYPE::OBJECT_EVENT_BLOCK)
	{

		vPushVector = CCollisionUtils::Get_PushVector2D({ m_pColliderCom2D->Get_Min(), m_pColliderCom2D->Get_Max() },
			{ pOther->Get_Min(), pOther->Get_Max() });

		if (vPushVector.y < 0.f && vVelocity.y < 0)
		{
			// 1. 마리오의 바닥 좌표와 블록의 위 좌표 구하기
			_float fMarioBottom = m_pColliderCom2D->Get_Min().y;
			_float fBlockTop = pOther->Get_Max().y - fEpsilon;

			// 2. 둘의 차이(=올려줘야 하는 y 보정값)
			fDiff = fBlockTop - fMarioBottom;

			if (fDiff > 0) // 마리오가 블록 위에 '박힌' 상태일 때만 보정
			{
				vPos = m_pColliderCom2D->Get_Position();
				vResult = vPos;
				vPos.y += fDiff;

				vResult = vPos - vResult;
				m_pColliderCom2D->move(vResult);

				m_pPhysics->Reset_Gravity();
				m_pPhysics->Set_Ground(true);
			}
		}
		else if (vPushVector.y > 0 && vVelocity.y > 0)
		{
			// 1. 마리오의 위 좌표와 블록의 아래 좌표 구하기
			_float fMarioTop = m_pColliderCom2D->Get_Max().y + fEpsilon;
			_float fBlockMin = pOther->Get_Min().y;

			// 2. 둘의 차이(내려줘야 하는 y 보정값)
			fDiff = fMarioTop - fBlockMin;

			if (fDiff > 0) // 마리오가 블록 위에 '박힌' 상태일 때만 보정
			{
				vPos = m_pColliderCom2D->Get_Position();
				vResult = vPos;
				vPos.y -= fDiff;

				vResult = vPos - vResult;
				m_pColliderCom2D->move(vResult);

				m_pPhysics->Reset_Gravity();
				m_pPhysics->Set_VelocityY(-0.1f);
				m_pPhysics->Set_Ground(false);
			}
		}
		else if (vPushVector.x < 0.f)
		{
			if (m_fAccelerationX > 0)
			{
				m_fAccelerationX = 0.f;

				// 1. 마리오의 왼쪽 좌표와 블록의 오른쪽 좌표 구하기
				_float fMarioLeft = m_pColliderCom2D->Get_Min().x;
				_float fBlockRight = pOther->Get_Max().x + fEpsilon;

				// 2. 둘의 차이(올려줘야 하는 x 보정값)
				fDiff = fBlockRight - fMarioLeft;

				if (fDiff > 0) // 마리오가 블록 위에 '박힌' 상태일 때만 보정
				{
					vPos = m_pColliderCom2D->Get_Position();
					vResult = vPos;
					vPos.x += fDiff;
					vResult = vPos - vResult;
					m_pColliderCom2D->move(vResult);
				}
			}
		}
		else if (vPushVector.x > 0.f && D3DXVec3Length(&vVelocity) > 0)
		{

			// 1. 마리오의 오른쪽 좌표와 블록의 왼쪽 좌표 구하기
			_float fMarioRight = m_pColliderCom2D->Get_Max().x + fEpsilon;
			_float fBlockLeft = pOther->Get_Min().x;

			// 2. 둘의 차이(내려줘야 하는 x 보정값)
			fDiff = fMarioRight - fBlockLeft;

			if (fDiff > 0) // 마리오가 블록 왼쪽에 '박힌' 상태일 때만 보정
			{
				vPos = m_pColliderCom2D->Get_Position();
				vResult = vPos;
				vPos.x -= fDiff;
				vResult = vPos - vResult;
				m_pColliderCom2D->move(vResult);
			}
		}
	}
}

void COChunk::On_Collision_Exit(CCollider* pOther)
{
	__super::On_Collision_Exit(pOther);
}

const _uint COChunk::Get_Hp() const
{
	return _uint();
}

const _uint COChunk::Get_MaxHp() const
{
	return _uint();
}

const _bool COChunk::Is_Jumping() const
{
	return _bool();
}

void COChunk::Transform_To_Collider()
{
	m_mPartsColliders[L"Head"]->Set_Position(m_Modules[2]->Get_Transform()->Get_State(STATE::POSITION));
	m_mPartsColliders[L"Hand_Left"]->Set_Position(m_Modules[0]->Get_Transform()->Get_State(STATE::POSITION));
	m_mPartsColliders[L"Hand_Right"]->Set_Position(m_Modules[1]->Get_Transform()->Get_State(STATE::POSITION));

	m_mPartsColliders[L"Head"]->Set_Enable(m_mStateMap[Stun] || m_mStateMap[Shooted_L] || m_mStateMap[ShootReturn]);
	m_mPartsColliders[L"Hand_Left"]->Set_Enable(!m_mStateMap[Stun]);
	m_mPartsColliders[L"Hand_Right"]->Set_Enable(!m_mStateMap[Stun]);
}

void COChunk::On_Collision_Enter(CGameObject* pOther)
{
	
}

void COChunk::On_Collision_Stay(CGameObject* pOther)
{
}

void COChunk::On_Collision_Exit(CGameObject* pOther)
{
}

void COChunk::On_Overlap_Enter(CGameObject* pOther)
{
}

void COChunk::On_Overlap_Stay(CGameObject* pOther)
{
}

void COChunk::On_Overlap_Exit(CGameObject* pOther)
{
}

void COChunk::Update_Combat(_float fTimeDelta)
{
	if (m_bNotAction)
		return;

	m_fPunchReadyTime += fTimeDelta;

	if (m_mStateMap[Damaged])
		return;

	if (m_fPunchReadyTime >= m_fPunchCool)
	{
		if (m_iPunchCount <= 3)
			Play_Punch();
	}

	if (m_mStateMap[Punch])
	{
		m_fPunchTime += fTimeDelta;

		if (m_fPunchTime >= 0.7f)
		{
			m_mStateMap[Punch] = false;
			m_mStateMap[Punch_Ready] = false;

			_float3 myPos = m_pBodyTransform->Get_State(STATE::POSITION);
			_float3 marioPos = m_pMario->Get_Transform()->Get_State(STATE::POSITION);

			_float distX = abs(myPos.x - marioPos.x);

			if (distX > m_fObserbeDist)
				m_mStateMap[Combat] = false;

			m_pAnimator->StopLink();
			m_pAnimator->ChangeAnimation(L"Idle");
			m_pAnimator->Play();
		}
	}
}

void COChunk::Update_Skill(_float fTimeDelta)
{
	m_fSkillTime += fTimeDelta;

	if (m_fSkillTime >= m_fSkillCool)
	{
		Play_Skill();
		m_fSkillTime = 0.f;
		m_iPunchCount = 0;
	}
}

void COChunk::Update_Mario(_float fTimeDelta)
{
	if (m_mStateMap[Tonado] || m_mStateMap[PistolPre] ||
		m_mStateMap[Stun] || m_mStateMap[Dead])
		return;

	_float3 myPos = m_pBodyTransform->Get_State(STATE::POSITION);
	_float3 marioPos = m_pMario->Get_Transform()->Get_State(STATE::POSITION);

	_float distX = abs(myPos.x - marioPos.x);
	_float distY = myPos.y - marioPos.y;

	if (!m_pMario->Get_Physics()->Is_Ground() && m_pMario->Get_Physics()->Get_Velocity().y < 0.f)
	{
		m_mMarioStateMap[M_Fall] = true;
	}
	else
		m_mMarioStateMap[M_Fall] = false;

	if (distX < 1.f && distY < -0.8f && m_mMarioStateMap[M_Fall] && !m_mMarioPrevStateMap[M_Fall])
	{
		if (!m_mPrevStateMap[Crouch])
		{
			m_mStateMap[Crouch] = true;

			m_pAnimator->Stop();
			m_pAnimator->StopLink();
			m_pAnimator->ChangeAnimation(L"Crouch");
			m_pAnimator->Play(false);
		}
	}

	if (m_mStateMap[Crouch])
	{
		if (!m_mPrevStateMap[Crouch])
			m_fCrouchTime = 0.f;

		m_fCrouchTime += fTimeDelta;

		if (m_fCrouchTime >= m_fCrouchDmgTargetTime)
		{
			m_pAnimator->StopLink();
			m_pAnimator->ChangeAnimation(L"Idle");
			m_pAnimator->Play();
			m_mStateMap[Crouch] = false;
		}
	}

	m_mMarioPrevStateMap[M_Fall] = m_mMarioStateMap[M_Fall];
}

void COChunk::Update_Tonado(_float fTimeDelta)
{
	if (m_mStateMap[TonadoPre])
	{
		if (!m_mPrevStateMap[TonadoPre])
			m_fTonadoPreTime = 0.f;

		m_fTonadoPreTime += fTimeDelta;

		if (m_fTonadoPreTime >= m_fTonadoPreTargetTime)
		{
			m_fTonadoPreTime = 0.f;
			m_mStateMap[TonadoPre] = false;
			m_mStateMap[Tonado] = true;
		}
	}

	if (m_mStateMap[Tonado])
	{
		m_pBodyTransform->Turn(_float3(0.f, 1.f, 0.f), fTimeDelta * m_fTonadoSpinSpeed);

		_float3 myPos = m_pBodyTransform->Get_State(STATE::POSITION);
		_float3 marioPos = m_pMario->Get_Transform()->Get_State(STATE::POSITION);

		if (!m_mPrevStateMap[Tonado])
		{
			m_fSpinTime = 0.f;
			m_fTonado_CalcDirTime = 0.f;

			m_fTonadoDirX = myPos.x > marioPos.x ? -1.f : 1.f;
		}

		m_fSpinTime += fTimeDelta;
		m_fTonado_CalcDirTime += fTimeDelta;

		if (m_fTonado_CalcDirTime >= m_fTonado_CalcDirTarget)
		{
			m_fTonadoDirX = myPos.x > marioPos.x ? -1.f : 1.f;
			m_fTonado_CalcDirTime = 0.f;

			if (m_pMario->Is_Jumping())
				m_pPhysics->Add_Force(_float3(0.f, 4.f, 0.f));
		}

		m_pPhysics->Translate(_float3(m_fTonadoDirX * m_fTonadoSpeed * fTimeDelta, 0.f, 0.f));

		if (m_fSpinTime >= m_fSpinTargetTime)
		{
			m_fSpinTime = 0.f;
			m_mStateMap[Tonado] = false;
			m_mStateMap[Stun] = true;
			
			m_pPhysics->Set_Velocity(_float3(0.f, 0.f, 0.f));
			m_pBodyTransform->Set_RotationY(m_mStateMap[Look_Right] ? 180.f : 0.f);

			if (!m_mPrevStateMap[Stun])
			{
				m_pAnimator->StopLink();
				m_pAnimator->ChangeAnimation(L"Stun");
				m_pAnimator->Play();
			}
		}
	}
}

void COChunk::Update_Pistol(_float fTimeDelta)
{
	if (m_mStateMap[PistolPre])
	{
		if (!m_mPrevStateMap[PistolPre])
		{
			m_pAnimator->StopLink();
			m_pAnimator->ChangeAnimation(L"Pistol_Pre");
			m_pAnimator->Play(false);
		}

		m_fPistolTime += fTimeDelta;

		if (m_fPistolTime >= m_fPistolEndTime && !m_mStateMap[PistolShoot])
		{
			m_pBodyTransform->Set_RotationY(m_mStateMap[Look_Right] ? 180.f : 0.f);
			m_mStateMap[PistolShoot] = true;
		}

		if (m_mStateMap[PistolShoot])
		{
			if (!m_mPrevStateMap[PistolShoot])
				m_fPistolShootTime = 0.f;

			m_fPistolShootTime += fTimeDelta;

			if (m_fPistolShootTime >= m_fPistolStoolTargetTime)
			{
				m_pAnimator->ChangeAnimation(L"Pistol_Shoot");
				m_pAnimator->Play(false);
				m_fPistolShootTime = 0.f;

				m_bShootLeft = !m_bShootLeft;

				m_bShootLeft ? m_mStateMap[Shooted_L] = true : m_mStateMap[Shooted_R] = true;
			}

			if (m_mStateMap[Shooted_L])
			{
				if (!m_mPrevStateMap[Shooted_L])
				{
					m_mCombatEffectList[L"Pistol_Left"].enable = true;
					m_pGameInstance->PlayEffectSound(L"OChunk_Punch.wav", CHANNELID::SOUND_OCHUNKPUNCH, 1.f);

					m_Modules[0]->Set_AbleAnimation(false);
					m_vOriginLHPos = m_Modules[0]->Get_Transform()->Get_State(STATE::LOCALPOS);
					m_Modules[0]->Get_Transform()->Do_Move_Local(_float3(-15.f, m_vOriginLHPos.y, m_vOriginLHPos.z), m_fPistolFlyTime);
					m_Modules[0]->Get_Transform()->Do_Turn_Local(_float3(0.f, 0.f, 90.f), m_fPistolFlyTime);
					m_bShootLeft = !m_bShootLeft;

					m_bShootLeft ? m_mStateMap[Shooted_L] = true : m_mStateMap[Shooted_R] = true;
				}

				m_fPistolMoveTime_L += fTimeDelta;

				_float3 pistolLPos_0 = m_Modules[0]->Get_Transform()->Get_State(STATE::POSITION);
				_float3 pistolLPos_1 = m_Modules[0]->Get_Transform()->Get_State(STATE::POSITION);
				pistolLPos_0.y = ((cos(pistolLPos_0.x)) * 0.5f) + 1.75f;
				pistolLPos_1.y = ((cos(pistolLPos_0.x)) * -0.5f) + 1.75f;
				m_mCombatEffectList[L"Pistol_Left"].transform[0]->Set_Position(pistolLPos_0 - _float3(m_mStateMap[Look_Right] ? 0.5f : -0.5f, 0.f, 0.f));
				m_mCombatEffectList[L"Pistol_Left"].transform[1]->Set_Position(pistolLPos_1 - _float3(m_mStateMap[Look_Right] ? 0.5f : -0.5f, 0.f, 0.f));
				m_mCombatEffectList[L"Pistol_Left"].transform[0]->Set_State(STATE::SCALE, _float3(0.2f, 0.1f, 1.f));
				m_mCombatEffectList[L"Pistol_Left"].transform[1]->Set_State(STATE::SCALE, _float3(0.2f, 0.1f, 1.f));

				if (m_fPistolMoveTime_L >= m_pPistolFlyDelay)
				{
					m_fPistolGoTime_L = 0.f;

					m_Modules[0]->Get_Transform()->Do_Move_Local(m_vOriginLHPos + _float3(0.f, -0.5f, 0.f), m_fPistolFlyTime * 0.7f);
					m_Modules[0]->Get_Transform()->Do_Turn_Local(_float3(0.f, 0.f, 0.f), m_fPistolFlyTime * 0.7f);
					m_mStateMap[Shooted_L] = false;
					m_mStateMap[ShootReturn] = true;
				}
			}
			else if (m_mStateMap[Shooted_R])
			{
				if (!m_mPrevStateMap[Shooted_R])
				{
					m_mCombatEffectList[L"Pistol_Right"].enable = true;
					m_pGameInstance->PlayEffectSound(L"OChunk_Punch.wav", CHANNELID::SOUND_OCHUNKPUNCH, 1.f);

					m_Modules[1]->Set_AbleAnimation(false);
					m_vOriginRHPos = m_Modules[1]->Get_Transform()->Get_State(STATE::LOCALPOS);
					m_Modules[1]->Get_Transform()->Do_Move_Local(_float3(-15.f, m_vOriginRHPos.y, m_vOriginRHPos.z), m_fPistolFlyTime);
					m_Modules[1]->Get_Transform()->Do_Turn_Local(_float3(0.f, 0.f, 90.f), m_fPistolFlyTime);
					m_bShootLeft = !m_bShootLeft;
				}

				m_fPistolMoveTime_R += fTimeDelta;

				_float3 pistolRPos_0 = m_Modules[1]->Get_Transform()->Get_State(STATE::POSITION);
				_float3 pistolRPos_1 = m_Modules[1]->Get_Transform()->Get_State(STATE::POSITION);
				pistolRPos_0.y = ((cos(pistolRPos_0.x)) * 0.5f) + 1.2f;
				pistolRPos_1.y = ((cos(pistolRPos_0.x)) * -0.5f) + 1.2f;
				m_mCombatEffectList[L"Pistol_Right"].transform[0]->Set_Position(pistolRPos_0 - _float3(m_mStateMap[Look_Right] ? 0.5f : -0.5f, 0.f, 0.f));
				m_mCombatEffectList[L"Pistol_Right"].transform[1]->Set_Position(pistolRPos_1 - _float3(m_mStateMap[Look_Right] ? 0.5f : -0.5f, 0.f, 0.f));
				m_mCombatEffectList[L"Pistol_Right"].transform[0]->Set_State(STATE::SCALE, _float3(0.2f, 0.1f, 1.f));
				m_mCombatEffectList[L"Pistol_Right"].transform[1]->Set_State(STATE::SCALE, _float3(0.2f, 0.1f, 1.f));

				if (m_fPistolMoveTime_R >= m_pPistolFlyDelay)
				{
					m_fPistolGoTime_R = 0.f;

					m_Modules[1]->Get_Transform()->Do_Move_Local(m_vOriginRHPos + _float3(0.f, -0.5f, 0.f), m_fPistolFlyTime * 0.7f);
					m_Modules[1]->Get_Transform()->Do_Turn_Local(_float3(0.f, 0.f, 0.f), m_fPistolFlyTime * 0.7f);
					m_mStateMap[Shooted_R] = false;
				}
			}

			if (m_mStateMap[ShootReturn])
			{
				if (!m_mPrevStateMap[ShootReturn])
				{
					m_fPistolReturnTimne = 0.f;
				}

				m_fPistolReturnTimne += fTimeDelta;

				if (m_fPistolReturnTimne >= m_fPistolFlyTime * 0.7f)
				{
					m_Modules[0]->Set_AbleAnimation(true);
					m_Modules[1]->Set_AbleAnimation(true);

					m_fPistolTime = 0.f;
					m_fPistolReturnTimne = 0.f;
					m_fPistolShootTime = 0.f;
					m_bShootLeft = true;
					m_fPistolGoTime_L = 0.f;
					m_fPistolGoTime_R = 0.f;
					m_fPistolMoveTime_L = 0.f;
					m_fPistolMoveTime_R = 0.f;
					
					m_mStateMap[PistolPre] = false;
					m_mStateMap[ShootReturn] = false;
					m_mStateMap[PistolShoot] = false;
					m_mStateMap[Shooted_L] = false;
					m_mStateMap[Shooted_R] = false;

					m_pAnimator->ChangeAnimation(L"Idle");
					m_pAnimator->Play();
				}
			}
		}
	}
	
	if (!m_mStateMap[Shooted_L])
		m_mCombatEffectList[L"Pistol_Left"].enable = false;
	if (!m_mStateMap[Shooted_R])
		m_mCombatEffectList[L"Pistol_Right"].enable = false;
}

void COChunk::Update_Stun(_float fTimeDelta)
{
	if (m_mStateMap[Stun])
	{
		m_fStunTime += fTimeDelta;

		if (m_fStunTime >= m_fStunTargetTime)
		{
			m_pAnimator->StopLink();
			m_pAnimator->ChangeAnimation(L"Idle");
			m_pAnimator->Play();

			m_mStateMap[Stun] = false;
			m_mStateMap[Obserbe] = true;

			m_fStunTime = 0.f;
		}
	}
}

void COChunk::Update_HitDelay(_float fTimeDelta)
{
	if (m_mStateMap[Damaged])
	{
		if (!m_mPrevStateMap[Damaged])
		{
			m_fHitTime = 0.f;
		}

		m_fHitTime += fTimeDelta;

		if (m_fHitTime >= m_fHitTargetTime)
		{
			m_fHitTime = 0.f;
			m_mStateMap[Damaged] = false;
		}
	}
}

void COChunk::Update_Dead(_float fTimeDelta)
{
	if (m_mStateMap[Dead])
	{
		m_fDeadTime += fTimeDelta;
		
		if (m_fDeadTime >= m_fDeadTargetTime)
		{

			m_pGameInstance->Publish(ENUM_CLASS(LEVEL::LEVEL_MAIN3), TEXT("Show_End"));

			m_fDeadTime = 0.f;
		}
	}
}

void COChunk::Update_Particle(_float fTimeDelta)
{
	for (auto it = m_mCombatEffectList.begin(); it != m_mCombatEffectList.end(); ++it)
	{
		for (auto it1 = (*it).second.transform.begin(); it1 != (*it).second.transform.end(); ++it1)
			(*it1)->Bind_Timer(fTimeDelta);
	}
}

void COChunk::Render_Particle()
{
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);

	for (auto& [key, effect] : m_mCombatEffectList)
	{
		if (!effect.enable)
			continue;

		for (size_t i = 0; i < effect.rect.size(); ++i)
		{
			const _float3 scale = effect.transform[i]->Get_State(STATE::SCALE);
			constexpr float EPSILON = 1e-4f;

			if (fabsf(scale.x) < EPSILON &&
				fabsf(scale.y) < EPSILON &&
				fabsf(scale.z) < EPSILON)
				continue;

			effect.texture->Bind_Texture();
			effect.transform[i]->Bind_Matrix();
			effect.rect[i]->Bind_Buffers();
			effect.rect[i]->Render();
		}
	}
}

void COChunk::Get_Damage(_uint iDamage)
{
	CConsole::Log("Get_Damage");

	if (m_mStateMap[Stun] || m_mStateMap[Shooted_L] || m_mStateMap[ShootReturn])
	{
		m_Modules[0]->Set_AbleAnimation(true);
		m_Modules[1]->Set_AbleAnimation(true);

		m_fPistolTime = 0.f;
		m_fPistolReturnTimne = 0.f;
		m_fPistolShootTime = 0.f;
		m_bShootLeft = true;
		m_fPistolGoTime_L = 0.f;
		m_fPistolGoTime_R = 0.f;
		m_fPistolMoveTime_L = 0.f;
		m_fPistolMoveTime_R = 0.f;

		m_mStateMap[PistolPre] = false;
		m_mStateMap[ShootReturn] = false;
		m_mStateMap[PistolShoot] = false;
		m_mStateMap[Shooted_L] = false;
		m_mStateMap[Shooted_R] = false;

		m_pMario->Get_Physics()->Set_VelocityY(0.f);
		m_mStateMap[Stun] = false;
		m_mStateMap[Damaged] = true;

		--m_iHp;

		_float3 effectPos = _float3(m_pBodyTransform->Get_State(STATE::POSITION));

		m_pGameInstance->PlayEffects(TEXT("Damaged_Effect_Star"), effectPos + _float3(0.f, 0.5f, 0.f));

		_float3 DamagePos = effectPos + _float3(m_pGameInstance->Rand(-0.3f, 0.4f), 0.6f, 0.f);
		m_pGameInstance->PlayEffects(TEXT("Effect_Damage_Player"), DamagePos);

		m_mPartsColliders[L"Head"]->Set_Enable(m_mStateMap[Stun]);

		m_fStunTime = 0.f;

		if (m_iHp <= 0 && !m_mStateMap[Dead])
		{
			m_pAnimator->StopLink();
			m_pAnimator->ChangeAnimation(L"Dead");
			m_pAnimator->Play(false);
			m_mStateMap[Dead] = true;

			//m_pGameInstance->StopAll();
			m_pGameInstance->StopSound(CHANNELID::SOUND_BGM);
			m_pGameInstance->PlayEffectSound(L"End_Stage.mp3", CHANNELID::SOUND_END_STAGE, 0.5f);
		}
	}
}

void COChunk::Update_Move(_float fTimeDelta)
{
	if (m_bNotAction)
		return;

	_float3 myPos = m_pBodyTransform->Get_State(STATE::POSITION);
	_float3 marioPos = m_pMario->Get_Transform()->Get_State(STATE::POSITION);

	_float distX = abs(myPos.x - marioPos.x);

	_bool isRight = marioPos.x > myPos.x;

	_float dir = isRight ? 1.f : -1.f;
	
	m_pPhysics->Translate(_float3(dir * m_fRunSpeed * fTimeDelta, 0.f, 0.f));
}

void COChunk::Update_Turn(_float fTimeDelta)
{
	if (m_mStateMap[Tonado] || m_mStateMap[PistolShoot] ||
		m_mStateMap[Stun] || m_mStateMap[Damaged] || m_mStateMap[Dead])
		return;

	_float3 myPos = m_pBodyTransform->Get_State(STATE::POSITION);
	_float3 marioPos = m_pMario->Get_Transform()->Get_State(STATE::POSITION);

	_float distX = abs(myPos.x - marioPos.x);

	_bool isRight = marioPos.x > myPos.x;

	_float dir = isRight ? 1.f : -1.f;

	m_mStateMap[Look_Right] = isRight;

	if (m_mStateMap[Look_Right])
	{
		m_pBodyTransform->Turn(_float3(0.f, 1.f, 0.f), fTimeDelta * m_fTurnSpeed);

		if (m_pBodyTransform->Get_State(STATE::ANGLE).y > 179.99f)
			m_pBodyTransform->Set_State(STATE::ANGLE, _float3(0.f, 180.f, 0.f));
	}
	else
	{
		_float angleY = m_pBodyTransform->Get_State(STATE::ANGLE).y;

		m_pBodyTransform->Turn(_float3(0.f, 1.f, 0.f), fTimeDelta * m_fTurnSpeed);

		if (angleY > 350.f || angleY < 10.f)
		{
			m_pBodyTransform->Set_State(STATE::ANGLE, _float3(0.f, 0.f, 0.f));
			m_mStateMap[Turn_Left] = false;
		}
	}
}

void COChunk::Play_Run()
{
	m_pAnimator->StopLink();
	m_pAnimator->Play_LinkedAnimation({ L"Run_First", L"Run_Second" });
}

void COChunk::Play_Punch()
{
	if (m_mStateMap[Crouch])
		return;

	m_fPunchCool = 2.f;
	m_fPunchReadyTime = 0.f;
	m_fPunchTime = 0.f;
	++m_iPunchCount;

	m_pAnimator->StopLink();
	m_pAnimator->ChangeAnimation(L"Punch");
	m_pAnimator->Play(false);

	Play_Effect(L"Punch");
	m_pGameInstance->PlayEffectSound(L"OChunk_Punch.wav", CHANNELID::SOUND_OCHUNKPUNCH, 0.5f);

	m_mStateMap[Punch] = true;
}

void COChunk::Play_Skill()
{
	m_ePlaySkill = (PlaySkill)m_iSkillIndex;

	switch (m_ePlaySkill)
	{
	case Skill_Tonado:
	{
		m_pAnimator->StopLink();
		m_pAnimator->ChangeAnimation(L"Tonado_Ready");
		m_pAnimator->Play(false);
		m_pGameInstance->PlayEffectSound(L"OChunk_Spin_3x.wav", CHANNELID::SOUND_OCHUNKPUNCH, 0.5f);

		m_mStateMap[TonadoPre] = true;
	}
	break;
	case Skill_Pistol:
	{
		m_mStateMap[PistolPre] = true;
	}
	break;
	default:
		break;
	}

	++m_iSkillIndex;

	if (m_iSkillIndex >= Skill_Count)
		m_iSkillIndex = 0;
}

HRESULT COChunk::Ready_Static_Components()
{
	return S_OK;
}

HRESULT COChunk::Ready_Components(OCHUNK_DESC* pOChunkDesc)
{
	HRESULT result = S_OK;

	for (_int i = 0; i < OChunkState_Count; ++i)
		m_mStateMap[i] = false;

	m_vOffset = _float3(0.f, 0.3f, 0.f);

	_float3 size = m_pBodyTransform->Get_State(STATE::SCALE) * 0.5f;

	PxBoxControllerDesc desc;
	desc.halfSideExtent = size.x;
	desc.halfHeight = size.y;
	desc.halfForwardExtent = size.z;
	desc.material = nullptr; // 직접 설정하지 않으면 PhysX 매니저에서 디폴트 material 사용하도록 할거임 
	desc.position = PxExtendedVec3(2.f, 2.f, 2.f); // 초기 위치
	desc.stepOffset = 0.01f; // 0.1 높이 까지는 그냥 계단처럼 이동 가능하게 함 
	desc.slopeLimit = cosf(PxPi / 4); // 45도 경사까지 이동 가능
	desc.contactOffset = 0.01f; // 민감도 낮을 수록 땅에 더 잘 붙음 하지만 땅이 얇을 떄 뚫고 갈 가능성 있음 
	desc.upDirection = PxVec3(0, 1, 0);
	m_pCollider = m_pGameInstance->Create_Controller(desc, this); // => enable이 가능한가?

	CBoxCollider::BOXCOLLIIDER_DESC eBoxColliderDesc;
	eBoxColliderDesc.name = L"OChunk_Body";
	eBoxColliderDesc.bIsTrigger = false;
	eBoxColliderDesc.eColliderShape = CCollider::SHAPE::BOX;
	eBoxColliderDesc.pGameObject = this;
	eBoxColliderDesc.pOwnerTransform = m_pBodyTransform;
	eBoxColliderDesc.vScale = size * _float3(0.7f, 1.f, 0.7f) * 2.f; // 이렇게 해야 비율이 1이다. 0.5f 기준.
	eBoxColliderDesc.iLevel = ENUM_CLASS(pOChunkDesc->eLevel);
	eBoxColliderDesc.collisonMask = static_cast<PxU32>(COLLISIONGROUP::STATIC_BLOCK) |  // 예: 충돌 허용 그룹
		static_cast<PxU32>(COLLISIONGROUP::EVENT_BLOCK) |
		static_cast<PxU32>(COLLISIONGROUP::COLLIDER_BLOCK) |
		static_cast<PxU32>(COLLISIONGROUP::PLAYER);

	CGameObject* marioObj = m_pGameInstance->Get_GameObject(ENUM_CLASS(pOChunkDesc->eLevel), TEXT("Layer_Mario"));

	if (marioObj)
	{
		m_pMario = dynamic_cast<CMario*>(marioObj);
		Safe_AddRef(marioObj);
	}
	else
		return E_FAIL;

	// Collider 추가.
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_BoxCollider"),
		TEXT("Com_Collider"), reinterpret_cast<CComponent**>(&m_pColliderCom2D), &eBoxColliderDesc)))
		return E_FAIL;

	CPhysics::tagPhysicsDesc physicsDesc{};
	physicsDesc.pTransform = m_pBodyTransform;
	physicsDesc.pCollider = m_pCollider;
	physicsDesc.useGravity = true;
	physicsDesc.pCollider2D = m_pColliderCom2D;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Physics"),
		TEXT("Com_Physics"), reinterpret_cast<CComponent**>(&m_pPhysics), &physicsDesc)))
		return E_FAIL;

	m_pColliderCom2D->Set_Position(_float3(0.f, 5.f, 0.f));

	// Collider Manager에 등록
	m_pGameInstance->Add_ColliderGroup(ENUM_CLASS(pOChunkDesc->eLevel), m_eObjectType, { m_pColliderCom2D, CCollider::STATUS::NONE });

	result = __super::Create_PartsInfo(pOChunkDesc->eLevel, Hand_Left, TEXT("OChunkPart_Hand_Left"), _float3(1.2f, 0.35f, 0.f));
	result = __super::Create_PartsInfo(pOChunkDesc->eLevel, Hand_Right, TEXT("OChunkPart_Hand_Right"), _float3(-1.f, 0.35f, 0.f));
	result = __super::Create_PartsInfo(pOChunkDesc->eLevel, Head, TEXT("OChunkPart_Head"), _float3(-0.1f, 0.3f, 0.f));
	result = __super::Create_PartsInfo(pOChunkDesc->eLevel, Foot_Right, TEXT("OChunkPart_Foot_Right"), _float3(-0.2f, -0.65f, 0.f));
	result = __super::Create_PartsInfo(pOChunkDesc->eLevel, Foot_Left, TEXT("OChunkPart_Foot_Left"), _float3(0.45f, -0.65f, 0.f));
	result = __super::Create_PartsInfo(pOChunkDesc->eLevel, Pelvis, TEXT("OChunkPart_Pelvis"), _float3(0.15f, -0.25f, 0.f));
	result = __super::Create_PartsInfo(pOChunkDesc->eLevel, Belly, TEXT("OChunkPart_Belly"), _float3(0.15f, -0.38f, 0.f));
	result = __super::Create_PartsInfo(pOChunkDesc->eLevel, Body, TEXT("OChunkPart_Body"), _float3(0.f, 0.f, 0.f));
	result = __super::Create_PartsInfo(pOChunkDesc->eLevel, Tooth, TEXT("OChunkPart_Tooth"), _float3(-0.1f, 0.3f, 0.f));
	result = __super::Create_PartsInfo(pOChunkDesc->eLevel, Jaw, TEXT("OChunkPart_Jaw"), _float3(-0.1f, 0.1f, 0.f));
	result = __super::Create_PartsInfo(pOChunkDesc->eLevel, EyeBrew_Left, TEXT("OChunkPart_EyeBrew_Left"), _float3(0.28f, 0.85f, 0.f));
	result = __super::Create_PartsInfo(pOChunkDesc->eLevel, EyeBrew_Right, TEXT("OChunkPart_EyeBrew_Right"), _float3(-0.6f, 0.85f, 0.f));

#pragma region Head Collider
	CBoxCollider::BOXCOLLIIDER_DESC eLHeadColliderDesc;
	eLHeadColliderDesc.name = L"OChunk_Head";
	eLHeadColliderDesc.bIsTrigger = false;
	eLHeadColliderDesc.eColliderShape = CCollider::SHAPE::BOX;
	eLHeadColliderDesc.pGameObject = this;
	eLHeadColliderDesc.pOwnerTransform = m_pBodyTransform;
	eLHeadColliderDesc.vScale = size * _float3(0.7f, 0.5f, 0.4f) * 2.f; // 이렇게 해야 비율이 1이다. 0.5f 기준.
	eLHeadColliderDesc.iLevel = ENUM_CLASS(pOChunkDesc->eLevel);
	eLHeadColliderDesc.collisonMask = static_cast<PxU32>
		(static_cast<PxU32>(COLLISIONGROUP::PLAYER));

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_BoxCollider"),
		TEXT("Com_Collider_Head"), reinterpret_cast<CComponent**>(&m_mPartsColliders[L"Head"]), &eLHeadColliderDesc)))
		return E_FAIL;
#pragma endregion

#pragma region Left Hand Collider
	CBoxCollider::BOXCOLLIIDER_DESC eLHandColliderDesc;
	eLHandColliderDesc.name = L"OChunk_LeftHand";
	eLHandColliderDesc.bIsTrigger = false;
	eLHandColliderDesc.eColliderShape = CCollider::SHAPE::BOX;
	eLHandColliderDesc.pGameObject = this;
	eLHandColliderDesc.pOwnerTransform = m_pBodyTransform;
	eLHandColliderDesc.vScale = size * _float3(0.3f, 0.3f, 0.3f) * 2.f; // 이렇게 해야 비율이 1이다. 0.5f 기준.
	eLHandColliderDesc.iLevel = ENUM_CLASS(pOChunkDesc->eLevel);
	eLHandColliderDesc.collisonMask = static_cast<PxU32>
		(static_cast<PxU32>(COLLISIONGROUP::PLAYER));

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_BoxCollider"),
		TEXT("Com_Collider_LeftHand"), reinterpret_cast<CComponent**>(&m_mPartsColliders[L"Hand_Left"]), &eLHandColliderDesc)))
		return E_FAIL;
#pragma endregion

#pragma region RightHand Collider
	CBoxCollider::BOXCOLLIIDER_DESC eRHandColliderDesc;
	eRHandColliderDesc.name = L"OChunk_RightHand";
	eRHandColliderDesc.bIsTrigger = false;
	eRHandColliderDesc.eColliderShape = CCollider::SHAPE::BOX;
	eRHandColliderDesc.pGameObject = this;
	eRHandColliderDesc.pOwnerTransform = m_pBodyTransform;
	eRHandColliderDesc.vScale = size * _float3(0.3f, 0.3f, 0.3f) * 2.f; // 이렇게 해야 비율이 1이다. 0.5f 기준.
	eRHandColliderDesc.iLevel = ENUM_CLASS(pOChunkDesc->eLevel);
	eRHandColliderDesc.collisonMask = static_cast<PxU32>
		(static_cast<PxU32>(COLLISIONGROUP::PLAYER));

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_BoxCollider"),
		TEXT("Com_Collider_RightHand"), reinterpret_cast<CComponent**>(&m_mPartsColliders[L"Hand_Right"]), &eRHandColliderDesc)))
		return E_FAIL;
#pragma endregion

	m_pGameInstance->Add_ColliderGroup(ENUM_CLASS(pOChunkDesc->eLevel), m_eObjectType, { m_mPartsColliders[L"Head"], CCollider::STATUS::NONE });
	m_pGameInstance->Add_ColliderGroup(ENUM_CLASS(pOChunkDesc->eLevel), m_eObjectType, { m_mPartsColliders[L"Hand_Left"], CCollider::STATUS::NONE });
	m_pGameInstance->Add_ColliderGroup(ENUM_CLASS(pOChunkDesc->eLevel), m_eObjectType, { m_mPartsColliders[L"Hand_Right"], CCollider::STATUS::NONE });

	CAnimator2D::ANIMATORDESC animatorDesc = { this, L"Animator_Mario" };
	__super::Create_Animator(animatorDesc);

#pragma region Idle Animation
	CAnimation::ANIMATIONDESC anm_Idle_Desc;

	anm_Idle_Desc.startDuration = 0.2f;
	anm_Idle_Desc.interval = 0.1f;

	CAnimation::EditAnimationDescription(anm_Idle_Desc, Body, anm_Idle_Desc.startDuration, _float2(0.f, 0.f), _float2(0.f, -0.05f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Tooth, anm_Idle_Desc.startDuration, _float2(-0.1f, 0.25f), _float2(-0.15f, 0.25f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Head, anm_Idle_Desc.startDuration, _float2(-0.1f, 0.3f), _float2(-0.13f, 0.25f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Jaw, anm_Idle_Desc.startDuration, _float2(-0.1f, 0.1f), _float2(-0.13f, 0.05f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Idle_Desc, EyeBrew_Left, anm_Idle_Desc.startDuration, _float2(0.28f, 0.85f), _float2(0.25f, 0.8f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Idle_Desc, EyeBrew_Right, anm_Idle_Desc.startDuration, _float2(-0.6f, 0.85f), _float2(-0.63f, 0.8f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Foot_Right, anm_Idle_Desc.startDuration, _float2(-0.2f, -0.69f), _float2(-0.2f, -0.69f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Foot_Left, anm_Idle_Desc.startDuration, _float2(0.45f, -0.69f), _float2(0.45f, -0.69f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Pelvis, anm_Idle_Desc.startDuration, _float2(0.15f, -0.28f), _float2(0.15f, -0.33f), 0.f, 5.f);
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Belly, anm_Idle_Desc.startDuration, _float2(0.13f, -0.42f), _float2(0.13f, -0.45f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Hand_Left, anm_Idle_Desc.startDuration, _float2(0.6f, -0.58f), _float2(0.6f, -0.58f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Hand_Right, anm_Idle_Desc.startDuration, _float2(-0.6f, -0.58f), _float2(-0.6f, -0.58f));

	__super::Create_Animation(L"Idle", anm_Idle_Desc);
#pragma endregion

#pragma region RunFirst Animation
	CAnimation::ANIMATIONDESC anm_Run_First_Desc;

	anm_Run_First_Desc.startDuration = 0.15f;

	CAnimation::EditAnimationDescription(anm_Run_First_Desc, Body, anm_Run_First_Desc.startDuration, _float2(0.f, 0.f), _float2(0.f, 0.05f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Run_First_Desc, Pelvis, anm_Run_First_Desc.startDuration, _float2(0.15f, -0.28f), _float2(0.15f, -0.2f), 0.f, 5.f);
	CAnimation::EditAnimationDescription(anm_Run_First_Desc, Belly, anm_Run_First_Desc.startDuration, _float2(0.13f, -0.42f), _float2(0.13f, -0.4f));
	CAnimation::EditAnimationDescription(anm_Run_First_Desc, Head, anm_Run_First_Desc.startDuration, _float2(-0.1f, 0.3f), _float2(-0.13f, 0.35f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Run_First_Desc, Jaw, anm_Run_First_Desc.startDuration, _float2(-0.1f, 0.1f), _float2(-0.13f, 0.1f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Run_First_Desc, EyeBrew_Left, anm_Run_First_Desc.startDuration, _float2(0.28f, 0.85f), _float2(0.25f, 0.9f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Run_First_Desc, EyeBrew_Right, anm_Run_First_Desc.startDuration, _float2(-0.6f, 0.85f), _float2(-0.63f, 0.9f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Run_First_Desc, Foot_Right, anm_Run_First_Desc.startDuration, _float2(-0.2f, -0.69f), _float2(-0.2f, -0.6f), 0.f, -5.f);
	CAnimation::EditAnimationDescription(anm_Run_First_Desc, Foot_Left, anm_Run_First_Desc.startDuration, _float2(0.45f, -0.69f), _float2(0.45f, -0.69f));
	CAnimation::EditAnimationDescription(anm_Run_First_Desc, Tooth, anm_Run_First_Desc.startDuration, _float2(-0.1f, 0.25f), _float2(-0.15f, 0.25f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Run_First_Desc, Hand_Left, anm_Run_First_Desc.startDuration, _float2(0.6f, -0.58f), _float2(0.6f, -0.58f));
	CAnimation::EditAnimationDescription(anm_Run_First_Desc, Hand_Right, anm_Run_First_Desc.startDuration * 2.f, _float2(-0.6f, -0.58f), _float2(-0.6f, -0.5f));

	__super::Create_Animation(L"Run_First", anm_Run_First_Desc);
#pragma endregion

#pragma region RunSecond_Animation
	CAnimation::ANIMATIONDESC anm_Run_Second_Desc;

	anm_Run_Second_Desc.startDuration = 0.15f;

	CAnimation::EditAnimationDescription(anm_Run_Second_Desc, Body, anm_Run_Second_Desc.startDuration, _float2(0.f, 0.f), _float2(0.f, 0.05f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Run_Second_Desc, Pelvis, anm_Run_Second_Desc.startDuration, _float2(0.15f, -0.28f), _float2(0.15f, -0.2f), 0.f, 5.f);
	CAnimation::EditAnimationDescription(anm_Run_Second_Desc, Belly, anm_Run_Second_Desc.startDuration, _float2(0.13f, -0.42f), _float2(0.13f, -0.4f));
	CAnimation::EditAnimationDescription(anm_Run_Second_Desc, Head, anm_Run_Second_Desc.startDuration, _float2(-0.1f, 0.3f), _float2(-0.13f, 0.35f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Run_Second_Desc, Jaw, anm_Run_Second_Desc.startDuration, _float2(-0.1f, 0.1f), _float2(-0.13f, 0.1f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Run_Second_Desc, EyeBrew_Left, anm_Run_Second_Desc.startDuration, _float2(0.28f, 0.85f), _float2(0.3f, 0.85f), 0.f, -5.f);
	CAnimation::EditAnimationDescription(anm_Run_Second_Desc, EyeBrew_Right, anm_Run_Second_Desc.startDuration, _float2(-0.6f, 0.85f), _float2(-0.68f, 0.85f), 0.f, 5.f);
	CAnimation::EditAnimationDescription(anm_Run_Second_Desc, Foot_Right, anm_Run_Second_Desc.startDuration, _float2(-0.2f, -0.69f), _float2(-0.2f, -0.69f));
	CAnimation::EditAnimationDescription(anm_Run_Second_Desc, Foot_Left, anm_Run_Second_Desc.startDuration, _float2(0.45f, -0.69f), _float2(0.45f, -0.6f), 0.f, 5.f);
	CAnimation::EditAnimationDescription(anm_Run_Second_Desc, Tooth, anm_Run_Second_Desc.startDuration, _float2(-0.1f, 0.25f), _float2(-0.15f, 0.25f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Run_Second_Desc, Hand_Left, anm_Run_Second_Desc.startDuration * 2.f, _float2(0.6f, -0.58f), _float2(0.6f, -0.5f));
	CAnimation::EditAnimationDescription(anm_Run_Second_Desc, Hand_Right, anm_Run_Second_Desc.startDuration, _float2(-0.6f, -0.58f), _float2(-0.6f, -0.58f));

	__super::Create_Animation(L"Run_Second", anm_Run_Second_Desc);
#pragma endregion

#pragma region Punch Animation
	CAnimation::ANIMATIONDESC anm_Punch_Desc;

	anm_Punch_Desc.startDuration = 0.15f;
	anm_Punch_Desc.endDuration = 0.3f;

	_float punchDuration = 0.1f;

	CAnimation::EditAnimationDescription(anm_Punch_Desc, Foot_Right, punchDuration, _float2(-0.2f, -0.69f), _float2(-0.2f, -0.69f));
	CAnimation::EditAnimationDescription(anm_Punch_Desc, Foot_Left, punchDuration, _float2(0.45f, -0.69f), _float2(0.45f, -0.69f));
	CAnimation::EditAnimationDescription(anm_Punch_Desc, Pelvis, punchDuration, _float2(0.15f, -0.28f), _float2(0.15f, -0.33f), 0.f, 5.f);
	CAnimation::EditAnimationDescription(anm_Punch_Desc, Belly, punchDuration, _float2(0.13f, -0.42f), _float2(0.13f, -0.45f));
	CAnimation::EditAnimationDescription(anm_Punch_Desc, Body, punchDuration, _float2(0.f, 0.f), _float2(0.f, -0.05f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Punch_Desc, Tooth, punchDuration, _float2(-0.1f, 0.25f), _float2(-0.15f, 0.25f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Punch_Desc, Head, punchDuration, _float2(-0.1f, 0.3f), _float2(-0.13f, 0.25f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Punch_Desc, Jaw, punchDuration, _float2(-0.1f, 0.1f), _float2(-0.13f, 0.f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Punch_Desc, EyeBrew_Left, punchDuration, _float2(0.28f, 0.85f), _float2(0.25f, 0.8f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Punch_Desc, EyeBrew_Right, punchDuration, _float2(-0.6f, 0.85f), _float2(-0.63f, 0.8f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Punch_Desc, Hand_Left, punchDuration, _float2(0.6f, -0.58f), _float2(0.6f, -0.58f));
	CAnimation::EditAnimationDescription(anm_Punch_Desc, Hand_Right, punchDuration, _float2(-0.6f, -0.58f), _float2(-1.5f, -0.1f), 0.f, -90.f);

	__super::Create_Animation(L"Punch", anm_Punch_Desc);
#pragma endregion

#pragma region Tonado_Animation
	CAnimation::ANIMATIONDESC anm_Tonado_Desc;

	anm_Tonado_Desc.startDuration = 999999.f;

	_float tonadoDuration = 0.2f;

	CAnimation::EditAnimationDescription(anm_Tonado_Desc, Foot_Left, tonadoDuration, _float2(0.45f, -0.69f), _float2(0.15f, -0.67f), 0.f, -90.f);
	CAnimation::EditAnimationDescription(anm_Tonado_Desc, Foot_Right, tonadoDuration, _float2(-0.2f, -0.69f), _float2(-0.15f, -0.67f), 0.f, 90.f);
	CAnimation::EditAnimationDescription(anm_Tonado_Desc, Pelvis, tonadoDuration, _float2(0.15f, -0.28f), _float2(0.f, -0.33f), 0.f, 5.f);
	CAnimation::EditAnimationDescription(anm_Tonado_Desc, Belly, tonadoDuration, _float2(0.13f, -0.42f), _float2(0.f, -0.45f));
	CAnimation::EditAnimationDescription(anm_Tonado_Desc, Body, tonadoDuration, _float2(0.f, 0.f), _float2(-0.1f, -0.05f));
	CAnimation::EditAnimationDescription(anm_Tonado_Desc, Tooth, tonadoDuration, _float2(-0.1f, 0.25f), _float2(0.f, 0.25f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Tonado_Desc, Head, tonadoDuration, _float2(-0.1f, 0.3f), _float2(0.f, 0.25f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Tonado_Desc, Jaw, tonadoDuration, _float2(-0.1f, 0.1f), _float2(0.f, 0.05f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Tonado_Desc, EyeBrew_Left, tonadoDuration, _float2(0.28f, 0.85f), _float2(0.37f, 0.8f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Tonado_Desc, EyeBrew_Right, tonadoDuration, _float2(-0.6f, 0.85f), _float2(-0.51f, 0.8f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Tonado_Desc, Hand_Left, tonadoDuration, _float2(0.6f, -0.58f), _float2(1.f, 0.f), 0.f, 90.f);
	CAnimation::EditAnimationDescription(anm_Tonado_Desc, Hand_Right, tonadoDuration, _float2(-0.6f, -0.58f), _float2(-0.9f, 0.f), 0.f, -90.f);

	__super::Create_Animation(L"Tonado_Ready", anm_Tonado_Desc);
#pragma endregion

#pragma region PistolPre Animation
	CAnimation::ANIMATIONDESC anm_PistolPre_Desc;

	anm_PistolPre_Desc.startDuration = 999999.f;
	_float pistolDuration = 0.25f;

	CAnimation::EditAnimationDescription(anm_PistolPre_Desc, Body, pistolDuration, _float2(0.f, 0.f), _float2(0.f, -0.05f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_PistolPre_Desc, Tooth, pistolDuration, _float2(-0.1f, 0.25f), _float2(-0.15f, 0.25f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_PistolPre_Desc, Head, pistolDuration, _float2(-0.1f, 0.3f), _float2(-0.13f, 0.25f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_PistolPre_Desc, Jaw, pistolDuration, _float2(-0.1f, 0.1f), _float2(-0.13f, 0.05f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_PistolPre_Desc, EyeBrew_Left, pistolDuration, _float2(0.28f, 0.85f), _float2(0.25f, 0.8f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_PistolPre_Desc, EyeBrew_Right, pistolDuration, _float2(-0.6f, 0.85f), _float2(-0.63f, 0.8f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_PistolPre_Desc, Foot_Right, pistolDuration, _float2(-0.2f, -0.69f), _float2(-0.2f, -0.69f));
	CAnimation::EditAnimationDescription(anm_PistolPre_Desc, Foot_Left, pistolDuration, _float2(0.45f, -0.69f), _float2(0.45f, -0.69f));
	CAnimation::EditAnimationDescription(anm_PistolPre_Desc, Pelvis, pistolDuration, _float2(0.15f, -0.28f), _float2(0.15f, -0.33f), 0.f, 5.f);
	CAnimation::EditAnimationDescription(anm_PistolPre_Desc, Belly, pistolDuration, _float2(0.13f, -0.42f), _float2(0.13f, -0.45f));
	CAnimation::EditAnimationDescription(anm_PistolPre_Desc, Hand_Left, pistolDuration, _float2(0.6f, -0.58f), _float2(0.6f, 0.f), 0.f, 180.f);
	CAnimation::EditAnimationDescription(anm_PistolPre_Desc, Hand_Right, pistolDuration, _float2(-0.6f, -0.58f), _float2(-0.6f, 0.f), 0.f, -180.f);

	__super::Create_Animation(L"Pistol_Pre", anm_PistolPre_Desc);
#pragma endregion

#pragma region PistolShoot Animation
	CAnimation::ANIMATIONDESC anm_PistolShoot_Desc;

	anm_PistolShoot_Desc.startDuration = 0.2f;

	CAnimation::EditAnimationDescription(anm_PistolShoot_Desc, Body, anm_PistolShoot_Desc.startDuration, _float2(0.f, 0.f), _float2(0.f, -0.05f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_PistolShoot_Desc, Tooth, anm_PistolShoot_Desc.startDuration, _float2(-0.1f, 0.25f), _float2(-0.15f, 0.25f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_PistolShoot_Desc, Head, anm_PistolShoot_Desc.startDuration, _float2(-0.1f, 0.3f), _float2(-0.13f, 0.25f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_PistolShoot_Desc, Jaw, anm_PistolShoot_Desc.startDuration, _float2(-0.1f, 0.1f), _float2(-0.13f, 0.05f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_PistolShoot_Desc, EyeBrew_Left, anm_PistolShoot_Desc.startDuration, _float2(0.28f, 0.85f), _float2(0.25f, 0.8f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_PistolShoot_Desc, EyeBrew_Right, anm_PistolShoot_Desc.startDuration, _float2(-0.6f, 0.85f), _float2(-0.63f, 0.8f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_PistolShoot_Desc, Foot_Right, anm_PistolShoot_Desc.startDuration, _float2(-0.2f, -0.69f), _float2(-0.2f, -0.69f));
	CAnimation::EditAnimationDescription(anm_PistolShoot_Desc, Foot_Left, anm_PistolShoot_Desc.startDuration, _float2(0.45f, -0.69f), _float2(0.45f, -0.69f));
	CAnimation::EditAnimationDescription(anm_PistolShoot_Desc, Pelvis, anm_PistolShoot_Desc.startDuration, _float2(0.15f, -0.28f), _float2(0.15f, -0.33f), 0.f, 5.f);
	CAnimation::EditAnimationDescription(anm_PistolShoot_Desc, Belly, anm_PistolShoot_Desc.startDuration, _float2(0.13f, -0.42f), _float2(0.13f, -0.45f));
	CAnimation::EditAnimationDescription(anm_PistolShoot_Desc, Hand_Left, pistolDuration, _float2(0.6f, 0.f), _float2(0.6f, 0.f), 0.f, 180.f);
	CAnimation::EditAnimationDescription(anm_PistolShoot_Desc, Hand_Right, pistolDuration, _float2(-0.6f, 0.f), _float2(-0.6f, 0.f), 0.f, -180.f);

	__super::Create_Animation(L"Pistol_Shoot", anm_PistolShoot_Desc);
#pragma endregion

#pragma region Crouch_Animation
	CAnimation::ANIMATIONDESC anm_Crouch_Desc;

	anm_Crouch_Desc.startDuration = 999999.f;

	_float crouchDuration = 0.2f;

	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Body, crouchDuration, _float2(0.f, 0.f), _float2(0.f, -0.2f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Tooth, crouchDuration, _float2(-0.1f, 0.2f), _float2(-0.1f, -0.05f), 0, -5.f);
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Head, crouchDuration, _float2(-0.1f, 0.3f), _float2(-0.1f, 0.05f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Jaw, crouchDuration, _float2(-0.1f, 0.1f), _float2(-0.1f, -0.22f), 0, -5.f);
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, EyeBrew_Left, crouchDuration, _float2(0.28f, 0.85f), _float2(0.28f, 0.6f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, EyeBrew_Right, crouchDuration, _float2(-0.6f, 0.85f), _float2(-0.6f, 0.6f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Foot_Right, crouchDuration, _float2(-0.2f, -0.69f), _float2(-0.2f, -0.69f));
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Foot_Left, crouchDuration, _float2(0.45f, -0.69f), _float2(0.45f, -0.69f));
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Pelvis, crouchDuration, _float2(0.15f, -0.28f), _float2(0.15f, -0.43f), 0.f, 5.f);
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Belly, crouchDuration, _float2(0.13f, -0.42f), _float2(0.13f, -0.55f));
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Hand_Left, crouchDuration, _float2(0.6f, -0.58f), _float2(0.3f, 0.3f), 0.f, -80.f);
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Hand_Right, crouchDuration, _float2(-0.6f, -0.58f), _float2(-0.3f, 0.3f), 0.f, 80.f);

	__super::Create_Animation(L"Crouch", anm_Crouch_Desc);
#pragma endregion

#pragma region Stun Animation
	CAnimation::ANIMATIONDESC anm_Stun_Desc;

	anm_Stun_Desc.startDuration = 0.25f;
	anm_Stun_Desc.endDuration = 0.15f;

	_float stunDuringTime = 0.15f;

	if (FAILED(__super::Add_Component(ENUM_CLASS(pOChunkDesc->eLevel), L"Prototype_Component_Texture_OChunkPart_EyeBrew_Left_Stun",
		L"Com_Texture_MarioPart_EyeBrew_Left_Stun", reinterpret_cast<CComponent**>(&anm_Stun_Desc.texture[EyeBrew_Left]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(pOChunkDesc->eLevel), L"Prototype_Component_Texture_OChunkPart_EyeBrew_Right_Stun",
		L"Com_Texture_MarioPart_EyeBrew_Right_Stun", reinterpret_cast<CComponent**>(&anm_Stun_Desc.texture[EyeBrew_Right]))))
		return E_FAIL;

	CAnimation::EditAnimationDescription(anm_Stun_Desc, Body, stunDuringTime, _float2(0.f, -0.3f), _float2(0.f, -0.3f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Stun_Desc, Tooth, stunDuringTime, _float2(-0.12f, -0.2f), _float2(-0.12f, -0.2f), 0, -5.f);
	CAnimation::EditAnimationDescription(anm_Stun_Desc, Head, stunDuringTime, _float2(-0.12f, -0.1f), _float2(-0.12f, -0.1f), 0.f, 5.f);
	CAnimation::EditAnimationDescription(anm_Stun_Desc, Jaw, stunDuringTime, _float2(-0.13f, -0.35f), _float2(-0.13f, -0.35f), 0, -5.f);
	CAnimation::EditAnimationDescription(anm_Stun_Desc, EyeBrew_Left, stunDuringTime, _float2(-0.03f, 0.07f), _float2(-0.03f, 0.08f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Stun_Desc, EyeBrew_Right, stunDuringTime, _float2(-0.3f, 0.08f), _float2(-0.3f, 0.08f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Stun_Desc, Foot_Right, stunDuringTime, _float2(-0.2f, -0.69f), _float2(-0.2f, -0.69f));
	CAnimation::EditAnimationDescription(anm_Stun_Desc, Foot_Left, stunDuringTime, _float2(-0.2f, -0.69f), _float2(-0.2f, -0.69f));
	CAnimation::EditAnimationDescription(anm_Stun_Desc, Pelvis, stunDuringTime, _float2(0.15f, -0.33f), _float2(0.15f, -0.33f), 0.f, 5.f);
	CAnimation::EditAnimationDescription(anm_Stun_Desc, Belly, stunDuringTime, _float2(0.13f, -0.55f), _float2(0.13f, -0.55f));
	CAnimation::EditAnimationDescription(anm_Stun_Desc, Hand_Left, stunDuringTime, _float2(0.6f, -0.58f), _float2(0.6f, -0.58f));
	CAnimation::EditAnimationDescription(anm_Stun_Desc, Hand_Right, stunDuringTime, _float2(-0.6f, -0.58f), _float2(-0.6f, -0.58f));

	__super::Create_Animation(L"Stun", anm_Stun_Desc);
#pragma endregion

#pragma region Dead Animation
	CAnimation::ANIMATIONDESC anm_Dead_Desc;

	if (FAILED(__super::Add_Component(ENUM_CLASS(pOChunkDesc->eLevel), L"Prototype_Component_Texture_OChunkPart_EyeBrew_Left_Stun",
		L"Com_Texture_MarioPart_EyeBrew_Left_Dead", reinterpret_cast<CComponent**>(&anm_Dead_Desc.texture[EyeBrew_Left]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(pOChunkDesc->eLevel), L"Prototype_Component_Texture_OChunkPart_EyeBrew_Right_Stun",
		L"Com_Texture_MarioPart_EyeBrew_Right_Dead", reinterpret_cast<CComponent**>(&anm_Dead_Desc.texture[EyeBrew_Right]))))
		return E_FAIL;

	anm_Dead_Desc.startDuration = 999999.f;
	_float deadDuration = 0.3f;

	CAnimation::EditAnimationDescription(anm_Dead_Desc, Body, deadDuration, _float2(0.f, 0.f), _float2(0.f, -0.5f), 0, 70.f);
	CAnimation::EditAnimationDescription(anm_Dead_Desc, Tooth, deadDuration, _float2(-0.1f, 0.25f), _float2(-0.35f, -0.45f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Dead_Desc, Head, deadDuration, _float2(-0.2f, 0.4f), _float2(-0.33f, -0.45f), 0.f, 10.f);
	CAnimation::EditAnimationDescription(anm_Dead_Desc, Jaw, deadDuration, _float2(-0.1f, 0.1f), _float2(-0.33f, -0.6f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Dead_Desc, EyeBrew_Left, deadDuration, _float2(-0.03f, 0.55f), _float2(-0.3f, -0.3f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Dead_Desc, EyeBrew_Right, deadDuration, _float2(-0.3f, 0.55f), _float2(-0.5f, -0.32f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Dead_Desc, Foot_Right, deadDuration, _float2(-0.2f, -0.69f), _float2(0.77f, -0.39f), 0.f, 180.f);
	CAnimation::EditAnimationDescription(anm_Dead_Desc, Foot_Left, deadDuration, _float2(0.45f, -0.69f), _float2(0.85f, -0.69f));
	CAnimation::EditAnimationDescription(anm_Dead_Desc, Pelvis, deadDuration, _float2(0.15f, -0.28f), _float2(0.4f, -0.4f), 0.f, 80.f);
	CAnimation::EditAnimationDescription(anm_Dead_Desc, Belly, deadDuration, _float2(0.13f, -0.42f), _float2(0.13f, -0.45f));
	CAnimation::EditAnimationDescription(anm_Dead_Desc, Hand_Left, deadDuration, _float2(0.6f, -0.58f), _float2(0.3f, -0.58f));
	CAnimation::EditAnimationDescription(anm_Dead_Desc, Hand_Right, deadDuration, _float2(-0.6f, -0.58f), _float2(-0.8f, -0.58f));

	__super::Create_Animation(L"Dead", anm_Dead_Desc);
#pragma endregion

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_Player_Dust",
		L"Com_Texture_Particle_Dust", reinterpret_cast<CComponent**>(&m_pParticleTex))))
		return E_FAIL;

#pragma region Punch Effect
	OCHUNK_PARTICLE particle_Punch = {};
	particle_Punch.name = L"Punch";
	particle_Punch.texture = m_pParticleTex;

	CTransform::TRANSFORM_DESC ptfDesc = {};

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
		L"Com_VIBuffer_Transform_DustParent_Turn", reinterpret_cast<CComponent**>(&particle_Punch.parent), &ptfDesc)))
		return E_FAIL;

	for (_int i = 0; i < 3; ++i)
	{
		particle_Punch.transform.push_back(nullptr);
		particle_Punch.rect.push_back(nullptr);

		CTransform::TRANSFORM_DESC tfDesc = {};

		if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
			L"Com_VIBuffer_Transform_Dust_Punch" + to_wstring(i), reinterpret_cast<CComponent**>(&particle_Punch.transform.back()), &tfDesc)))
			return E_FAIL;

		if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_VIBuffer_Rect",
			L"Com_VIBuffer_Rect_Dust_Punch" + to_wstring(i), reinterpret_cast<CComponent**>(&particle_Punch.rect.back()))))
			return E_FAIL;

		particle_Punch.transform.back()->Set_Parent(particle_Punch.parent);
	}

	m_mCombatEffectList[L"Punch"] = particle_Punch;
#pragma endregion

#pragma region Pistol_Left Effect
	OCHUNK_PARTICLE particle_Pistol_Left = {};
	particle_Pistol_Left.name = L"Pisto_Left";
	particle_Pistol_Left.texture = m_pParticleTex;

	CTransform::TRANSFORM_DESC ptf1Desc = {};

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
		L"Com_VIBuffer_Transform_DustParent_Pisto_Left", reinterpret_cast<CComponent**>(&particle_Pistol_Left.parent), &ptf1Desc)))
		return E_FAIL;

	for (_int i = 0; i < 2; ++i)
	{
		particle_Pistol_Left.transform.push_back(nullptr);
		particle_Pistol_Left.rect.push_back(nullptr);

		CTransform::TRANSFORM_DESC tfDesc = {};

		if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
			L"Com_VIBuffer_Transform_Dust_Pistol_Left" + to_wstring(i), reinterpret_cast<CComponent**>(&particle_Pistol_Left.transform.back()), &tfDesc)))
			return E_FAIL;

		if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_VIBuffer_Rect",
			L"Com_VIBuffer_Rect_Dust_Pistol_Left" + to_wstring(i), reinterpret_cast<CComponent**>(&particle_Pistol_Left.rect.back()))))
			return E_FAIL;

		particle_Pistol_Left.transform.back()->Set_Parent(particle_Pistol_Left.parent);
	}

	m_mCombatEffectList[L"Pistol_Left"] = particle_Pistol_Left;
#pragma endregion

#pragma region Pistol_Right Effect
	OCHUNK_PARTICLE particle_Pistol_Right = {};
	particle_Pistol_Right.name = L"Pisto_Right";
	particle_Pistol_Right.texture = m_pParticleTex;

	CTransform::TRANSFORM_DESC ptf2Desc = {};

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
		L"Com_VIBuffer_Transform_DustParent_Pisto_Right", reinterpret_cast<CComponent**>(&particle_Pistol_Right.parent), &ptf2Desc)))
		return E_FAIL;

	for (_int i = 0; i < 2; ++i)
	{
		particle_Pistol_Right.transform.push_back(nullptr);
		particle_Pistol_Right.rect.push_back(nullptr);

		CTransform::TRANSFORM_DESC tfDesc = {};

		if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
			L"Com_VIBuffer_Transform_Dust_Pistol_Right" + to_wstring(i), reinterpret_cast<CComponent**>(&particle_Pistol_Right.transform.back()), &tfDesc)))
			return E_FAIL;

		if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_VIBuffer_Rect",
			L"Com_VIBuffer_Rect_Dust_Pistol_Right" + to_wstring(i), reinterpret_cast<CComponent**>(&particle_Pistol_Right.rect.back()))))
			return E_FAIL;

		particle_Pistol_Right.transform.back()->Set_Parent(particle_Pistol_Right.parent);
	}

	m_mCombatEffectList[L"Pistol_Right"] = particle_Pistol_Right;
#pragma endregion

	return result;
}

void COChunk::Play_Effect(wstring name)
{
	_float duration = m_mCombatEffectList[name].duration;
	_bool isRight = m_mPrevStateMap[Look_Right];

	m_mCombatEffectList[name].enable = true;
	m_mCombatEffectList[name].parent->Set_Position(m_pBodyTransform->Get_State(STATE::POSITION));
	m_mCombatEffectList[name].parent->Add_Position(_float3(isRight ? -0.25f : 0.25f, -0.35f, 0.f));

	m_mCombatEffectList[name].parent->Set_RotationY(m_mStateMap[Look_Right] ? 180.f : 0.f);

	if (name == L"Punch")
	{
		duration = 0.15f;

		_float3 startPos = _float3(0.f, -0.5f, 0.f);
		_float3 targetLocal = _float3(-1.5f, 0.6f, 0.f);
		_float3 startScale = _float3(0.3f, 0.3f, 1.f);
		_float3 targetScale = _float3(0.f, 0.f, 1.f);

		m_mCombatEffectList[name].transform[0]->Set_State(STATE::LOCALPOS, startPos);
		m_mCombatEffectList[name].transform[0]->Do_Move_Local(targetLocal, duration);
		m_mCombatEffectList[name].transform[0]->Set_Scale(startScale);
		m_mCombatEffectList[name].transform[0]->Do_Scale(targetScale, duration);

		m_mCombatEffectList[name].transform[1]->Set_State(STATE::LOCALPOS, startPos + _float3(-0.5f, 0.f, 0.f));
		m_mCombatEffectList[name].transform[1]->Do_Move_Local(targetLocal, duration * 0.7f);
		m_mCombatEffectList[name].transform[1]->Set_Scale(startScale);
		m_mCombatEffectList[name].transform[1]->Do_Scale(targetScale, duration * 0.7f);

		m_mCombatEffectList[name].transform[2]->Set_State(STATE::LOCALPOS, startPos + _float3(0.5f, 0.f, 0.f));
		m_mCombatEffectList[name].transform[2]->Do_Move_Local(targetLocal, duration * 0.7f);
		m_mCombatEffectList[name].transform[2]->Set_Scale(startScale);
		m_mCombatEffectList[name].transform[2]->Do_Scale(targetScale, duration * 0.7f);
	}
	else if (name == L"Tonado")
	{
	}
}

void COChunk::Stop_Effect(wstring name)
{
}

COChunk* COChunk::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	COChunk* pInstance = new COChunk(pGraphic_Device);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Created : COChunk"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* COChunk::Clone(void* pArg)
{
	COChunk* pInstance = new COChunk(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : COChunk"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void COChunk::Free()
{
	__super::Free();


	Safe_Release(m_pMario);

	for (auto it = m_mPartsColliders.begin(); it != m_mPartsColliders.end(); ++it)
		Safe_Release((*it).second);

	Safe_Release(m_pParticleTex);

	for (auto it = m_mCombatEffectList.begin(); it != m_mCombatEffectList.end(); ++it)
	{
		Safe_Release((*it).second.parent);

		for (auto it1 = (*it).second.transform.begin(); it1 != (*it).second.transform.end(); ++it1)
			Safe_Release(*it1);
		(*it).second.transform.clear();

		for (auto it1 = (*it).second.rect.begin(); it1 != (*it).second.rect.end(); ++it1)
			Safe_Release(*it1);
		(*it).second.rect.clear();
	}
}
