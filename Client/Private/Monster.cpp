#include "Monster.h"
#include "HitReport.h"
#include"EventBus.h"

CMonster::CMonster(LPDIRECT3DDEVICE9 pGraphic_Device)
	:CModularCreature(pGraphic_Device)
{
}

CMonster::CMonster(const CMonster& Prototype)
	:CModularCreature(Prototype)
{
}

HRESULT CMonster::Initialize_Prototype()
{
	m_eObjectType = OBJECTTYPE::OBJECT_MONSTER;
	m_eCollisionGroup = COLLISIONGROUP::ENEMY;
	return S_OK;
}

HRESULT CMonster::Initialize(void* pArg)
{
	MODULAR_DESC* pDesc = static_cast<MODULAR_DESC*>(pArg);

	if (FAILED(__super::Initialize(pDesc)))
		return E_FAIL;
	m_iLevel = ENUM_CLASS(pDesc->eLevel);

	m_pBodyTransform->Set_Position(pDesc->vStartPos);
	if (FAILED(__super::Create_Collider(_float3(1.1f, 0.25f, 0.25f), m_iLevel)))
		return E_FAIL;

	m_fDeadLimit = 0.5f;
	m_pGameInstance->Add_ColliderGroup(m_iLevel, CGameObject::OBJECTTYPE::OBJECT_MONSTER, { m_pColliderCom2D, CCollider::STATUS::NONE });


	m_pGameInstance->Subscribe(m_iLevel, TEXT("3DCollider"), this, [this](void*) {

		auto myPos = ToPxExVec3(m_pBodyTransform->Get_State(STATE::POSITION));
		m_pColliderCom2D->Set_Position(ToFloat3(myPos));
		Hide_Collider();
		m_pCollider->setPosition(myPos);
		m_pPhysics->Reset_Gravity();
		});

	m_pGameInstance->Subscribe(m_iLevel, TEXT("2DCollider"), this, [this](void*) {
		auto myPos = ToPxExVec3(m_pBodyTransform->Get_State(STATE::POSITION));
		Able_Collider();
		m_pColliderCom2D->Set_Position(ToFloat3(myPos));
		});

	// Block 부서졌을 때 몬스터가 아래로 RayCasting을 쏜다. => 주체가 몬스터.
	m_pGameInstance->Subscribe(m_iLevel, TEXT("RaycastDown_HitEventBlock"), this, [this](void* pData) {
		Event_Block_DownCast(pData);
		});

	return S_OK;
}

void CMonster::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);

	if (m_iHp <= 0)
		return;

	if (!m_pPhysics) return;
}

void CMonster::Update(_float fTimeDelta)
{
	if (m_fCamDistance > 32.f)
		return;
	__super::Update(fTimeDelta);
	if (m_iHp <= 0)
		return;
}

void CMonster::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	if (m_fCamDistance > 30.f)
		return;
	if (m_iHp <= 0) {
		if (m_IsOrtho)
			m_pBodyTransform->Set_Rotation(_float3(180.f, 0.f, 0.f));
		else
			m_pBodyTransform->Set_Rotation(_float3(180.f, 90.f, 0.f));

		m_pPhysics->Translate(_float3(0.01f, 0.02f, 0.f));
		m_fDeadTime += fTimeDelta;
	}
	if (m_fDeadTime >= m_fDeadLimit)// || m_pBodyTransform->Get_State(STATE::POSITION).y <= -10.f)
	{
		//_uint m_iData = 100;
		//m_pGameInstance->Publish(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("AddScore"), &m_iData);
		Destroy();
		Set_Dead(true);
	}

	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_BLEND, this);
}

HRESULT CMonster::Render()
{
	if (m_IsDead)
		return S_OK;
#ifdef _DEBUG
	if (m_pGameInstance->Is2D())
		m_pColliderCom2D->Render();
#endif
	if (FAILED(__super::Render()))
		return E_FAIL;

	return S_OK;
}

void CMonster::On_Collision_Exit(CCollider* pOther)
{
}

const _bool CMonster::IsDead() const
{
	return m_iHp < 1;
}

void CMonster::Get_Damaged(const _uint damage)
{
	if (m_iHp < 1)
		return;

	m_iHp -= damage;

	m_pColliderCom2D->Release_CollisionMask(static_cast<PxU32>(COLLISIONGROUP::PLAYER));
	int sound = rand() % 4;
	switch (sound)
	{
	case 0:
		m_pGameInstance->PlayEffectSound(L"Mario_Attack_Voice1.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
		break;
	case 1:
		m_pGameInstance->PlayEffectSound(L"Mario_Attack_Voice2.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
		break;
	case 2:
		m_pGameInstance->PlayEffectSound(L"Mario_Attack_Voice3.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
		break;
	case 3:
		m_pGameInstance->PlayEffectSound(L"Mario_Attack_Voice4.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
		break;
	}

	if (!m_pGameInstance->Is2D())
		Hide_Collider();
	return;
}

void CMonster::Move(_float fTimeDelta)
{
	if (m_fCamDistance > 30.f)
		return;
	//몬스터 기본 움직임 AI?
	_float3 vRight = m_pBodyTransform->Get_State(STATE::RIGHT);


	if (m_fChangeDirTime > 2.f)
	{
		_float3 RotationDir = _float3(0.f, vRight.x, 0.f);

		//원근이면 90도, 270도 직교면 0도 180도
		_uint iDir = rand() % 3;
		if (iDir < 2)
		{
			m_IsOrtho ?
				m_fMoveAngle = D3DXToRadian(iDir * 180.f)
				:
				m_fMoveAngle = D3DXToRadian(iDir * 180.f + 90.f);


			m_pBodyTransform->Rotation(_float3(0.f, 1.f, 0.f), m_fMoveAngle);

			m_eMoveDir = MOVE::MOVE;
		}
		else
			m_eMoveDir = MOVE::STOP;

		m_fChangeDirTime = 0.f;
	}

	if (m_pBodyTransform->Get_State(STATE::POSITION).z < 0.3f ||
		m_pBodyTransform->Get_State(STATE::POSITION).z > 8.7f)
	{
		m_fMoveAngle *= -1.f;
	}

	if (m_eMoveDir == MOVE::MOVE
		&& m_pBodyTransform->Get_State(STATE::POSITION).z > 0.3f &&
		m_pBodyTransform->Get_State(STATE::POSITION).z < 8.7f)
	{
		m_pPhysics->Translate(*D3DXVec3Normalize(&vRight, &vRight) * -0.01f);
	}
	else if (m_eMoveDir == MOVE::MOVE
		&& m_pBodyTransform->Get_State(STATE::POSITION).z < 0.3f ||
		m_pBodyTransform->Get_State(STATE::POSITION).z > 8.7f)
	{
		m_pPhysics->Translate(*D3DXVec3Normalize(&vRight, &vRight) * 0.01f);
	}

	else
	{
		m_pAnimator->ChangeAnimation(TEXT("Idle"));
		m_pAnimator->Play(false);
	}
	m_fChangeDirTime += fTimeDelta;
}

void CMonster::Damage_With_Effect(_float3 PlayerPos, _float3 MyPos, const _uint Damage)
{
	_float3 EffectPos = (PlayerPos - MyPos) / 3.f + m_pBodyTransform->Get_State(STATE::POSITION);

	m_pGameInstance->PlayEffects(TEXT("Damaged_Effect_Star"), EffectPos);

	_float3 DamagePos = EffectPos + _float3(m_pGameInstance->Rand(-0.3f, 0.4f), 0.6f, 0.f);
	m_pGameInstance->PlayEffects(TEXT("Effect_Damage_Player"), DamagePos);
	if (!dynamic_cast<CKoopa*>(this))
		m_pGameInstance->PlayEffects(TEXT("Effect_Point"), MyPos);
	Get_Damaged(1);

}

// 현재 2D만 됨
void CMonster::Event_Block_DownCast(void* pArg)
{
	Ray ray{};
	_float3 vOriginPos = {};
	_float3 vDirection = { 0.f, -1.f, 0.f };
	_float fMaxDistance = 1.f;

	D3DXVec3Normalize(&vDirection, &vDirection);

	EVENT_BLOCK_INFO* pDesc = static_cast<EVENT_BLOCK_INFO*>(pArg);

	if (m_pGameInstance->Is2D())
	{
		CCollider* pCollider = pDesc->pCollider;
		if (nullptr == pCollider) return;

		vOriginPos = m_pColliderCom2D->Get_Center();
		vOriginPos.y = m_pColliderCom2D->Get_Min().y;
		ray = { vOriginPos, vDirection };

		// 전달받은 콜라이더로 쏜 Ray가 해당 콜라이더에 닿았으면?
		if (pCollider->Check_Collision_Ray(ray, fMaxDistance))
		{
			Damage_With_Effect(pCollider->Get_Position(), vOriginPos);
		}
	}
	else
	{
		// 3D
		AABB aabb = pDesc->aabb;

		_float3 vScale = CCollisionUtils::Get_Controller_Collider_Box(m_pCollider);
		_float3 vCenter = ToFloat3(m_pCollider->getPosition());
		_float3 vMax = CCollisionUtils::Get_Max(vScale, vCenter);
		_float3 vMin = CCollisionUtils::Get_Min(vScale, vCenter);

		vOriginPos = _float3(vMax + vMin) * 0.5f;
		vOriginPos.y = vMin.y;
		ray = { vOriginPos, vDirection };

		if (CCollisionUtils::Check_RayIntersectBox(ray, aabb, 1.f))
		{
			Damage_With_Effect((aabb.max + aabb.min) * 0.5f, vOriginPos);
		}
	}


}

void CMonster::On_Collision_Enter(CGameObject* pOther, const _float3& vPush)
{
	//3D
	if (m_iHp <= 0)
		return;

	if (dynamic_cast<CMario*>(pOther))
	{
		CTransform* PlayerTransform = dynamic_cast<CTransform*>(pOther->Get_Component(TEXT("Com_Transform")));
		_float3 MyPos = m_pBodyTransform->Get_State(STATE::POSITION);
		_float3 PlayerPos = PlayerTransform->Get_State(STATE::POSITION);
		if (PlayerPos.y - MyPos.y > 0.4f)
		{
			if (!dynamic_cast<CKoopaShell*>(this))
			{
				Damage_With_Effect(PlayerPos, MyPos);
			}

		}
		else
		{
			m_fMoveAngle += D3DXToRadian(180.f);
			m_pBodyTransform->Rotation(_float3(0.f, 1.f, 0.f), m_fMoveAngle);
		}
	}
}

void CMonster::On_Collision_Stay(CGameObject* pOther, const _float3& vPush)
{
}

void CMonster::On_Collision_Exit(CGameObject* pOther, const _float3& vPush)
{

}

void CMonster::On_Collision_Enter(CCollider* pOther)
{
	//2D충돌
	__super::On_Collision_Enter(pOther);
	_float fEpsilon = 0.0001f;
	_float3 vPushVector = {};
	_float fDiff = {};
	_float3 vPos{}, vResult{};
	_float3 vVelocity = m_pPhysics->Get_Velocity();
	if (m_iHp <= 0)
		return;

	if (CBaseCube* Block = dynamic_cast<CBaseCube*>(pOther->Get_Owner()))
	{
		if (dynamic_cast<CTransform*>(pOther->Get_Owner()->Get_Component(TEXT("Com_Transform")))->Get_State(STATE::POSITION).y >
			m_pBodyTransform->Get_State(STATE::POSITION).y)
		{
			m_fMoveAngle += D3DXToRadian(180.f);
			m_pBodyTransform->Rotation(_float3(0.f, 1.f, 0.f), m_fMoveAngle);
		}
	}
	else if (CGameObject* pOtherObject = dynamic_cast<CGameObject*>(pOther->Get_Owner()))
	{
		CTransform* PlayerTransform = dynamic_cast<CTransform*>(pOtherObject->Get_Component(TEXT("Com_Transform")));
		_float3 MyPos = m_pBodyTransform->Get_State(STATE::POSITION);
		_float3 PlayerPos = PlayerTransform->Get_State(STATE::POSITION);

		if (CMario* pMario = dynamic_cast<CMario*>(pOther->Get_Owner()))
		{
			CKoopaShell* Me = dynamic_cast<CKoopaShell*>(this);
			if (PlayerPos.y - MyPos.y > 0.3f && !Me)
			{
				Damage_With_Effect(PlayerPos, MyPos);
				m_pGameInstance->PlayEffectSound(L"Monster_Jump.wav", CHANNELID::SOUND_MONSTER_JUMP, 0.5f);
			}
			else if (Me != nullptr && !Me->IsTurn())
			{
				m_fMoveAngle += D3DXToRadian(180.f);
				m_pBodyTransform->Rotation(_float3(0.f, 1.f, 0.f), m_fMoveAngle);
			}
		}
		else if (dynamic_cast<CKoopaShell*>(pOther->Get_Owner()))
		{
			if (dynamic_cast<CKoopaShell*>(pOther->Get_Owner())->IsTurn())
				Damage_With_Effect(PlayerPos, MyPos);
		}
	}

	//바닥
	if (m_pGameInstance->Is2D())
	{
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
				// 1. 마리오의 바닥 좌표와 블록의 위 좌표 구하기
				_float fMarioTop = m_pColliderCom2D->Get_Max().y + fEpsilon;
				_float fBlockMin = pOther->Get_Min().y;

				// 2. 둘의 차이(내려줘야 하는 y 보정값)
				fDiff = fMarioTop - fBlockMin;

				m_pPhysics->Set_VelocityY(-0.1f);
			}
		}
	}
}

void CMonster::On_Collision_Stay(CCollider* pOther)
{
	if (!m_pGameInstance->Is2D()) return;

	_float fEpsilon = 0.0001f;
	_float3 vPushVector = {};
	_float fDiff = {};
	_float3 vPos{}, vResult{};
	_float3 vVelocity = m_pPhysics->Get_Velocity();

	if (CBaseCube* Block = dynamic_cast<CBaseCube*>(pOther->Get_Owner()))
	{
		_float3 Pos = dynamic_cast<CTransform*>(Block->Get_Component(TEXT("Com_Transform")))->Get_State(STATE::POSITION)
			- m_pBodyTransform->Get_State(STATE::POSITION);
		//2D니까 Z 신경 X
		if (Pos.y > 0.2f)
		{
			abs(Pos.x) > abs(Pos.y) ?
				m_pPhysics->Translate(_float3(Pos.x, 0.f, 0.f))
				: m_pPhysics->Translate(_float3(0.f, Pos.y, 0.f));
		}
	}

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
				m_pPhysics->Translate(vResult);

				m_pPhysics->Reset_Gravity();
				m_pPhysics->Set_Ground(true);
			}
		}
		else if (vPushVector.y > 0 && vVelocity.y > 0)
		{
			// 1. 마리오의 바닥 좌표와 블록의 위 좌표 구하기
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
	}
}

void CMonster::Destroy()
{
	__super::Destroy();

	_float3 vPos = m_pBodyTransform->Get_State(STATE::POSITION);

	m_pGameInstance->UnSubscribe(m_iLevel, TEXT("2DCollider"), this);
	m_pGameInstance->UnSubscribe(m_iLevel, TEXT("3DCollider"), this);
	m_pGameInstance->UnSubscribe(m_iLevel, TEXT("ViewChange"), this);
	m_pGameInstance->PlayEffectSound(L"Monster_Die.wav", m_pGameInstance->RandomChannel(CHANNELID::SOUND_MONSTER_DEAD1, CHANNELID::SOUND_MONSTER_DEAD3), 0.3f);

	for (int i = 0; i < 20; ++i)
	{

		_float X = vPos.x + m_pGameInstance->Rand(-0.3f, 0.3f);
		_float Y = vPos.y + m_pGameInstance->Rand(-0.1f, 0.2f);
		_float Z = vPos.z + m_pGameInstance->Rand(-0.3f, 0.3f);
		_float3 vRandPos = _float3(X, Y, Z);
		m_pGameInstance->PlayEffects(TEXT("Effect_Dust"), vRandPos);
	}
}

void CMonster::Free()
{
	__super::Free();
	if (m_IsCloned)
	{
		m_pGameInstance->UnSubscribe(m_iLevel, TEXT("2DCollider"), this);
		m_pGameInstance->UnSubscribe(m_iLevel, TEXT("3DCollider"), this);
		m_pGameInstance->UnSubscribe(m_iLevel, TEXT("ViewChange"), this);

	}

}