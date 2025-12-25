#include "Mario.h"
#include "Monster.h"
#include "ClientData.h"
#include "OChunk.h"

CMario::CMario(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CModularCreature{ pGraphic_Device }
	, m_pClientInstance{ CClientInstance::GetInstance() }
{
	Safe_AddRef(m_pClientInstance);
}

CMario::CMario(const CMario& Prototype)
	: CModularCreature(Prototype)
	, m_pClientInstance{ Prototype.m_pClientInstance }
{
	Safe_AddRef(m_pClientInstance);
}

HRESULT CMario::Initialize_Prototype()
{
	m_eCollisionGroup = COLLISIONGROUP::PLAYER;
	m_eObjectType = OBJECTTYPE::OBJECT_PLAYER;
	return S_OK;
}

HRESULT CMario::Initialize(void* pArg)
{
	PLAYER_DATA_INFO* pPlayerInfo = m_pClientInstance
		->Get_Data<PLAYER_DATA_INFO>(L"Player_Data");

	m_fGage = 10.f;
	m_fSkillBarTime = 3.f;
	m_iMaxHp = pPlayerInfo->iMaxHp;
	m_iHp = pPlayerInfo->iHp;
	m_iScore = pPlayerInfo->iScore;
	m_iCoin = pPlayerInfo->iCoin;

	if (nullptr == pArg)
		return E_FAIL;

	MARIO_DESC* pMarioDesc = static_cast<MARIO_DESC*>(pArg);

	if (FAILED(__super::Initialize(pMarioDesc)))
		return E_FAIL;

	if (FAILED(Ready_Static_Components()))
		return E_FAIL;

	if (FAILED(Ready_Components(pMarioDesc)))
		return E_FAIL;

	m_iLevel = ENUM_CLASS(pMarioDesc->eLevel);

	// 임시 충돌 테스를 위한 코드 변경.
	m_pBodyTransform->Set_Position(_float3(2.f, 2.f, 2.f));
	m_pBodyTransform->Set_Scale(_float3(0.85f, 0.85f, 0.85f));
	_float3 vPos = m_pBodyTransform->Get_State(STATE::POSITION);
	_float3 vScale = m_pBodyTransform->Get_State(STATE::SCALE);
	m_eLevel = pMarioDesc->eLevel;
	// PHYSX 콜라이더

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
	eBoxColliderDesc.bIsTrigger = false;
	eBoxColliderDesc.eColliderShape = CCollider::SHAPE::BOX;
	eBoxColliderDesc.pGameObject = this;
	eBoxColliderDesc.pOwnerTransform = m_pBodyTransform;
	eBoxColliderDesc.vScale = size * _float3(0.7f, 1.f, 0.7f) * 2.f; // 이렇게 해야 비율이 1이다. 0.5f 기준.
	eBoxColliderDesc.iLevel = ENUM_CLASS(pMarioDesc->eLevel);
	eBoxColliderDesc.collisonMask = static_cast<PxU32>(COLLISIONGROUP::STATIC_BLOCK) |  // 예: 충돌 허용 그룹
		static_cast<PxU32>(COLLISIONGROUP::EVENT_BLOCK) |
		static_cast<PxU32>(COLLISIONGROUP::COLLIDER_BLOCK) |
		static_cast<PxU32>(COLLISIONGROUP::ENEMY) |
		static_cast<PxU32>(COLLISIONGROUP::TRIGGER) |
		static_cast<PxU32>(COLLISIONGROUP::ITEM);


	// Collider 추가.
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_BoxCollider"),
		TEXT("Com_Collider"), reinterpret_cast<CComponent**>(&m_pColliderCom2D), &eBoxColliderDesc)))
		return E_FAIL;

	CPhysics::tagPhysicsDesc physicsDesc{};
	physicsDesc.pTransform = m_pBodyTransform;
	physicsDesc.pCollider = m_pCollider;
	physicsDesc.useGravity = true;
	physicsDesc.pCollider2D = m_pColliderCom2D;

	//physicsDesc.pTransform->Set_Position(_float3(2.f,2.f,2.f));

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Physics"),
		TEXT("Com_Physics"), reinterpret_cast<CComponent**>(&m_pPhysics), &physicsDesc)))
		return E_FAIL;

	m_pCollider->setPosition(ToPxExVec3(_float3(0.f, -5.f, 0.f)));

	// Collider Manager에 등록
	m_pGameInstance->Add_ColliderGroup(ENUM_CLASS(pMarioDesc->eLevel), m_eObjectType, { m_pColliderCom2D, CCollider::STATUS::NONE });

	m_pGameInstance->Subscribe(ENUM_CLASS(m_eLevel), TEXT("AddHp"), this, [this](void* pData) {
		m_iHp += *static_cast<_uint*>(pData);
		});

	m_pGameInstance->Subscribe(ENUM_CLASS(m_eLevel), TEXT("AddCoin"), this, [this](void*) {
		m_iCoin += 1;
		});

	m_pGameInstance->Subscribe(ENUM_CLASS(m_eLevel), TEXT("AddScore"), this, [this](void* Point) {
		m_iScore += *static_cast<_uint*>(Point);
		});

	m_pGameInstance->Subscribe(ENUM_CLASS(m_eLevel), TEXT("GetOffPlatform"), this, [this](void*) {
		Set_Platform(false);
		Transform_To_Collider();
		});

	/*m_pGameInstance->Subscribe(ENUM_CLASS(m_eLevel), TEXT("PlayerInfo_Save"), this, [this](void* pData) {
			m_pClientInstance->Confirm_Data(L"Player_Data"
					, CClientData::Create(static_cast<PLAYER_DATA_INFO*>(pData)));
		});*/

	m_pGameInstance->Publish(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Change_Level"), static_cast<void*>(&m_eLevel));
	m_pCamTransform->Set_PositionZ(-11.f);

	return S_OK;
}

void CMario::Priority_Update(_float fTimeDelta)
{
	if (m_IsDead)
		return;

	__super::Priority_Update(fTimeDelta);

	m_fTimeDelta = fTimeDelta;
}

void CMario::Update(_float fTimeDelta)
{
	if (m_IsDead)
		return;

	__super::Update(fTimeDelta);

	m_mStateMap[IsGround] = m_pPhysics->Is_Ground();

	if (!m_mStateMap[CamTurnStart] &&
		!m_mStateMap[CamTurn_End] &&
		!m_mStateMap[CamTurn_Fall] &&
		!m_mStateMap[Damaged] &&
		!m_mStateMap[ForceMove] ||
		!m_IsPlatform)
		Update_Controle(fTimeDelta);

	Update_CamParent(fTimeDelta);
	Update_Combat(fTimeDelta);
	Update_Particle(fTimeDelta);

	m_mPrevStateMap[IsGround] = m_mStateMap[IsGround];
	m_mPrevStateMap[Look_Right] = m_mStateMap[Look_Right];
	m_mPrevStateMap[Look_Forward] = m_mStateMap[Look_Forward];
	m_mPrevStateMap[Turn_Left] = m_mStateMap[Turn_Left];
	m_mPrevStateMap[Turn_Right] = m_mStateMap[Turn_Right];
	m_mPrevStateMap[Jump_Start] = m_mStateMap[Jump_Start];
	m_mPrevStateMap[Jumping] = m_mStateMap[Jumping];
	m_mPrevStateMap[Crouch] = m_mStateMap[Crouch];
	m_mPrevStateMap[Damaged] = m_mStateMap[Damaged];
}

void CMario::Late_Update(_float fTimeDelta)
{
	if (m_IsDead)
		return;

	__super::Late_Update(fTimeDelta);

	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_LATEBLEND, this);

	if (!m_IsJumpFlatform && m_fFlatformTime <= 0.f)
		m_fFlatformTime = 0.2f;

	// 2D일 때 할 작업.
	if (m_pGameInstance->Is2D())
	{
		if (m_fGage <= 10.f)
			m_fGage += fTimeDelta;
	}
	else
	{
		if (m_fGage > 0.f)
		{
			m_fGage -= fTimeDelta * 0.5f; // 2프레임에 한번 프레임만큼 떨어짐.
		}
		else
		{
			if (m_fSkillBarTime > 0.f)
				m_fSkillBarTime -= fTimeDelta;
			else
			{
				m_fSkillBarTime = 3.f; // 3초에 한번 데미지
				if (m_iHp > 0)
				{
					Get_Damage(1, true);
					m_fGage = 10.f;
				}
			}
		}
	}

	CSkill_Group::Event_DESC eDesc{};
	eDesc.fNextGage = m_fGage;
	m_pGameInstance->Publish(m_iLevel, TEXT("Set_Next_Gage"), &eDesc);

	m_mStateMap[Attacked] = false;

#ifdef _DEBUG
#endif
}

HRESULT CMario::Render()
{
	if (!m_mStateMap[CamTurnStart] && m_mPrevStateMap[CamTurnStart])
	{
		m_fRectTurnTime = 0.f;
		m_mStateMap[CameraTurning] = false;
		ScreenCaptureBind(&m_pTurnTexture_NoneMario);
		ScreenCaptureBind(&m_pTurnTexture);
		m_pTurnTransform->Set_Rotation(_float3(0.f, m_eViewMode == XView ? 0.f : 90.f, 0.f));
		m_pTurnTransform->Do_Spin_World(_float3(0.f, (360.f + 180.f + 90.f) * (m_eViewMode == XView ? 1.f : -1.f), 0.f), m_fTurnTargetTime);
		m_mStateMap[CameraTurning] = true;
	}

	// TurnRect 그리기
	if (m_mStateMap[CameraTurning])
	{
		m_pTurnTransform->Bind_Timer(m_fTimeDelta);
		m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
		m_pGraphic_Device->SetRenderState(D3DRS_ZENABLE, FALSE);
		m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);

		IDirect3DTexture9* g_pBlackTex = nullptr;
		D3DXCreateTexture(m_pGraphic_Device, 1, 1, 1, 0,
			D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &g_pBlackTex);

		D3DLOCKED_RECT lr;
		g_pBlackTex->LockRect(0, &lr, nullptr, 0);
		*(DWORD*)lr.pBits = 0xFF000000;
		g_pBlackTex->UnlockRect(0);

		m_pGraphic_Device->SetTexture(0, g_pBlackTex);

		m_pTurnTransform_Black->Bind_Matrix();

		if (m_fRectTurnTime > 0.845f)
			m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
		else
			m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);

		if (FAILED(m_pTurnRect_Black->Render()))
			return E_FAIL;

		m_pGraphic_Device->SetTexture(0, m_mStateMap[CamTurnQuater] ? m_pTurnTexture_NoneMario : m_pTurnTexture);

		if (m_mStateMap[CamTurnFinal] && !m_mPrevStateMap[CamTurnFinal])
		{
			if (FAILED(ScreenCaptureBind(&m_pTurnTexture_Final)))
				return E_FAIL;
		}

		if (m_fRectTurnTime >= m_fTurnTargetTime * 0.85f)
		{
			m_pGraphic_Device->SetTexture(0, m_pTurnTexture_Final);
		}

		m_pTurnTransform->Set_ScaleX(m_eViewMode == XView ? -1.f : 1.f);
		m_pTurnTransform->Bind_Matrix();

		if (FAILED(m_pTurnRect->Render()))
		{
			Safe_Release(m_pTurnTexture);
			return E_FAIL;
		}

		if (FAILED(m_pTurnRect->Bind_Buffers()))
			return E_FAIL;

		m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
		m_pGraphic_Device->SetRenderState(D3DRS_ZENABLE, TRUE);
		m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	}

	// Frame 그리기
	if (m_mStateMap[CamTurnStart] || m_mStateMap[CameraTurning])
	{
		if (FAILED(ScreenCaptureBind(nullptr)))
			return E_FAIL;

		m_pTurnFrameTransform->Set_Scale((m_vFrameOrgSize * m_fTurnStartTime * 2.f / m_fTurnStartTargetTime));

		if (m_pTurnFrameTransform->Get_State(STATE::SCALE).x > m_vFrameOrgSize.x)
			m_pTurnFrameTransform->Set_Scale(m_vFrameOrgSize);

		m_pTurnTransform->Bind_Timer(m_fTimeDelta);
		m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
		m_pGraphic_Device->SetRenderState(D3DRS_ZENABLE, FALSE);
		m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
		m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
		m_pGraphic_Device->SetRenderState(D3DRS_ALPHAREF, 128);
		m_pGraphic_Device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATEREQUAL);

		m_pTurnTransform->Bind_Matrix(false);
		m_pTurnFrameTransform->Set_State(STATE::LOCALANGLE, _float3(0.f, 0.f, 0.f));
		m_pTurnFrameTransform->Bind_Matrix();

		if (FAILED(m_pTurnFrameTexture->Bind_Texture()))
			return E_FAIL;

		if (FAILED(m_pTurnFrameRect->Bind_Buffers()))
			return E_FAIL;

		if (FAILED(m_pTurnFrameRect->Render()))
			return E_FAIL;
	}

	if (!m_mStateMap[CameraTurning] || m_fRectTurnTime >= m_fTurnTargetTime * 0.85f)
	{
		if (m_fRectTurnTime >= m_fTurnTargetTime * 0.85f)
		{
			if (m_mStateMap[Look_Forward])
				m_pBodyTransform->Set_RotationY(m_pTurnTransform->Get_State(STATE::ANGLE).y);
			else
				m_pBodyTransform->Set_RotationY(m_pTurnTransform->Get_State(STATE::ANGLE).y + 180.f);
		}
		//플랫폼 탄 거
		if (m_IsPlatform)
		{
			m_pGraphic_Device->GetTransform(D3DTS_PROJECTION, &m_IsElevatorMatrix);

			_float4x4 m_TempMatrix{};
			//Fov 수치는 현재 카메라 변경 사항이 있을 때마다 바뀌기 때문에 아직은 하드코딩
			//Elevator의 Fov설정과 동일하게 할것.
			D3DXMatrixPerspectiveFovLH(&m_TempMatrix, D3DXToRadian(m_pGameInstance->Is2D() ? 30.f : 60.f), static_cast<_float>(g_iWinSizeX) / g_iWinSizeY, 0.1f, 100.f);
			m_pGraphic_Device->SetTransform(D3DTS_PROJECTION, &m_TempMatrix);

			if (m_bAlphaBlend)
			{
				m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
				m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
				m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
				m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

				m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
				m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
				m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
			}

			if (FAILED(__super::Render()))
				return E_FAIL;

			m_pGraphic_Device->SetTransform(D3DTS_PROJECTION, &m_IsElevatorMatrix);
		}
		else
		{
			if (m_bAlphaBlend)
			{
				m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
				m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
				m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
				m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

				m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
				m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
				m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
			}

			if (FAILED(__super::Render()))
				return E_FAIL;
		}
	}

	Render_Particle();

	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	m_pGraphic_Device->SetRenderState(D3DRS_ZENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);

	m_mPrevStateMap[CamTurnStart] = m_mStateMap[CamTurnStart];
	m_mPrevStateMap[CameraTurning] = m_mStateMap[CameraTurning];
	m_mPrevStateMap[CamTurnHalf] = m_mStateMap[CamTurnHalf];
	m_mPrevStateMap[CamTurnQuater] = m_mStateMap[CamTurnQuater];
	m_mPrevStateMap[CamTurnFinal] = m_mStateMap[CamTurnFinal];

#ifdef _DEBUG
	if (m_pGameInstance->Is2D())
		m_pColliderCom2D->Render();
#endif
	return S_OK;
}

void CMario::On_Collision_Enter(CCollider* pOther)
{
	if (m_IsPlatform) return;
	if (!m_pGameInstance->Is2D()) return;
	__super::On_Collision_Enter(pOther);

	if (pOther->Get_Owner()->Get_CollisionGroup() == COLLISIONGROUP::COLLIDER_BLOCK)
	{
		m_fPrevGroundHeight = m_pCamTransform->Get_State(STATE::POSITION).y - 0.5f;
		m_mStateMap[IsLand] = true;
	}
	else
		m_mStateMap[IsLand] = false;

	_float fEpsilon = 0.0001f;
	_float3 vPushVector = {};
	_float fDiff = {};
	_float3 vPos{}, vResult{};
	_float3 vVelocity = m_pPhysics->Get_Velocity();

	CJumpPlatform* pJumpPlatform = { nullptr };
	CMonster* monster = { nullptr };

	// 오청크 머리
	if (pOther->Get_Name() == L"OChunk_Head")
	{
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

		vPushVector = CCollisionUtils::Get_PushVector2D({ m_pColliderCom2D->Get_Min(), m_pColliderCom2D->Get_Max() },
			{ pOther->Get_Min(), pOther->Get_Max() });

		if (vPushVector.y < 0.f)
		{
			COChunk* targetObj = dynamic_cast<COChunk*>(pOther->Get_Owner());

			targetObj->Get_Damage(1);

			m_pPhysics->Reset_Gravity();

			m_pPhysics->Set_Velocity(_float3(0.f, 3.f, 0));
		}
	}

	// 오청크 주먹
	if (pOther->Get_Name() == L"OChunk_LeftHand" || pOther->Get_Name() == L"OChunk_RightHand")
	{
		_bool isRight = pOther->Get_Position().x > m_pBodyTransform->Get_State(STATE::POSITION).x;
		Get_Damage(1, isRight);
	}

	if (monster = dynamic_cast<CMonster*>(pOther->Get_Owner()))
	{
		vPushVector = CCollisionUtils::Get_PushVector2D({ m_pColliderCom2D->Get_Min(), m_pColliderCom2D->Get_Max() },
			{ pOther->Get_Min(), pOther->Get_Max() });

		if (vPushVector.y < 0.f)
		{
			m_mStateMap[Attacked] = true;
			m_pPhysics->Set_VelocityY(5.f);
		}
		else
		{
			CKoopaShell* Shell = dynamic_cast<CKoopaShell*>(monster);
			if (Shell == nullptr || Shell->IsTurn())
			{
				m_bDamagePushRight = vPushVector.x > 0.f;
				Get_Damage(1, m_bDamagePushRight);
			}
		}
	}

	if (pOther->Get_Owner()->Get_ObjectType() == CGameObject::OBJECTTYPE::OBJECT_MAP ||
		pOther->Get_Owner()->Get_ObjectType() == CGameObject::OBJECTTYPE::OBJECT_EVENT_BLOCK)
	{
		vPushVector = CCollisionUtils::Get_PushVector2D({ m_pColliderCom2D->Get_Min(), m_pColliderCom2D->Get_Max() },
			{ pOther->Get_Min(), pOther->Get_Max() });

		if (pJumpPlatform = dynamic_cast<CJumpPlatform*>(pOther->Get_Owner()))
		{
			if (vPushVector.y < 0.f)
			{
				Handle_JumpFlatform(pOther->Get_Max().y - fEpsilon, pJumpPlatform->Get_Velocity());
				return;
			}
		}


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

			// 1. 마리오의 위와 블록의 아래 좌표 구하기
			_float fMarioTop = m_pColliderCom2D->Get_Max().y + fEpsilon;
			_float fBlockMin = pOther->Get_Min().y;

			// 2. 둘의 차이(내려줘야 하는 y 보정값)
			fDiff = fMarioTop - fBlockMin;

			m_pPhysics->Set_VelocityY(-0.1f);

			m_mStateMap[Jump_Start] = false;
			m_mStateMap[Jumping] = false;
			m_mStateMap[Jump_AddForce] = false;
		}
		else if (vPushVector.x < 0.f)
		{
			// 1. 마리오의 바닥 좌표와 블록의 왼쪽 좌표 구하기
			_float fMarioLeft = m_pColliderCom2D->Get_Min().x;
			_float fBlockRight = pOther->Get_Max().x + fEpsilon;

			// 2. 둘의 차이(=올려줘야 하는 y 보정값)
			fDiff = fBlockRight - fMarioLeft;

			if (fDiff > 0) // 마리오가 블록 위에 '박힌' 상태일 때만 보정
			{
				vPos = m_pColliderCom2D->Get_Position();
				vResult = vPos;
				vPos.x += fDiff;

				vResult = vPos - vResult;
				m_pPhysics->Translate(vResult);
				m_pPhysics->Set_Ground(false);
			}
		}
		else if (vPushVector.x > 0.f)
		{
			// 1. 마리오의 바닥 좌표와 블록의 왼쪽 좌표 구하기
			_float fMarioRight = m_pColliderCom2D->Get_Max().x + fEpsilon;
			_float fBlockLeft = pOther->Get_Min().x;

			// 2. 둘의 차이(=올려줘야 하는 y 보정값)
			fDiff = fMarioRight - fBlockLeft;

			if (fDiff > 0) // 마리오가 블록 위에 '박힌' 상태일 때만 보정
			{
				vPos = m_pColliderCom2D->Get_Position();
				vResult = vPos;
				vPos.x -= fDiff;

				vResult = vPos - vResult;
				m_pPhysics->Translate(vResult);
				m_pPhysics->Set_Ground(false);
			}
		}
	}
}

void CMario::On_Collision_Stay(CCollider* pOther)
{
	if (m_IsPlatform) return;
	//__super::On_Collision_Stay(pOther);
	_float fEpsilon = 0.0001f;
	_float3 vPushVector = {};
	_float fDiff = {};
	_float3 vPos{}, vResult{};
	_float3 vVelocity = m_pPhysics->Get_Velocity();
	CJumpPlatform* pJumpPlatform = { nullptr };

	if (!m_pGameInstance->Is2D()) return;

	if (pOther->Get_Owner()->Get_ObjectType() == CGameObject::OBJECTTYPE::OBJECT_MAP ||
		pOther->Get_Owner()->Get_ObjectType() == CGameObject::OBJECTTYPE::OBJECT_EVENT_BLOCK)
	{

		vPushVector = CCollisionUtils::Get_PushVector2D({ m_pColliderCom2D->Get_Min(), m_pColliderCom2D->Get_Max() },
			{ pOther->Get_Min(), pOther->Get_Max() });

		if (pJumpPlatform = dynamic_cast<CJumpPlatform*>(pOther->Get_Owner()))
		{
			if (vPushVector.y < 0.f)
			{
				Handle_JumpFlatform(pOther->Get_Max().y - fEpsilon, pJumpPlatform->Get_Velocity());
				return;
			}
		}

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
				m_pPhysics->Translate(vResult);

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
					m_pPhysics->Translate(vResult);

				}
			}
		}
		else if (vPushVector.x > 0.f)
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
				m_pPhysics->Translate(vResult);
			}
		}
	}
}

void CMario::On_Collision_Exit(CCollider* pOther)
{
	if (m_IsPlatform) return;
	__super::On_Collision_Exit(pOther);

	if (pOther->Get_Owner()->Get_CollisionGroup() == COLLISIONGROUP::COLLIDER_BLOCK)
	{
		m_fPrevGroundHeight = m_pCamTransform->Get_State(STATE::POSITION).y - 0.5f;
		m_mStateMap[IsLand] = false;
	}
}


CTransform* CMario::Get_Transform()
{
	return m_pBodyTransform;
}

const _uint CMario::Get_Coin() const
{
	return m_iCoin;
}

const _uint CMario::Get_Score() const
{
	return m_iScore;
}

const _uint CMario::Get_Hp() const
{
	return m_iHp;
}

const _uint CMario::Get_MaxHp() const
{
	return m_iMaxHp;
}

const _bool CMario::Is_Jumping() const
{
	auto iter = m_mStateMap.find(Jumping);
	if (iter != m_mStateMap.end())
		return iter->second;

	return false;
}

const _bool CMario::Is_Platform() const
{
	return m_IsPlatform;
}

CPhysics* CMario::Get_Physics() const
{
	return m_pPhysics;
}

void CMario::Transform_To_Collider()
{
	_float3 vPos = {};
	vPos = m_pBodyTransform->Get_State(STATE::POSITION);
	if (m_pGameInstance->Is2D())
		m_pColliderCom2D->Set_Position(vPos);
	else
		m_pPhysics->Set_Position(vPos);
}

void CMario::On_Collision_Enter(CGameObject* pOther)
{
	CJumpPlatform* pJumpPlatform = { nullptr };
	_float3 vPos{};
	_float fPosX{}, fPosY{}, fPosZ{};
	_float3 vEffectPos = {};
	_float3 vMarioPos{};
	_float3 vVelocity{};
	AABB playerAABB{}, blockAABB{};
	_float fEpsilon = 0.0001f;

	if (pJumpPlatform = dynamic_cast<CJumpPlatform*>(pOther))
	{
		vVelocity = m_pPhysics->Get_Velocity();
		playerAABB = { m_pPhysics->Get_Min(), m_pPhysics->Get_Max() };
		blockAABB = { pJumpPlatform->Get_Min(), pJumpPlatform->Get_Max() };
		vPos = m_pBodyTransform->Get_State(STATE::POSITION);

		if (playerAABB.min.y >= blockAABB.max.y - 0.01f)
		{
			CCollider* pCollider = static_cast<CCollider*>(pOther->Get_Component(L"Com_Collider"));
			Handle_JumpFlatform(pCollider->Get_Max().y - fEpsilon, pJumpPlatform->Get_Velocity());
			return;
		}
	}
}

void CMario::On_Collision_Stay(CGameObject* pOther)
{
	if (dynamic_cast<CStatic_Cube*>(pOther) != nullptr)
	{
		m_fPrevGroundHeight = m_pCamTransform->Get_State(STATE::POSITION).y - 0.5f;
		m_mStateMap[IsLand] = true;
	}
	else
		m_mStateMap[IsLand] = false;

	/*CJumpPlatform* pJumpPlatform = { nullptr };
	_float3 vPos{};
	_float fPosX{}, fPosY{}, fPosZ{};
	_float3 vEffectPos = {};
	_float3 vMarioPos{};
	_float3 vVelocity{};
	AABB playerAABB{}, blockAABB{};
	_float fEpsilon = 0.0001f;

	if (pJumpPlatform = dynamic_cast<CJumpPlatform*>(pOther))
	{
		vVelocity = m_pPhysics->Get_Velocity();
		playerAABB = { m_pPhysics->Get_Min(), m_pPhysics->Get_Max() };
		blockAABB = { pJumpPlatform->Get_Min(), pJumpPlatform->Get_Max() };
		vPos = m_pBodyTransform->Get_State(STATE::POSITION);

		if (playerAABB.min.y >= blockAABB.max.y - 0.01f)
		{
			CCollider* pCollider = static_cast<CCollider*>(pOther->Get_Component(L"Com_Collider"));
			Handle_JumpFlatform(pCollider->Get_Max().y - fEpsilon, pJumpPlatform->Get_Velocity());
			return;
		}
	}*/
}

void CMario::On_Collision_Exit(CGameObject* pOther)
{
	if (pOther->Get_CollisionGroup() == COLLISIONGROUP::COLLIDER_BLOCK)
		m_mStateMap[IsLand] = false;
}


void CMario::On_Overlap_Enter(CGameObject* pOther)
{

}

void CMario::On_Overlap_Stay(CGameObject* pOther)
{

}

void CMario::On_Overlap_Exit(CGameObject* pOther)
{
}

void CMario::On_Collision_Enter(CGameObject* pOther, const _float3& vPush)
{
	__super::On_Collision_Enter(pOther, vPush);

	CMonster* monster = { nullptr }; ;
	if (monster = dynamic_cast<CMonster*>(pOther))
	{
		if (vPush.y < 0.f)
		{
			m_pPhysics->Set_VelocityY(5.f);
			int sound = rand() % 4;
			switch (sound)
			{
			case 0:
				m_pGameInstance->PlayEffectSound(L"Mario_Damaged_Effect.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
				break;
			case 1:
				m_pGameInstance->PlayEffectSound(L"Mario_Damaged_Effect1.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
				break;
			case 2:
				m_pGameInstance->PlayEffectSound(L"Mario_Damaged_Effect2.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
				break;
			case 3:
				m_pGameInstance->PlayEffectSound(L"Mario_Damaged_Effect3.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
				break;
			}
		}
		else
		{
			CKoopaShell* Shell = dynamic_cast<CKoopaShell*>(monster);
			if (Shell == nullptr || Shell->IsTurn())
			{
				m_bDamagePushRight = vPush.x > 0.f;
				Get_Damage(1, m_bDamagePushRight);
			}
		}


		int sound = rand() % 4;
		switch (sound)
		{
		case 0:
			m_pGameInstance->PlayEffectSound(L"Mario_Damaged_Effect.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
			break;
		case 1:
			m_pGameInstance->PlayEffectSound(L"Mario_Damaged_Effect1.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
			break;
		case 2:
			m_pGameInstance->PlayEffectSound(L"Mario_Damaged_Effect2.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
			break;
		case 3:
			m_pGameInstance->PlayEffectSound(L"Mario_Damaged_Effect3.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
			break;
		}
	}
}

void CMario::On_Collision_Stay(CGameObject* pOther, const _float3& vPush)
{
	if (abs(vPush.x) > 0.f)
	{
		m_fAccelerationX = 0.f;
	}
}

void CMario::Update_Controle(_float fTimeDelta)
{
	_float key_forward = 0.f;
	_float key_right = 0.f;

	if (m_eViewMode == XView)
	{
		if (m_pGameInstance->Get_Input()->GetKey(RIGHT))
		{
			key_forward += 1.f;
			key_right += 1.f;
		}
		if (m_pGameInstance->Get_Input()->GetKey(LEFT))
		{
			key_forward -= 1.f;
			key_right -= 1.f;
		}

		m_mStateMap[Look_Forward] = m_mStateMap[Look_Right];
	}
	else
	{
		if (m_pGameInstance->Get_Input()->GetKey(UP))
			key_forward += 1.f;
		if (m_pGameInstance->Get_Input()->GetKey(DOWN))
			key_forward -= 1.f;

		if (m_pGameInstance->Get_Input()->GetKey(LEFT))
			key_right -= 1.f;
		if (m_pGameInstance->Get_Input()->GetKey(RIGHT))
			key_right += 1.f;
	}

	if (m_pGameInstance->Get_Input()->GetKeyDown(RIGHT))
	{
		m_mStateMap[Look_Right] = true;
		Play_Effect(L"Turn");
	}
	if (m_pGameInstance->Get_Input()->GetKeyDown(LEFT))
	{
		m_mStateMap[Look_Right] = false;
		Play_Effect(L"Turn");
	}

	if (m_pGameInstance->Get_Input()->GetKeyUp(RIGHT))
		m_mStateMap[Look_Right] = false;
	if (m_pGameInstance->Get_Input()->GetKeyUp(LEFT))
		m_mStateMap[Look_Right] = true;

	if (m_eViewMode == XView)
	{
		m_mStateMap[Look_Forward] = m_mStateMap[Look_Right];
	}
	else
	{
		if (m_pGameInstance->Get_Input()->GetKeyDown(UP))
			m_mStateMap[Look_Forward] = true;
		if (m_pGameInstance->Get_Input()->GetKeyDown(DOWN))
			m_mStateMap[Look_Forward] = false;
	}


	m_vMoveDir = _float3(key_forward, 0.f, m_eViewMode == XView ? 0.f : key_right);
	D3DXVec3Normalize(&m_vMoveDir, &m_vMoveDir);


	if (!m_mStateMap[Crouch])
	{
		if (key_right < 0.f)
		{
			m_mStateMap[Turn_Right] = false;
			m_mStateMap[Turn_Left] = true;
		}
		else if (key_right > 0.f)
		{
			m_mStateMap[Turn_Left] = false;
			m_mStateMap[Turn_Right] = true;
		}
	}

	_float angleY = m_pBodyTransform->Get_State(STATE::ANGLE).y;

	if (m_mStateMap[Turn_Left])
	{
		if (m_eViewMode == XView)
		{
			m_pBodyTransform->Turn(_float3(0.f, 1.f, 0.f), fTimeDelta * m_fTurnSpeed);

			if (angleY > 350.f || angleY < 10.f)
			{
				m_pBodyTransform->Set_State(STATE::ANGLE, _float3(0.f, 0.f, 0.f));
				m_mStateMap[Turn_Left] = false;
			}
		}
		else
		{
			m_pBodyTransform->Turn(_float3(0.f, 1.f, 0.f), fTimeDelta * m_fTurnSpeed);

			if (angleY < 270.f && angleY > 89.99f)
			{
				m_pBodyTransform->Set_State(STATE::ANGLE, _float3(0.f, 90.f, 0.f));
				m_mStateMap[Turn_Right] = false;
			}
		}
	}
	else if (m_mStateMap[Turn_Right])
	{
		if (m_eViewMode == XView)
		{
			m_pBodyTransform->Turn(_float3(0.f, 1.f, 0.f), fTimeDelta * m_fTurnSpeed);

			if (m_pBodyTransform->Get_State(STATE::ANGLE).y > 179.99f)
			{
				m_pBodyTransform->Set_State(STATE::ANGLE, _float3(0.f, 180.f, 0.f));
				m_mStateMap[Turn_Right] = false;
			}
		}
		else
		{
			m_pBodyTransform->Turn(_float3(0.f, -1.f, 0.f), fTimeDelta * m_fTurnSpeed);

			if (angleY > 90.f && angleY > 269.99f)
			{
				m_pBodyTransform->Set_State(STATE::ANGLE, _float3(0.f, 270.f, 0.f));
				m_mStateMap[Turn_Right] = false;
			}
		}
	}


	if (!m_mStateMap[Crouch] && abs(m_vMoveDir.x) > 0.f)
	{
		m_fAccelerationX += m_fAccelPower * fTimeDelta;

		if (m_fAccelerationX > m_fAccelLimit)
			m_fAccelerationX = m_fAccelLimit;
	}
	else
	{
		if (m_fAccelerationX > 0.f)
		{
			// 감속
			m_fAccelerationX -= m_fBreakPower * fTimeDelta;

			if (m_fAccelerationX < 0.f)
				m_fAccelerationX = 0.f;
		}
	}


	if (abs(m_vMoveDir.z) > 0.f)
	{
		m_fAccelerationZ += m_fAccelPower * fTimeDelta;

		if (m_fAccelerationZ > m_fAccelLimit)
			m_fAccelerationZ = m_fAccelLimit;
	}
	else
	{
		if (m_fAccelerationZ > 0.f)
		{
			m_fAccelerationZ -= m_fBreakPower * fTimeDelta;

			if (m_fAccelerationZ < 0.f)
				m_fAccelerationZ = 0.f;
		}
	}


	if (m_mPrevStateMap[Look_Right] != m_mStateMap[Look_Right])
	{
		if (m_eViewMode == XView)
			m_fAccelerationX = 0.f;
		else
			m_fAccelerationZ = 0.f;
	}
	if (m_eViewMode == ZView && m_mPrevStateMap[Look_Forward] != m_mStateMap[Look_Forward])
		m_fAccelerationX = 0.f;

	_float3 moveToDir = {};

	_float dirX = 0.f;

	if (m_eViewMode == XView)
		dirX = m_fAccelerationX * (m_mStateMap[Look_Right] ? 1.f : -1.f);
	else
		dirX = m_fAccelerationX * (m_mStateMap[Look_Forward] ? 1.f : -1.f);

	_float dirZ = m_fAccelerationZ * (m_mStateMap[Look_Right] ? -1.f : 1.f);

	if (m_eViewMode == XView)
		moveToDir = _float3(dirX, 0.f, 0.f);
	else
		moveToDir = _float3(dirX, 0.f, dirZ);


	if (!m_mStateMap[Crouch])
	{
		m_pPhysics->Translate(moveToDir);

		if (m_vPrevDirection != m_vMoveDir)
		{
			if (!m_mStateMap[Jump_Start])
			{
				if (m_mStateMap[IsGround])
				{
					if (abs(m_vMoveDir.x) > 0.f)
					{
						if (m_eViewMode == XView)
							m_pAnimator->ChangeAnimation(L"Run");
						else
						{
							if (!m_mStateMap[Look_Forward])
								m_pAnimator->ChangeAnimation(L"Run");
							else
								m_pAnimator->ChangeAnimation(L"RunX");
						}
					}
					else
					{
						if (m_eViewMode == XView)
							m_pAnimator->ChangeAnimation(L"Idle");
						else
						{
							if (!m_mStateMap[Look_Forward])
								m_pAnimator->ChangeAnimation(L"Idle");
							else
								m_pAnimator->ChangeAnimation(L"IdleX");

							if (abs(m_vMoveDir.z) > 0.f)
							{
								if (!m_mStateMap[Look_Forward])
									m_pAnimator->ChangeAnimation(L"Run");
								else
									m_pAnimator->ChangeAnimation(L"RunX");
							}
						}
					}
				}

				m_pAnimator->Play();
			}
		}
	}

	m_vPrevDirection = m_vMoveDir;


	if (m_eViewMode == XView)
	{
		if (!m_mStateMap[Jump_Start])
		{
			m_mStateMap[Crouch] = m_pGameInstance->GetInstance()->Get_Input()->GetKey(DOWN);
		}

		if (m_mStateMap[Crouch] && !m_mPrevStateMap[Crouch])
		{
			//m_pCollider->
			m_pAnimator->ChangeAnimation(L"Crouch");
			m_pAnimator->Play(false);
		}
		else if (!m_mStateMap[Crouch] && m_mPrevStateMap[Crouch])
		{
			m_pAnimator->ChangeAnimation(L"Idle");
			m_pAnimator->Play();
		}
	}

	if (m_eViewMode == ZView)
		m_mStateMap[Crouch] = false;

	if (!m_mStateMap[Crouch] && (!m_mStateMap[IsGround] && m_mPrevStateMap[IsGround]))
	{
		if (!m_mStateMap[Crouch])
		{
			if (m_eViewMode == XView)
				m_pAnimator->ChangeAnimation(L"Jump");
			else
			{
				if (!m_mStateMap[Look_Forward])
					m_pAnimator->ChangeAnimation(L"Jump");
				else
					m_pAnimator->ChangeAnimation(L"JumpX");
			}
		}
	}

	// 점프
	if (!m_mStateMap[Jump_Start] && m_pGameInstance->GetInstance()->Get_Input()->GetKeyDown(SPACE))
	{
		m_mStateMap[Jump_Start] = true;
		m_mStateMap[Jumping] = true;
		m_mStateMap[Jump_AddForce] = true;
	}

	if (m_mStateMap[Jumping] && !m_mPrevStateMap[Jumping])
	{
		m_pPhysics->Add_Force(_float3(0.f, m_fJumpPower, 0.f));
		m_pGameInstance->PlayEffectSound(L"Mario_Jump.wav", CHANNELID::SOUND_JUMP, 0.5f);
	}

	if (m_mStateMap[Jump_Start])
	{
		if (m_pGameInstance->GetInstance()->Get_Input()->GetKeyUp(SPACE))
		{
			m_mStateMap[Jump_AddForce] = false;

			if (m_pPhysics->Get_Velocity().y > 0.f)
				m_pPhysics->Set_VelocityY(0.f);
		}
	}

	if (!m_mStateMap[Crouch] && m_mPrevStateMap[Crouch])
	{
		if (m_pGameInstance->GetInstance()->Get_Input()->GetKey(LEFT))
		{
			m_mStateMap[Turn_Right] = false;
			m_mStateMap[Turn_Left] = true;
		}
		else if (m_pGameInstance->GetInstance()->Get_Input()->GetKey(RIGHT))
		{
			m_mStateMap[Turn_Left] = false;
			m_mStateMap[Turn_Right] = true;
		}

		if (abs(m_vMoveDir.x) > 0.f || abs(m_vMoveDir.z) > 0.f)
		{
			if (m_mStateMap[IsGround])
			{
				if (m_eViewMode == XView)
					m_pAnimator->ChangeAnimation(L"Run");
				else
				{
					if (!m_mStateMap[Look_Forward])
						m_pAnimator->ChangeAnimation(L"Run");
					else
						m_pAnimator->ChangeAnimation(L"RunX");
				}
			}
		}
		else
			m_pAnimator->ChangeAnimation(L"Idle");

		m_pAnimator->Play();
	}

	// 땅에서 발을 뗄 때
	if (!m_mStateMap[IsGround] && m_mPrevStateMap[IsGround] && !m_mPrevStateMap[Damaged])
	{
		if (!m_mStateMap[Crouch] && !m_mStateMap[Damaged])
		{
			if (m_eViewMode == XView)
				m_pAnimator->ChangeAnimation(L"Jump");
			else
			{
				if (!m_mStateMap[Look_Forward])
					m_pAnimator->ChangeAnimation(L"Jump");
				else
					m_pAnimator->ChangeAnimation(L"JumpX");
			}

			m_pAnimator->Play(false);
		}
	}

	// 땅에 닿을 경우
	if (m_mStateMap[IsGround])
	{
		if (!m_mPrevStateMap[IsGround])
		{
			m_pPhysics->Set_VelocityX(0.f);

			Play_Effect(L"Landing");

			if (!m_mStateMap[Crouch])
			{
				_float jumpPower = m_pPhysics->Get_Velocity().y;

				m_pPhysics->Set_VelocityY(0.f);

				if (m_mPrevStateMap[Jumping] && jumpPower > 0.f)
					m_pPhysics->Set_VelocityY(jumpPower * 0.5f);

				// 달리고 있을 경우
				if (abs(m_vMoveDir.x) + abs(m_vMoveDir.z) > 0.f)
				{
					if (m_mStateMap[IsGround])
					{
						if (m_eViewMode == XView)
							m_pAnimator->ChangeAnimation(L"Run");
						else
						{
							if (!m_mStateMap[Look_Forward])
								m_pAnimator->ChangeAnimation(L"Run");
							else
								m_pAnimator->ChangeAnimation(L"RunX");
						}
					}
				}
				else
				{
					if (m_eViewMode == XView)
						m_pAnimator->ChangeAnimation(L"Idle");
					else
					{
						if (!m_mStateMap[Look_Forward])
							m_pAnimator->ChangeAnimation(L"Idle");
						else
							m_pAnimator->ChangeAnimation(L"IdleX");
					}
				}

				m_pAnimator->Play();
			}

			m_mStateMap[Jump_Start] = false;
			m_mStateMap[Jumping] = false;
			m_mStateMap[Jump_AddForce] = false;
		}
	}

	// 천장에 닿을 경우
	if (m_pPhysics->Check_PushVector(_float3(0.f, 1.f, 0.f)))
	{
		m_pPhysics->Set_VelocityY(-0.1f);

		m_mStateMap[Jump_Start] = false;
		m_mStateMap[Jumping] = false;
		m_mStateMap[Jump_AddForce] = false;
	}

	// 벽에 닿을 경우
	if (m_pPhysics->Check_PushVector(_float3(-1.f, 0.f, 0.f)))
	{
		m_pPhysics->Set_VelocityX(0.f);
	}
	if (m_pPhysics->Check_PushVector(_float3(1.f, 0.f, 0.f)))
	{
		m_pPhysics->Set_VelocityX(0.f);
	}
}

void CMario::Update_CamParent(_float fTimeDelta)
{
	if (m_mStateMap[IsGround] && m_pGameInstance->Get_Input()->GetKeyDown(TAB))
	{
		m_mStateMap[CamTurnStart] = true;
		m_fTurnStartTime = 0.f;
		m_pPhysics->Set_UseGravity(false);
	}

	if (m_mStateMap[CamTurnStart] && !m_mPrevStateMap[CamTurnStart])
	{
		m_pTurnFrameTransform->Set_ScaleX(m_eViewMode == ZView ? -1.f : 1.f);
		m_pGameInstance->PlayEffectSound(L"Flip_Curosr.wav", CHANNELID::SOUND_MODE_CHANGE, 0.5f);
		m_pAnimator->ChangeAnimation(L"ViewChange");
		m_pAnimator->Play(false);
		//여기에 이벤트 버스 추가
		m_pGameInstance->Publish(ENUM_CLASS(m_eLevel), TEXT("ViewChange"));

		if (m_eViewMode == XView)
			m_pTurnTransform->Set_Rotation(_float3(0.f, 0.f, 0.f));
		else
			m_pTurnTransform->Set_Rotation(_float3(0.f, 90.f, 0.f));
	}

	if (m_mStateMap[CamTurnStart])
	{
		m_fTurnStartTime += fTimeDelta;

		if (m_fTurnStartTime >= m_fTurnStartTargetTime)
		{
			m_mStateMap[CamTurnStart] = false;
			m_mStateMap[CamTurn_End] = true;

			if (m_eViewMode == XView)
				m_pCamTransform->Set_PositionZ(-5.f);
		}
	}

	if (m_mStateMap[CamTurn_End])
	{
		m_fTurnEndTime += fTimeDelta;

		if (m_fTurnEndTime > m_fTurnEndTargetTime)
		{
			if (m_eViewMode == ZView)
			{
				Able_Collider(m_pCollider);
			}
			else
				m_pCamTransform->Set_PositionZ(-10.f);

			if (!m_pPhysics->Check_PushVector(_float3(0.f, -1.f, 0.f)) &&
				m_eViewMode != XView)
			{
				m_pAnimator->ChangeAnimation(L"Fall");
				m_pAnimator->Play();

				m_mStateMap[CamTurn_Fall] = true;
			}
			else
				m_pPhysics->Set_UseGravity(true);

			m_mStateMap[CamTurn_End] = false;
			m_fTurnEndTime = 0.f;

			m_pGameInstance->Change_Space();
		}
	}

	if (m_mStateMap[CamTurn_Fall])
	{
		m_fTurnFallTime += fTimeDelta;

		if (m_fTurnFallTime >= m_fTurnFallTargetTime)
		{
			m_pAnimator->ChangeAnimation(L"Jump");
			m_pAnimator->Play(false);
			m_pPhysics->Set_UseGravity(true);

			m_mStateMap[CamTurn_Fall] = false;
			m_fTurnFallTime = 0.f;
		}
	}

	m_pTurnTransform->Set_Position(m_pBodyTransform->Get_State(STATE::POSITION) + _float3(0.f, 0.f, 0.f));
	m_pTurnTransform_Black->Set_Position(m_pBodyTransform->Get_State(STATE::POSITION) + _float3(0.f, -0.f, 0.f));

	m_pTurnFrameTransform->Set_Position(m_pTurnTransform->Get_State(STATE::POSITION) + _float3(0.f, -0.f, 0.f));
	m_pTurnFrameTransform->Set_Rotation(m_pBodyTransform->Get_State(STATE::ANGLE));
	m_pTurnTransform_Black->Set_Rotation(m_pCamParent->Get_Transform()->Get_State(STATE::ANGLE));

	if (m_mStateMap[CameraTurning] && !m_mStateMap[CamTurnStart])
	{
		m_fRectTurnTime += fTimeDelta;

		if (m_fRectTurnTime >= m_fTurnTargetTime * 0.25f)
			m_mStateMap[CamTurnQuater] = true;
		if (m_fRectTurnTime >= m_fTurnTargetTime * 0.5f)
			m_mStateMap[CamTurnHalf] = true;
		if (m_fRectTurnTime >= m_fTurnTargetTime * 0.85f)
			m_mStateMap[CamTurnFinal] = true;
		if (m_fRectTurnTime >= m_fTurnTargetTime)
		{
			m_mStateMap[CameraTurning] = false;
			m_mStateMap[CamTurnQuater] = false;
			m_mStateMap[CamTurnHalf] = false;
			m_mStateMap[CamTurnFinal] = false;
			m_fRectTurnTime = 0.f;

			Safe_Release(m_pTurnTexture);
		}
	}

	if (m_mStateMap[CamTurnQuater] && !m_mPrevStateMap[CamTurnQuater])
	{
		m_pCamParent->OnTurnProjectionHandler(m_eViewMode == XView ? ZView : XView);
		RotateY90();
	}

	_float3 mapLimit_min = _float3(0.f, 2.5f, 0.f);

	_float3 playerPos = m_pBodyTransform->Get_State(STATE::POSITION);
	_float3 camParentPos = m_pCamParent->Get_Transform()->Get_State(STATE::POSITION);
	_float3 camLocalPos = m_pCamTransform->Get_State(STATE::LOCALPOS);

	m_pCamParent->Get_Transform()->Set_PositionX(playerPos.x);
	m_pCamParent->Get_Transform()->Set_PositionZ(playerPos.z);

	if (m_mStateMap[IsLand] || abs(m_fPrevGroundHeight - m_pBodyTransform->Get_State(STATE::POSITION).y) > 4.f)
	{
		_float camY = camParentPos.y;
		_float targetY = playerPos.y + 1.5f;

		const _float lerpSpeed = 2.5f; // 숫자가 클수록 더 빠름
		camY = camY + (targetY - camY) * lerpSpeed * fTimeDelta;

		m_pCamParent->Get_Transform()->Set_PositionY(camY);
	}
	else if (m_mStateMap[IsGround])
	{
		_float camY = camParentPos.y;
		_float targetY = playerPos.y;

		const _float lerpSpeed = 2.5f; // 숫자가 클수록 더 빠름
		camY = camY + (targetY - camY) * lerpSpeed * fTimeDelta;

		m_pCamParent->Get_Transform()->Set_PositionY(camY);
	}

	if (m_pCamParent->Get_Transform()->Get_State(STATE::POSITION).y < mapLimit_min.y)
	{
		m_pCamParent->Get_Transform()->Set_PositionY(mapLimit_min.y);
	}

	//m_pCamTransform->Set_State(STATE::LOCALPOS, _float3(camLocalPos.x, 0.f, camLocalPos.z));

	//CConsole::Log(to_string(m_pCamParent->Get_Transform()->Get_State(STATE::POSITION).y) + ", " + to_string(playerPos.y) + ", " + to_string(m_pCamTransform->Get_State(STATE::LOCALPOS).y));
}

void CMario::Update_Combat(_float fTimeDelta)
{
	if (m_mStateMap[ForceMove])
	{
		m_fForceMoveTime += fTimeDelta;

		if (m_fForceMoveTime >= m_fForceMoveTargetTime)
		{
			if (m_eViewMode == ZView)
			{
				m_pCollider->setPosition(ToPxExVec3(m_pBodyTransform->Get_State(STATE::POSITION)));
			}
			else
			{
				m_pColliderCom2D->Set_Position(m_pBodyTransform->Get_State(STATE::POSITION));
			}

			m_pAnimator->ChangeAnimation(L"Idle");
			m_pAnimator->Play();

			m_fForceMoveTime = 0.f;
			m_fForceMoveTargetTime = 0.f;
			m_mStateMap[ForceMove] = false;
		}
	}

	if (m_mStateMap[Damaged])
	{
		m_fAccelerationX = 0.f;
		m_fAccelerationZ = 0.f;

		Stop_Effect(L"Run");
		m_fDamagedTime += fTimeDelta;

		if (m_fDamagedTime < m_fDamagedTargetTimed * 0.6f)
		{
			m_pBodyTransform->Add_Position(_float3(m_bDamagePushRight ? -3.5f : 3.5f, 0.f, 0.f) * fTimeDelta);
			if (m_fDamagedTime < m_fDamagedTargetTimed * 0.3f)
				m_pBodyTransform->Add_Position(_float3(0.f, 3.f, 0.f) * fTimeDelta);
			else
			{
				m_pBodyTransform->Add_Position(_float3(0.f, -4.f, 0.f) * fTimeDelta);
				if (m_pBodyTransform->Get_State(STATE::POSITION).y < m_fDamagedGroundY)
					m_pBodyTransform->Set_PositionY(m_fDamagedGroundY);
			}
		}

		if (m_fDamagedTime >= m_fDamagedTargetTimed)
		{
			if (m_eViewMode == ZView)
			{
				m_pCollider->setPosition(ToPxExVec3(m_pBodyTransform->Get_State(STATE::POSITION)));
			}
			else
			{
				m_pColliderCom2D->Set_Position(m_pBodyTransform->Get_State(STATE::POSITION));

				if (m_pGameInstance->Get_Input()->GetKey(LEFT) || m_pGameInstance->Get_Input()->GetKey(RIGHT))
					m_pAnimator->ChangeAnimation(L"Run");
				else
					m_pAnimator->ChangeAnimation(L"Idle");

				if (!m_mStateMap[IsGround])
					m_pAnimator->ChangeAnimation(L"Jump");

				m_pAnimator->Play();
			}

			m_fDamagedTime = 0.f;
			m_mStateMap[Damaged] = false;
		}
	}

	if (m_mStateMap[Invincible])
	{
		m_bAlphaBlend = true;
		m_fInvincibleTime += fTimeDelta;
		m_fTickTime += fTimeDelta;

		if (m_fTickTime > 0.1f)
		{
			m_fTickTime = 0.f;

			m_bAlpha = !m_bAlpha;

			Set_VertexColor(m_bAlpha ? D3DCOLOR_RGBA(255, 255, 255, 255) : D3DCOLOR_RGBA(255, 255, 255, 180));
		}

		if (m_fInvincibleTime >= m_fInvincibleTargetTimed)
		{
			m_bAlphaBlend = false;
			Set_VertexColor(D3DCOLOR_RGBA(255, 255, 255, 255));
			m_fInvincibleTime = 0.f;
			m_mStateMap[Invincible] = false;
		}
	}
}

void CMario::Update_Particle(_float fTimeDelta)
{
	if (m_fAccelerationX > 0.03f)
	{
		m_fRunEffectCrt += fTimeDelta;

		if (m_fRunEffectCrt >= m_fRunEffectRepeat)
		{
			Play_Effect(L"Run");
			m_fRunEffectCrt = 0.f;
		}
	}
	else
	{
		Stop_Effect(L"Run");
		m_fRunEffectCrt = 0.f;
	}

	if (m_mStateMap[Jump_Start])
		Stop_Effect(L"Run");

	for (auto it = m_mMoveEffectList.begin(); it != m_mMoveEffectList.end(); ++it)
	{
		for (auto it1 = (*it).second.transform.begin(); it1 != (*it).second.transform.end(); ++it1)
		{
			(*it1)->Bind_Timer(fTimeDelta);
		}
	}

	if (m_pGameInstance->Get_Input()->GetKeyDown(R))
	{
		Play_Effect(L"Run");
	}
}

void CMario::Render_Particle()
{
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);

	for (auto& [key, effect] : m_mMoveEffectList)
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

void CMario::Get_Damage(_uint iDamage, _bool isRight)
{
	if (m_mStateMap[Attacked] || m_mStateMap[Invincible])
		return;

	m_iHp -= 1;

	m_mStateMap[Jump_Start] = false;
	m_mStateMap[Jumping] = false;
	m_mStateMap[Jump_AddForce] = false;

	m_pPhysics->Set_Velocity(_float3(0.f, 0.f, 0.f));

	if (m_eViewMode == XView)
	{
		_float forceX = isRight ? -1.f : 1.f;
		m_pPhysics->Set_Velocity(_float3(forceX * 1.5f, 2.f, 0.f));
	}

	m_fInvincibleTime = 0.f;
	m_pGameInstance->Publish(ENUM_CLASS(m_eLevel), TEXT("Damage")); // 1고정
	m_mStateMap[Invincible] = true;
	m_fTickTime = 0.f;
	Set_VertexColor(D3DCOLOR_RGBA(255, 255, 2555, 180));

	m_mStateMap[Damaged] = true;

	_float3 EffectPos = m_pBodyTransform->Get_State(STATE::POSITION);
	m_pGameInstance->PlayEffects(TEXT("Effect_Damage_Monster"), EffectPos);

	int sound = rand() % 4;
	switch (sound)
	{
	case 0:
		m_pGameInstance->PlayEffectSound(L"Mario_Damaged_Voice.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
		break;
	case 1:
		m_pGameInstance->PlayEffectSound(L"Mario_Damaged_Voice1.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
		break;
	case 2:
		m_pGameInstance->PlayEffectSound(L"Mario_Damaged_Voice2.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
		break;
	case 3:
		m_pGameInstance->PlayEffectSound(L"Mario_Damaged_Voice3.wav", CHANNELID::SOUND_MARIO_ATTACK, 0.5f);
		break;
	}

	//if (m_eViewMode == ZView)
	//{
	//	m_pCollider->setPosition(ToPxExVec3(_float3(0.f, -50.f, 0.f)));
	//	//Hide_Collider();
	//}
	//else
	//{
	//	m_pColliderCom2D->Set_Position(_float3{ 0.f, -50.f, 0.f });
	//	//Hide_Collider(m_p2DCollider);
	//}

	m_pAnimator->ChangeAnimation(L"Damage");
	m_pAnimator->Play(false);

	m_fDamagedGroundY = m_pBodyTransform->Get_State(STATE::POSITION).y + 0.01f;
}

HRESULT CMario::Ready_Static_Components()
{
	m_bPlayer = true;

	CScreenToTexture::SCREENTOTEXTURE_DESC sttDesc = { g_hWnd };

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_ScreenToTexture",
		L"Com_ScreenToTexture", reinterpret_cast<CComponent**>(&m_pSTT), &sttDesc)))
		return E_FAIL;

	CTransform::TRANSFORM_DESC turnTFDesc = {};
	turnTFDesc.fSpeedPerSec = 0.f;
	turnTFDesc.fRotationPerSec = 0.f;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
		L"Com_VIBuffer_Transform_Turn", reinterpret_cast<CComponent**>(&m_pTurnTransform), &turnTFDesc)))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
		L"Com_VIBuffer_Transform_Black", reinterpret_cast<CComponent**>(&m_pTurnTransform_Black), &turnTFDesc)))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_VIBuffer_Rect",
		L"Com_VIBuffer_Rect_TurnRect", reinterpret_cast<CComponent**>(&m_pTurnRect))))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_VIBuffer_Rect",
		L"Com_VIBuffer_Rect_TurnRect_Black", reinterpret_cast<CComponent**>(&m_pTurnRect_Black))))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
		L"Com_VIBuffer_Transform_TurnFrame", reinterpret_cast<CComponent**>(&m_pTurnFrameTransform), &turnTFDesc)))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_VIBuffer_Rect",
		L"Com_VIBuffer_Rect_TurnFrameRect", reinterpret_cast<CComponent**>(&m_pTurnFrameRect))))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_TurnRectFrame",
		L"Com_Texture_TurnFrameTexture", reinterpret_cast<CComponent**>(&m_pTurnFrameTexture))))
		return E_FAIL;

	return S_OK;
}

HRESULT CMario::Ready_Components(MARIO_DESC* eMarioDesc)
{
	m_pCamParent = dynamic_cast<CCameraParent*>(m_pGameInstance->Get_GameObject(ENUM_CLASS(eMarioDesc->eLevel), L"Layer_CameraParent"));
	Safe_AddRef(m_pCamParent);

	for (_uint i = 0; i < State_Count; ++i)
	{
		m_mStateMap.emplace(i, false);
		m_mPrevStateMap.emplace(i, false);
	}

	HRESULT result = S_OK;

	m_vOffset = _float3(0.f, -0.21f, 0.f);

	__super::Create_PartsInfo(eMarioDesc->eLevel, Body, TEXT("MarioPart_Body"), _float3(0.f, 0.f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Head, TEXT("MarioPart_Head"), _float3(0.f, 0.4f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Arm_Left, TEXT("MarioPart_Arm_Left"), _float3(0.16f, 0.f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Arm_Right, TEXT("MarioPart_Arm_Right"), _float3(-0.1f, 0.f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Hand_Left, TEXT("MarioPart_Hand_Left"), _float3(0.15f, -0.06f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Hand_Right, TEXT("MarioPart_Hand_Right"), _float3(-0.1f, -0.06f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Foot_Right, TEXT("MarioPart_Foot_Right"), _float3(-0.07f, -0.22f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Foot_Left, TEXT("MarioPart_Foot_Left"), _float3(0.06f, -0.22f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Face, TEXT("MarioPart_Face"), _float3(0.f, 0.4f, 0.f), true);

	CAnimator2D::ANIMATORDESC animatorDesc = { this, L"Animator_Mario" };
	__super::Create_Animator(animatorDesc);

#pragma region Idle_Animation
	CAnimation::ANIMATIONDESC anm_Idle_Desc;

	anm_Idle_Desc.startDuration = 0.7f;
	anm_Idle_Desc.interval = 0.25f;

	CAnimation::EditAnimationDescription(anm_Idle_Desc, Body, 0.7f, _float2(0.f, 0.f), _float2(-0.01f, 0.01f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Head, 0.7f, _float2(0.f, 0.4f), _float2(-0.01f, 0.41f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Arm_Left, 0.7f, _float2(0.16f, 0.f), _float2(0.15f, 0.01f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Arm_Right, 0.7f, _float2(-0.1f, 0.f), _float2(-0.11f, 0.01f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Hand_Left, 0.7f, _float2(0.15f, -0.06f), _float2(0.17f, -0.05f), 0, 10.f);
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Hand_Right, 0.7f, _float2(-0.1f, -0.06f), _float2(-0.12f, -0.05f));
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Foot_Left, 0.7f, _float2(0.06f, -0.22f), _float2(0.06f, -0.21f), 0, 5.f);
	CAnimation::EditAnimationDescription(anm_Idle_Desc, Foot_Right, 0.7f, _float2(-0.07f, -0.22f), _float2(-0.07f, -0.21f), 0, 5.f);

	__super::Create_Animation(L"Idle", anm_Idle_Desc);

	__super::Create_PartsInfo(eMarioDesc->eLevel, Body, TEXT("MarioPart_Body"), _float3(0.f, 0.f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Head, TEXT("MarioPart_Head"), _float3(0.f, 0.4f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Arm_Left, TEXT("MarioPart_Arm_Left"), _float3(0.16f, 0.f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Arm_Right, TEXT("MarioPart_Arm_Right"), _float3(-0.1f, 0.f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Hand_Left, TEXT("MarioPart_Hand_Left"), _float3(0.15f, -0.06f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Hand_Right, TEXT("MarioPart_Hand_Right"), _float3(-0.1f, -0.06f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Foot_Right, TEXT("MarioPart_Foot_Right"), _float3(-0.07f, -0.22f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Foot_Left, TEXT("MarioPart_Foot_Left"), _float3(0.06f, -0.22f, 0.f), true);
	__super::Create_PartsInfo(eMarioDesc->eLevel, Face, TEXT("MarioPart_Face"), _float3(0.f, 0.4f, 0.f), true);

#pragma endregion

#pragma region Run Animation
	CAnimation::ANIMATIONDESC anm_Run_Desc;

	anm_Run_Desc.startDuration = 0.1f;
	anm_Run_Desc.endDuration = 0.1f;

	CAnimation::EditAnimationDescription(anm_Run_Desc, Body, anm_Run_Desc.startDuration, _float2(0.f, 0.f), _float2(0.f, 0.015f));
	CAnimation::EditAnimationDescription(anm_Run_Desc, Head, anm_Run_Desc.startDuration, _float2(0.f, 0.4f), _float2(0.f, 0.415f));
	CAnimation::EditAnimationDescription(anm_Run_Desc, Arm_Left, anm_Run_Desc.startDuration, _float2(0.16f, 0.f), _float2(0.16f, 0.015f));
	CAnimation::EditAnimationDescription(anm_Run_Desc, Arm_Right, anm_Run_Desc.startDuration, _float2(-0.1f, 0.f), _float2(-0.1f, -0.015f));
	CAnimation::EditAnimationDescription(anm_Run_Desc, Hand_Left, anm_Run_Desc.startDuration, _float2(0.15f, -0.06f), _float2(0.15f, -0.045f));
	CAnimation::EditAnimationDescription(anm_Run_Desc, Hand_Right, anm_Run_Desc.startDuration, _float2(-0.1f, -0.06f), _float2(-0.1f, -0.045f));
	CAnimation::EditAnimationDescription(anm_Run_Desc, Foot_Left, anm_Run_Desc.startDuration, _float2(0.06f, -0.22f), _float2(0.3f, -0.1f), 0.f, 120.f);
	CAnimation::EditAnimationDescription(anm_Run_Desc, Foot_Right, anm_Run_Desc.startDuration, _float2(-0.07f, -0.22f), _float2(-0.22f, 0.f), 0.f, -90.f);

	__super::Create_Animation(L"Run", anm_Run_Desc);
#pragma endregion

#pragma region Jump_Animation
	CAnimation::ANIMATIONDESC anm_Jump_Desc;
	anm_Jump_Desc.startDuration = 10.f;
	anm_Jump_Desc.endDuration = 0.25f;

	CAnimation::EditAnimationDescription(anm_Jump_Desc, Body, 0.15f, _float2(0.f, 0.f), _float2(0.f, 0.f));
	CAnimation::EditAnimationDescription(anm_Jump_Desc, Head, 0.15f, _float2(0.f, 0.4f), _float2(0.f, 0.4f));
	CAnimation::EditAnimationDescription(anm_Jump_Desc, Arm_Left, 0.15f, _float2(0.16f, 0.f), _float2(0.25f, 0.1f), 0.f, 60.f);
	CAnimation::EditAnimationDescription(anm_Jump_Desc, Arm_Right, 0.15f, _float2(-0.1f, 0.f), _float2(0.f, 0.25f), 0.f, 160.f);
	CAnimation::EditAnimationDescription(anm_Jump_Desc, Hand_Left, 0.15f, _float2(0.15f, -0.06f), _float2(0.3f, 0.1f), 0.f, 60.f);
	CAnimation::EditAnimationDescription(anm_Jump_Desc, Hand_Right, 0.15f, _float2(-0.1f, -0.06f), _float2(-0.25f, 0.475f), 0.f, 260.f);
	CAnimation::EditAnimationDescription(anm_Jump_Desc, Foot_Left, 0.15f, _float2(0.06f, -0.22f), _float2(0.26f, -0.1f), 0.f, 120.f);
	CAnimation::EditAnimationDescription(anm_Jump_Desc, Foot_Right, 0.15f, _float2(-0.07f, -0.22f), _float2(-0.22f, 0.f), 0.f, -90.f);

	__super::Create_Animation(L"Jump", anm_Jump_Desc);
#pragma endregion

#pragma region Crouch Animation
	CAnimation::ANIMATIONDESC anm_Crouch_Desc;
	anm_Crouch_Desc.startDuration = 999999.f;
	anm_Crouch_Desc.endDuration = 0.25f;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Body_Crouch",
		L"Com_Texture_MarioPart_Body_Crouch", reinterpret_cast<CComponent**>(&anm_Crouch_Desc.texture[Body]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Head_Crouch",
		L"Com_Texture_MarioPart_Head_Crouch", reinterpret_cast<CComponent**>(&anm_Crouch_Desc.texture[Head]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Arm_Crouch",
		L"Com_Texture_MarioPart_Arm_Left_Crouch", reinterpret_cast<CComponent**>(&anm_Crouch_Desc.texture[Arm_Left]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Arm_Crouch",
		L"Com_Texture_MarioPart_Arm_Right_Crouch", reinterpret_cast<CComponent**>(&anm_Crouch_Desc.texture[Arm_Right]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Hand_Left_Crouch",
		L"Com_Texture_MarioPart_Hand_Left_Crouch", reinterpret_cast<CComponent**>(&anm_Crouch_Desc.texture[Hand_Left]))))
		return E_FAIL;

	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Body, 0.15f, _float2(0.f, 0.f), _float2(0.05f, -0.07f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Head, 0.15f, _float2(0.f, 0.4f), _float2(-0.1f, 0.22f));
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Arm_Left, 0.15f, _float2(0.16f, 0.1f), _float2(0.1f, 0.02f), 0.f, 210.f);
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Arm_Right, 0.15f, _float2(-0.1f, 0.f), _float2(-0.15f, 0.02f), 0.f, 200.f);
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Hand_Left, 0.15f, _float2(0.15f, -0.06f), _float2(0.05f, 0.08f), 0.f, 215.f);
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Hand_Right, 0.15f, _float2(-0.1f, -0.06f), _float2(-0.2f, 0.08f), 0, -120.f);
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Foot_Left, 0.15f, _float2(0.07f, -0.22f), _float2(0.06f, -0.22f));
	CAnimation::EditAnimationDescription(anm_Crouch_Desc, Foot_Right, 0.15f, _float2(-0.07f, -0.22f), _float2(-0.1f, -0.22f));

	__super::Create_Animation(L"Crouch", anm_Crouch_Desc);
#pragma endregion

#pragma region IdleX Animation
	CAnimation::ANIMATIONDESC anm_IldeX_Desc;
	anm_IldeX_Desc.startDuration = 0.7f;
	anm_IldeX_Desc.interval = 0.25f;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_BodyX",
		L"Com_Texture_MarioPart_HeadX", reinterpret_cast<CComponent**>(&anm_IldeX_Desc.texture[Body]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_HeadX",
		L"Com_Texture_MarioPart_BodyX", reinterpret_cast<CComponent**>(&anm_IldeX_Desc.texture[Head]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Arm_LeftX",
		L"Com_Texture_MarioPart_Arm_LeftX", reinterpret_cast<CComponent**>(&anm_IldeX_Desc.texture[Arm_Left]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Arm_RightX",
		L"Com_Texture_MarioPart_Arm_RightX", reinterpret_cast<CComponent**>(&anm_IldeX_Desc.texture[Arm_Right]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Hand_LeftX",
		L"Com_Texture_MarioPart_Hand_LeftX", reinterpret_cast<CComponent**>(&anm_IldeX_Desc.texture[Hand_Left]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Hand_RightX",
		L"Com_Texture_MarioPart_Hand_RightX", reinterpret_cast<CComponent**>(&anm_IldeX_Desc.texture[Hand_Right]))))
		return E_FAIL;

	CAnimation::EditAnimationDescription(anm_IldeX_Desc, Body, 0.7f, _float2(0.f, 0.f), _float2(-0.01f, 0.01f));
	CAnimation::EditAnimationDescription(anm_IldeX_Desc, Head, 0.7f, _float2(0.f, 0.4f), _float2(-0.01f, 0.41f));
	CAnimation::EditAnimationDescription(anm_IldeX_Desc, Arm_Left, 0.7f, _float2(-0.085f, 0.f), _float2(-0.095f, 0.01f));
	CAnimation::EditAnimationDescription(anm_IldeX_Desc, Arm_Right, 0.7f, _float2(0.16f, 0.f), _float2(0.15f, 0.01f));
	CAnimation::EditAnimationDescription(anm_IldeX_Desc, Hand_Left, 0.7f, _float2(-0.1f, -0.06f), _float2(-0.11f, -0.05f));
	CAnimation::EditAnimationDescription(anm_IldeX_Desc, Hand_Right, 0.7f, _float2(0.11f, -0.06f), _float2(0.10f, -0.05f));
	CAnimation::EditAnimationDescription(anm_IldeX_Desc, Foot_Left, 0.7f, _float2(-0.07f, -0.22f), _float2(-0.07f, -0.21f), 0.f, 5.f);
	CAnimation::EditAnimationDescription(anm_IldeX_Desc, Foot_Right, 0.15f, _float2(0.06f, -0.22f), _float2(0.06f, -0.21f), 0.f, 5.f);

	__super::Create_Animation(L"IdleX", anm_IldeX_Desc);
#pragma endregion

#pragma region RunX Animation
	CAnimation::ANIMATIONDESC anm_RunX_Desc;

	anm_RunX_Desc.startDuration = 0.1f;
	anm_RunX_Desc.endDuration = 0.1f;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_BodyX",
		L"Com_Texture_MarioPart_Head_RunX", reinterpret_cast<CComponent**>(&anm_RunX_Desc.texture[Body]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_HeadX",
		L"Com_Texture_MarioPart_Body_RunX", reinterpret_cast<CComponent**>(&anm_RunX_Desc.texture[Head]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Arm_LeftX",
		L"Com_Texture_MarioPart_Arm_Left_RunX", reinterpret_cast<CComponent**>(&anm_RunX_Desc.texture[Arm_Left]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Arm_RightX",
		L"Com_Texture_MarioPart_Arm_RightX_RunX", reinterpret_cast<CComponent**>(&anm_RunX_Desc.texture[Arm_Right]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Hand_LeftX",
		L"Com_Texture_MarioPart_Hand_Left_RunX", reinterpret_cast<CComponent**>(&anm_RunX_Desc.texture[Hand_Left]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Hand_RightX",
		L"Com_Texture_MarioPart_Hand_Right_RunX", reinterpret_cast<CComponent**>(&anm_RunX_Desc.texture[Hand_Right]))))
		return E_FAIL;

	CAnimation::EditAnimationDescription(anm_RunX_Desc, Body, anm_RunX_Desc.startDuration, _float2(0.f, 0.f), _float2(0.f, 0.015f));
	CAnimation::EditAnimationDescription(anm_RunX_Desc, Head, anm_RunX_Desc.startDuration, _float2(0.f, 0.4f), _float2(0.f, 0.415f));
	CAnimation::EditAnimationDescription(anm_RunX_Desc, Arm_Left, anm_RunX_Desc.startDuration, _float2(-0.085f, 0.f), _float2(-0.085f, 0.015f));
	CAnimation::EditAnimationDescription(anm_RunX_Desc, Arm_Right, anm_RunX_Desc.startDuration, _float2(0.16f, 0.f), _float2(0.16f, 0.015f));
	CAnimation::EditAnimationDescription(anm_RunX_Desc, Hand_Left, anm_RunX_Desc.startDuration, _float2(-0.1f, -0.06f), _float2(-0.1f, -0.045f));
	CAnimation::EditAnimationDescription(anm_RunX_Desc, Hand_Right, anm_RunX_Desc.startDuration, _float2(0.11f, -0.06f), _float2(0.10f, -0.045f));
	CAnimation::EditAnimationDescription(anm_RunX_Desc, Foot_Left, anm_RunX_Desc.startDuration, _float2(-0.07f, -0.22f), _float2(-0.2f, 0.f), 0.f, -80.f);
	CAnimation::EditAnimationDescription(anm_RunX_Desc, Foot_Right, anm_RunX_Desc.startDuration, _float2(0.06f, -0.22f), _float2(0.24f, -0.1f), 0.f, 120.f);

	__super::Create_Animation(L"RunX", anm_RunX_Desc);
#pragma endregion

#pragma region JumpX Animation
	CAnimation::ANIMATIONDESC anm_JumpX_Desc;
	anm_JumpX_Desc.startDuration = 10.f;
	anm_JumpX_Desc.endDuration = 0.25f;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_BodyX",
		L"Com_Texture_MarioPart_Head_RunX_Jump", reinterpret_cast<CComponent**>(&anm_JumpX_Desc.texture[Body]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_HeadX",
		L"Com_Texture_MarioPart_Body_RunX_Jump", reinterpret_cast<CComponent**>(&anm_JumpX_Desc.texture[Head]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Arm_LeftX_Jump",
		L"Com_Texture_MarioPart_Arm_Left_RunX_Jump", reinterpret_cast<CComponent**>(&anm_JumpX_Desc.texture[Arm_Left]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Arm_RightX",
		L"Com_Texture_MarioPart_Arm_RightX_RunX_Jump", reinterpret_cast<CComponent**>(&anm_JumpX_Desc.texture[Arm_Right]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Hand_LeftX",
		L"Com_Texture_MarioPart_Hand_Left_RunX_Jump", reinterpret_cast<CComponent**>(&anm_JumpX_Desc.texture[Hand_Left]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Hand_RightX",
		L"Com_Texture_MarioPart_Hand_Right_RunX_Jump", reinterpret_cast<CComponent**>(&anm_JumpX_Desc.texture[Hand_Right]))))
		return E_FAIL;

	CAnimation::EditAnimationDescription(anm_JumpX_Desc, Body, 0.15f, _float2(0.f, 0.f), _float2(0.f, 0.f));
	CAnimation::EditAnimationDescription(anm_JumpX_Desc, Head, 0.15f, _float2(0.f, 0.4f), _float2(0.f, 0.4f));
	CAnimation::EditAnimationDescription(anm_JumpX_Desc, Arm_Left, 0.15f, _float2(0.16f, 0.f), _float2(0.0f, 0.03f), 0.f, 0.f);
	CAnimation::EditAnimationDescription(anm_JumpX_Desc, Arm_Right, 0.15f, _float2(-0.1f, 0.f), _float2(0.f, 0.25f), 0.f, 160.f);
	CAnimation::EditAnimationDescription(anm_JumpX_Desc, Hand_Left, 0.15f, _float2(0.15f, -0.06f), _float2(-0.05f, -0.047f), 0.f, -50.f);
	CAnimation::EditAnimationDescription(anm_JumpX_Desc, Hand_Right, 0.15f, _float2(-0.1f, -0.06f), _float2(-0.25f, 0.475f), 0.f, 260.f);
	CAnimation::EditAnimationDescription(anm_JumpX_Desc, Foot_Left, 0.15f, _float2(0.06f, -0.22f), _float2(0.22f, -0.1f), 0.f, 80.f);
	CAnimation::EditAnimationDescription(anm_JumpX_Desc, Foot_Right, 0.15f, _float2(-0.07f, -0.22f), _float2(-0.22f, 0.f), 0.f, -90.f);

	__super::Create_Animation(L"JumpX", anm_JumpX_Desc);
#pragma endregion

#pragma region	ViewChange Animation
	CAnimation::ANIMATIONDESC anm_ViewChange_Desc = {};
	anm_ViewChange_Desc.startDuration = 3.f;
	anm_ViewChange_Desc.endDuration = 0.15f;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Hand_Left_ViewChange",
		L"Com_Texture_MarioPart_Head_Left_ViewChange", reinterpret_cast<CComponent**>(&anm_ViewChange_Desc.texture[Hand_Left]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Hand_Right_ViewChange",
		L"Com_Texture_MarioPart_Hand_Right_ViewChange", reinterpret_cast<CComponent**>(&anm_ViewChange_Desc.texture[Hand_Right]))))
		return E_FAIL;

	CAnimation::EditAnimationDescription(anm_ViewChange_Desc, Body, 0.15f, _float2(0.f, 0.f), _float2(-0.05f, 0.02f));
	CAnimation::EditAnimationDescription(anm_ViewChange_Desc, Head, 0.15f, _float2(0.f, 0.4f), _float2(-0.01f, 0.41f), 0.f, -15.f);
	CAnimation::EditAnimationDescription(anm_ViewChange_Desc, Arm_Left, 0.15f, _float2(0.16f, 0.f), _float2(0.17f, 0.2f), 0.f, 105.f);
	CAnimation::EditAnimationDescription(anm_ViewChange_Desc, Arm_Right, 0.15f, _float2(-0.1f, 0.f), _float2(-0.1f, 0.2f), 0.f, -100.f);
	CAnimation::EditAnimationDescription(anm_ViewChange_Desc, Hand_Left, 0.15f, _float2(0.15f, -0.06f), _float2(0.3f, 0.3f), 0, 110.f);
	CAnimation::EditAnimationDescription(anm_ViewChange_Desc, Hand_Right, 0.15f, _float2(-0.1f, -0.06f), _float2(-0.22f, 0.3f), 0, -110.f);
	CAnimation::EditAnimationDescription(anm_ViewChange_Desc, Foot_Left, 0.15f, _float2(0.06f, -0.22f), _float2(0.06f, -0.21f), 0, 15.f);
	CAnimation::EditAnimationDescription(anm_ViewChange_Desc, Foot_Right, 0.15f, _float2(-0.07f, -0.22f), _float2(-0.07f, -0.21f), 0, 15.f);

	__super::Create_Animation(L"ViewChange", anm_ViewChange_Desc);
#pragma endregion

#pragma region Fall Animation
	CAnimation::ANIMATIONDESC anm_Fall_Desc = {};
	anm_Fall_Desc.startDuration = 0.1f;
	anm_Fall_Desc.endDuration = 0.1f;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Head_Fall",
		L"Com_Texture_MarioPart_Head_Fall", reinterpret_cast<CComponent**>(&anm_Fall_Desc.texture[Head]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Hand_Left_ViewChange",
		L"Com_Texture_MarioPart_Head_Left_Fall", reinterpret_cast<CComponent**>(&anm_Fall_Desc.texture[Hand_Left]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Hand_Right_ViewChange",
		L"Com_Texture_MarioPart_Hand_Right_Fall", reinterpret_cast<CComponent**>(&anm_Fall_Desc.texture[Hand_Right]))))
		return E_FAIL;

	CAnimation::EditAnimationDescription(anm_Fall_Desc, Body, anm_Fall_Desc.startDuration, _float2(0.f, 0.f), _float2(-0.05f, 0.02f));
	CAnimation::EditAnimationDescription(anm_Fall_Desc, Head, anm_Fall_Desc.startDuration, _float2(0.f, 0.4f), _float2(-0.01f, 0.41f), 0.f, -15.f);
	CAnimation::EditAnimationDescription(anm_Fall_Desc, Arm_Left, anm_Fall_Desc.startDuration, _float2(0.16f, 0.f), _float2(0.17f, 0.2f), 0.f, 105.f);
	CAnimation::EditAnimationDescription(anm_Fall_Desc, Arm_Right, anm_Fall_Desc.startDuration, _float2(-0.1f, 0.f), _float2(-0.1f, 0.2f), 0.f, -100.f);
	CAnimation::EditAnimationDescription(anm_Fall_Desc, Hand_Left, anm_Fall_Desc.startDuration, _float2(0.15f, -0.06f), _float2(0.3f, 0.28f), 0.f, 120.f);
	CAnimation::EditAnimationDescription(anm_Fall_Desc, Hand_Right, anm_Fall_Desc.startDuration, _float2(-0.1f, -0.06f), _float2(-0.22f, 0.3f), 0, -110.f);
	CAnimation::EditAnimationDescription(anm_Fall_Desc, Foot_Left, anm_Fall_Desc.startDuration, _float2(0.06f, -0.22f), _float2(0.25f, -0.1f), 0.f, 120.f);
	CAnimation::EditAnimationDescription(anm_Fall_Desc, Foot_Right, anm_Fall_Desc.startDuration, _float2(-0.07f, -0.22f), _float2(-0.22f, 0.f), 0.f, -90.f);

	__super::Create_Animation(L"Fall", anm_Fall_Desc);
#pragma endregion

#pragma region Damage Animation
	CAnimation::ANIMATIONDESC anm_Damage_Desc = {};
	anm_Damage_Desc.startDuration = 999999.f;
	anm_Damage_Desc.endDuration = 0.15f;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Body_Damage",
		L"Com_Texture_MarioPart_Body_Damage", reinterpret_cast<CComponent**>(&anm_Damage_Desc.texture[Body_Damage]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Head_Damage",
		L"Com_Texture_MarioPart_Head_Damage", reinterpret_cast<CComponent**>(&anm_Damage_Desc.texture[Head_Damage]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Hand_Left_Damage",
		L"Com_Texture_MarioPart_Hand_Left_Damage", reinterpret_cast<CComponent**>(&anm_Damage_Desc.texture[Hand_Left]))))
		return E_FAIL;
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_MarioPart_Hand_Right_Damage",
		L"Com_Texture_MarioPart_Hand_Right_Damage", reinterpret_cast<CComponent**>(&anm_Damage_Desc.texture[Hand_Right]))))
		return E_FAIL;

	_float startDuration_Dmg = 0.1f;

	CAnimation::EditAnimationDescription(anm_Damage_Desc, Body_Damage, startDuration_Dmg, _float2(0.f, 0.f), _float2(-0.05f, 0.02f), 0.f, -20.f);
	CAnimation::EditAnimationDescription(anm_Damage_Desc, Head_Damage, startDuration_Dmg, _float2(0.f, 0.4f), _float2(0.2f, 0.32f));
	CAnimation::EditAnimationDescription(anm_Damage_Desc, Arm_Left_Damage, startDuration_Dmg, _float2(0.16f, 0.f), _float2(0.22f, 0.05f), 0.f, 50.f);
	CAnimation::EditAnimationDescription(anm_Damage_Desc, Arm_Right_Damage, startDuration_Dmg, _float2(-0.1f, 0.f), _float2(-0.15f, 0.25f), 0.f, -100.f);
	CAnimation::EditAnimationDescription(anm_Damage_Desc, Hand_Left_Damage, startDuration_Dmg, _float2(0.15f, -0.06f), _float2(0.3f, 0.02f), 0.f, 60.f);
	CAnimation::EditAnimationDescription(anm_Damage_Desc, Hand_Right_Damage, startDuration_Dmg, _float2(-0.1f, -0.06f), _float2(-0.19f, 0.28f), 0, -110.f);
	CAnimation::EditAnimationDescription(anm_Damage_Desc, Foot_Left_Damage, startDuration_Dmg, _float2(0.06f, -0.22f), _float2(-0.05f, -0.2f), 0.f, -8.f);
	CAnimation::EditAnimationDescription(anm_Damage_Desc, Foot_Right_Damage, startDuration_Dmg, _float2(-0.07f, -0.22f), _float2(-0.3f, 0.05f), 0.f, -90.f);

	__super::Create_Animation(L"Damage", anm_Damage_Desc);
#pragma endregion

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Texture_Player_Dust",
		L"Com_Texture_Particle_Dust", reinterpret_cast<CComponent**>(&m_pParticleTex))))
		return E_FAIL;

#pragma region Turn Effect
	MARIO_PARTICLE particle_Turn = {};
	particle_Turn.name = L"Turn";
	particle_Turn.texture = m_pParticleTex;

	CTransform::TRANSFORM_DESC ptfDesc = {};

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
		L"Com_VIBuffer_Transform_DustParent_Turn", reinterpret_cast<CComponent**>(&particle_Turn.parent), &ptfDesc)))
		return E_FAIL;

	for (_int i = 0; i < 3; ++i)
	{
		particle_Turn.transform.push_back(nullptr);
		particle_Turn.rect.push_back(nullptr);

		CTransform::TRANSFORM_DESC tfDesc = {};

		if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
			L"Com_VIBuffer_Transform_Dust_Turn" + to_wstring(i), reinterpret_cast<CComponent**>(&particle_Turn.transform.back()), &tfDesc)))
			return E_FAIL;

		if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_VIBuffer_Rect",
			L"Com_VIBuffer_Rect_Dust_Turn" + to_wstring(i), reinterpret_cast<CComponent**>(&particle_Turn.rect.back()))))
			return E_FAIL;

		particle_Turn.transform.back()->Set_Parent(particle_Turn.parent);
	}

	m_mMoveEffectList[L"Turn"] = particle_Turn;
#pragma endregion

#pragma region Run Effect
	MARIO_PARTICLE particle_Run = {};
	particle_Run.name = L"Run";
	particle_Run.texture = m_pParticleTex;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
		L"Com_VIBuffer_Transform_DustParent_Run", reinterpret_cast<CComponent**>(&particle_Run.parent), &ptfDesc)))
		return E_FAIL;

	for (_int i = 0; i < 4; ++i)
	{
		particle_Run.transform.push_back(nullptr);
		particle_Run.rect.push_back(nullptr);

		CTransform::TRANSFORM_DESC tfDesc = {};

		if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
			L"Com_VIBuffer_Transform_Dust_Run" + to_wstring(i), reinterpret_cast<CComponent**>(&particle_Run.transform.back()), &tfDesc)))
			return E_FAIL;

		if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_VIBuffer_Rect",
			L"Com_VIBuffer_Rect_Dust_Run" + to_wstring(i), reinterpret_cast<CComponent**>(&particle_Run.rect.back()))))
			return E_FAIL;

		particle_Run.transform.back()->Set_Parent(particle_Run.parent);
	}

	m_mMoveEffectList[L"Run"] = particle_Run;
#pragma endregion

#pragma region Landing Effect
	MARIO_PARTICLE particle_Lading = {};
	particle_Lading.name = L"Landing";
	particle_Lading.texture = m_pParticleTex;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
		L"Com_VIBuffer_Transform_DustParent_Landing", reinterpret_cast<CComponent**>(&particle_Lading.parent), &ptfDesc)))
		return E_FAIL;

	for (_int i = 0; i < 15; ++i)
	{
		particle_Lading.transform.push_back(nullptr);
		particle_Lading.rect.push_back(nullptr);

		CTransform::TRANSFORM_DESC tfDesc = {};

		if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_Transform",
			L"Com_VIBuffer_Transform_Dust_Landing" + to_wstring(i), reinterpret_cast<CComponent**>(&particle_Lading.transform.back()), &tfDesc)))
			return E_FAIL;

		if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), L"Prototype_Component_VIBuffer_Rect",
			L"Com_VIBuffer_Rect_Dust_Landing" + to_wstring(i), reinterpret_cast<CComponent**>(&particle_Lading.rect.back()))))
			return E_FAIL;

		particle_Lading.transform.back()->Set_Parent(particle_Lading.parent);
	}

	m_mMoveEffectList[L"Landing"] = particle_Lading;
#pragma endregion

	ScreenCaptureBind(nullptr);

	CConsole::Log("Player Spawned");

	return result;
}

void CMario::Handle_JumpFlatform(const _float fBlockTop, const _float3 vVelocity)
{
	_float fTimeDelta = m_pGameInstance->Get_GlobalTime();
	_float3 vPlayerVelocity = m_pPhysics->Get_Velocity();
	_float3 vPos{}, vResult{};
	_float fDiff = {};

	// 바닥 못뚫게 보정.
	if (vPlayerVelocity.y < 0.f)
	{
		// 1. 마리오의 바닥 좌표와 블록의 위 좌표 구하기
		_float fMarioBottom = m_pColliderCom2D->Get_Min().y;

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

	if (!m_IsJumpFlatform)
	{
		m_IsJumpFlatform = true;
		m_pPhysics->Reset_Gravity();

		if (true)
		{
			m_pAnimator->ChangeAnimation(L"Idle");
			m_pAnimator->Play(m_fTimeDelta);
			m_mStateMap[Jump_AddForce] = false;
			m_mStateMap[Jumping] = false;
			m_mStateMap[Jump_Start] = false;
		}
	}
	else if (m_IsJumpFlatform && m_fFlatformTime > 0.f)
	{
		m_fFlatformTime -= fTimeDelta;
	}
	else if (m_IsJumpFlatform && m_fFlatformTime <= 0.f)
	{
		m_IsJumpFlatform = false;

		m_pPhysics->Add_Force(vVelocity);
		m_mStateMap[Jump_Start] = true;
		m_mStateMap[Jumping] = true;
		m_mStateMap[Jumping] = true;
		m_mStateMap[Jump_AddForce] = true;
		m_pAnimator->ChangeAnimation(L"Jump");
		m_pAnimator->Play(false);
	}
}

void CMario::RotateY90()
{
	if (m_eViewMode == XView)
	{
		m_pBodyTransform->Set_Rotation(_float3(0.f, 90.f, 0.f));
		m_mStateMap[Crouch] = false;

		if (!m_mPrevStateMap[Look_Right])
			m_pAnimator->ChangeAnimation(L"Idle");
		else
			m_pAnimator->ChangeAnimation(L"IdleX");
	}
	else
	{
		if (m_mStateMap[Look_Right])
		{
			m_mStateMap[Turn_Left] = false;
			m_mStateMap[Turn_Right] = true;
		}
		else
		{
			m_mStateMap[Turn_Right] = false;
			m_mStateMap[Turn_Left] = true;
		}

		m_pAnimator->ChangeAnimation(L"Idle");
	}

	m_pAnimator->Play();

	auto myPos = ToPxExVec3(m_pBodyTransform->Get_State(STATE::POSITION));

	if (m_eViewMode == XView) // 2D -> 3D
	{
		m_eViewMode = ZView;


		m_pColliderCom2D->Set_Position(ToFloat3(myPos));
		m_pCollider->setPosition(myPos);
		m_pGameInstance->Publish(ENUM_CLASS(m_eLevel), TEXT("2DCollider"));
	}
	else // 3D -> 2D
	{
		m_eViewMode = XView;

		Hide_Collider(m_pCollider);
		m_pColliderCom2D->Set_Position(ToFloat3(myPos));
		m_pGameInstance->Publish(ENUM_CLASS(m_eLevel), TEXT("3DCollider"));
	}

	CConsole::Log(m_eViewMode == XView ? "직교" : "원근");
}

void CMario::Play_Effect(wstring name)
{
	_float duration = m_mMoveEffectList[name].duration;
	_bool isRight = m_mPrevStateMap[Look_Right];

	m_mMoveEffectList[name].enable = true;
	m_mMoveEffectList[name].parent->Set_Position(m_pBodyTransform->Get_State(STATE::POSITION));
	if (m_eViewMode == XView)
		m_mMoveEffectList[name].parent->Add_Position(_float3(isRight ? -0.25f : 0.25f, -0.35f, 0.f));
	else
		m_mMoveEffectList[name].parent->Add_Position(_float3(0.f, -0.3f, isRight ? -0.25f : 0.25f));

	m_mMoveEffectList[name].parent->Set_RotationY(m_eViewMode == XView ? 0.f : -90.f);

	if (name == L"Turn")
	{
		_float startLocalX = 0.f;
		_float targetLocalX = isRight ? -0.3f : 0.3f;
		_float startLocalY = 0.12f;
		_float3 startScale = _float3(0.12f, 0.1f, 1.f);
		_float3 targetScale = _float3(0.f, 0.f, 1.f);

		m_mMoveEffectList[name].transform[0]->Set_Position(_float3(startLocalX, startLocalY, 0.f));
		m_mMoveEffectList[name].transform[0]->Do_Move_Local(_float3(targetLocalX, startLocalY * 1.25f, 0.f), duration);
		m_mMoveEffectList[name].transform[0]->Set_Scale(startScale);
		m_mMoveEffectList[name].transform[0]->Do_Scale(targetScale, duration);

		m_mMoveEffectList[name].transform[1]->Set_Position(_float3(startLocalX, 0.f, 0.f));
		m_mMoveEffectList[name].transform[1]->Do_Move_Local(_float3(targetLocalX * 2.f, 0.f, 0.f), duration);
		m_mMoveEffectList[name].transform[1]->Set_Scale(startScale * 1.5f);
		m_mMoveEffectList[name].transform[1]->Do_Scale(targetScale, duration);

		m_mMoveEffectList[name].transform[2]->Set_Position(_float3(startLocalX, -startLocalY, 0.f));
		m_mMoveEffectList[name].transform[2]->Do_Move_Local(_float3(targetLocalX, -startLocalY * 1.25f, 0.f), duration);
		m_mMoveEffectList[name].transform[2]->Set_Scale(startScale);
		m_mMoveEffectList[name].transform[2]->Do_Scale(targetScale, duration);
	}
	else if (name == L"Run")
	{
		if (m_eViewMode == XView)
		{
			_float startLocalX = isRight ? -0.25f : 0.25f;
			_float targetLocalX = startLocalX;
			_float startLocalY = 0.12f;
			_float3 startScale = _float3(0.12f, 0.1f, 1.f);
			_float3 targetScale = _float3(0.f, 0.f, 1.f);

			duration = 0.2f;

			m_mMoveEffectList[name].transform[0]->Set_Position(_float3(isRight ? -0.3f : 0.3f, 0.f, 0.f));
			m_mMoveEffectList[name].transform[0]->Do_Move_Local(_float3(isRight ? 1.f : -1.f, 0.f, 0.f), duration);
			m_mMoveEffectList[name].transform[0]->Set_Scale(_float3(0.2f, 0.2f, 1.f));
			m_mMoveEffectList[name].transform[0]->Do_Scale(_float3(0.f, 0.f, 1.f), duration);

			m_mMoveEffectList[name].transform[1]->Set_Position(_float3(startLocalX, startLocalY, 0.f));
			m_mMoveEffectList[name].transform[1]->Do_Move_Local(_float3(targetLocalX, startLocalY * 1.6f, 0.f), duration);
			m_mMoveEffectList[name].transform[1]->Set_Scale(startScale);
			m_mMoveEffectList[name].transform[1]->Do_Scale(targetScale, duration);

			m_mMoveEffectList[name].transform[2]->Set_Position(_float3(startLocalX, 0.f, 0.f));
			m_mMoveEffectList[name].transform[2]->Do_Move_Local(_float3(targetLocalX * 1.2f, 0.f, 0.f), duration);
			m_mMoveEffectList[name].transform[2]->Set_Scale(startScale * 1.5f);
			m_mMoveEffectList[name].transform[2]->Do_Scale(targetScale, duration);

			m_mMoveEffectList[name].transform[3]->Set_Position(_float3(startLocalX, -startLocalY, 0.f));
			m_mMoveEffectList[name].transform[3]->Do_Move_Local(_float3(targetLocalX, -startLocalY * 1.6f, 0.f), duration);
			m_mMoveEffectList[name].transform[3]->Set_Scale(startScale);
			m_mMoveEffectList[name].transform[3]->Do_Scale(targetScale, duration);
		}
		else
		{
			m_mMoveEffectList[name].transform[0]->Set_Scale(_float3(0.f, 0.f, 0.f));
			m_mMoveEffectList[name].transform[1]->Set_Scale(_float3(0.f, 0.f, 0.f));
			m_mMoveEffectList[name].transform[2]->Set_Scale(_float3(0.f, 0.f, 0.f));
			m_mMoveEffectList[name].transform[3]->Set_Scale(_float3(0.f, 0.f, 0.f));
		}
	}
	else if (name == L"Landing")
	{
		m_mMoveEffectList[name].parent->Set_State(STATE::POSITION, m_pBodyTransform->Get_State(STATE::POSITION) + _float3(0.f, -0.3f, -0.01f));

		if (m_eViewMode == XView)
			m_mMoveEffectList[name].parent->Set_RotationY(m_mStateMap[Look_Right] ? 180.f : 0.f);
		else
			m_mMoveEffectList[name].parent->Set_RotationY(m_mStateMap[Look_Right] ? 90.f : 270.f);

		for (auto it : m_mMoveEffectList[name].transform)
			it->Set_Scale(_float3(0.f, 0.f, 1.f));

		duration = 0.5f;

		_float3 targetScale = _float3(0.f, 0.f, 1.f);

		m_mMoveEffectList[name].transform[0]->Set_Position(_float3(-0.47f, -0.06f, 0.f));
		m_mMoveEffectList[name].transform[0]->Do_Move_Local(_float3(-0.63f, -0.06f, 0.f), duration);
		m_mMoveEffectList[name].transform[0]->Set_Scale(_float3(0.16f, 0.08f, 1.f));
		m_mMoveEffectList[name].transform[0]->Do_Scale(targetScale, duration);

		m_mMoveEffectList[name].transform[1]->Set_Position(_float3(-0.47f, -0.11f, 0.f));
		m_mMoveEffectList[name].transform[1]->Do_Move_Local(_float3(-0.62f, -0.11f, 0.f), duration);
		m_mMoveEffectList[name].transform[1]->Set_Scale(_float3(0.15f, 0.075f, 1.f));
		m_mMoveEffectList[name].transform[1]->Do_Scale(targetScale, duration);

		m_mMoveEffectList[name].transform[2]->Set_Position(_float3(-0.4f, -0.04f, 0.f));
		m_mMoveEffectList[name].transform[2]->Do_Move_Local(_float3(-0.5f, -0.04f, 0.f), duration);
		m_mMoveEffectList[name].transform[2]->Set_Scale(_float3(0.07f, 0.07f, 1.f));
		m_mMoveEffectList[name].transform[2]->Do_Scale(targetScale, duration);

		m_mMoveEffectList[name].transform[3]->Set_Position(_float3(-0.4f, -0.1f, 0.f));
		m_mMoveEffectList[name].transform[3]->Do_Move_Local(_float3(-0.47f, -0.1f, 0.f), duration);
		m_mMoveEffectList[name].transform[3]->Set_Scale(_float3(0.16f, 0.08f, 1.f));
		m_mMoveEffectList[name].transform[3]->Do_Scale(targetScale, duration);

		m_mMoveEffectList[name].transform[4]->Set_Position(_float3(-0.34f, -0.14f, 0.f));
		m_mMoveEffectList[name].transform[4]->Do_Move_Local(_float3(-0.42f, -0.1f, 0.f), duration);
		m_mMoveEffectList[name].transform[4]->Set_Scale(_float3(0.24f, 0.14f, 1.f));
		m_mMoveEffectList[name].transform[4]->Do_Scale(targetScale, duration);

		m_mMoveEffectList[name].transform[5]->Set_Position(_float3(-0.26f, 0.f, 0.f));
		m_mMoveEffectList[name].transform[5]->Do_Move_Local(_float3(-0.34f, 0.f, 0.f), duration);
		m_mMoveEffectList[name].transform[5]->Set_Scale(_float3(0.12f, 0.12f, 1.f));
		m_mMoveEffectList[name].transform[5]->Do_Scale(targetScale, duration);

		m_mMoveEffectList[name].transform[6]->Set_Position(_float3(-0.1f, 0.f, 0.f));
		m_mMoveEffectList[name].transform[6]->Do_Move_Local(_float3(-0.17f, -0.1f, 0.f), duration);
		m_mMoveEffectList[name].transform[6]->Set_Scale(_float3(0.27f, 0.18f, 1.f));
		m_mMoveEffectList[name].transform[6]->Do_Scale(targetScale, duration);

		_float rightPoint = 0.8f;
		_float upPoint = 0.02f;

		m_mMoveEffectList[name].transform[0 + 7]->Set_Position(_float3(-0.47f + rightPoint, -0.06f, 0.f));
		m_mMoveEffectList[name].transform[0 + 7]->Do_Move_Local(_float3(-0.63f + rightPoint, -0.06f, 0.f), duration);
		m_mMoveEffectList[name].transform[0 + 7]->Set_Scale(_float3(0.16f, 0.08f, 1.f));
		m_mMoveEffectList[name].transform[0 + 7]->Do_Scale(targetScale, duration);

		m_mMoveEffectList[name].transform[1 + 7]->Set_Position(_float3(-0.47f + rightPoint, -0.11f, 0.f));
		m_mMoveEffectList[name].transform[1 + 7]->Do_Move_Local(_float3(-0.62f + rightPoint, -0.11f, 0.f), duration);
		m_mMoveEffectList[name].transform[1 + 7]->Set_Scale(_float3(0.15f, 0.075f, 1.f));
		m_mMoveEffectList[name].transform[1 + 7]->Do_Scale(targetScale, duration);

		m_mMoveEffectList[name].transform[2 + 7]->Set_Position(_float3(-0.4f + rightPoint, -0.04f, 0.f));
		m_mMoveEffectList[name].transform[2 + 7]->Do_Move_Local(_float3(-0.5f + rightPoint, -0.04f, 0.f), duration);
		m_mMoveEffectList[name].transform[2 + 7]->Set_Scale(_float3(0.07f, 0.07f, 1.f));
		m_mMoveEffectList[name].transform[2 + 7]->Do_Scale(targetScale, duration);

		m_mMoveEffectList[name].transform[3 + 7]->Set_Position(_float3(-0.4f + rightPoint, -0.1f, 0.f));
		m_mMoveEffectList[name].transform[3 + 7]->Do_Move_Local(_float3(-0.47f + rightPoint, -0.1f, 0.f), duration);
		m_mMoveEffectList[name].transform[3 + 7]->Set_Scale(_float3(0.16f, 0.08f, 1.f));
		m_mMoveEffectList[name].transform[3 + 7]->Do_Scale(targetScale, duration);

		m_mMoveEffectList[name].transform[4 + 7]->Set_Position(_float3(-0.34f + rightPoint, -0.14f, 0.f));
		m_mMoveEffectList[name].transform[4 + 7]->Do_Move_Local(_float3(-0.42f + rightPoint, -0.1f, 0.f), duration);
		m_mMoveEffectList[name].transform[4 + 7]->Set_Scale(_float3(0.24f, 0.14f, 1.f));
		m_mMoveEffectList[name].transform[4 + 7]->Do_Scale(targetScale, duration);

		m_mMoveEffectList[name].transform[5 + 7]->Set_Position(_float3(-0.26f + rightPoint, 0.f, 0.f));
		m_mMoveEffectList[name].transform[5 + 7]->Do_Move_Local(_float3(-0.34f + rightPoint, 0.f, 0.f), duration);
		m_mMoveEffectList[name].transform[5 + 7]->Set_Scale(_float3(0.12f, 0.12f, 1.f));
		m_mMoveEffectList[name].transform[5 + 7]->Do_Scale(targetScale, duration);

		m_mMoveEffectList[name].transform[6 + 7]->Set_Position(_float3(-0.1f + rightPoint, 0.f, 0.f));
		m_mMoveEffectList[name].transform[6 + 7]->Do_Move_Local(_float3(-0.17f + rightPoint, -0.1f, 0.f), duration);
		m_mMoveEffectList[name].transform[6 + 7]->Set_Scale(_float3(0.27f, 0.18f, 1.f));
		m_mMoveEffectList[name].transform[6 + 7]->Do_Scale(targetScale, duration);
	}
}

void CMario::Stop_Effect(wstring name)
{
	m_mMoveEffectList[name].enable = false;
}

void CMario::ForceMovePlayer(_float3 target, _float duration, wstring animation)
{
	m_mStateMap[ForceMove] = true;

	if (m_eViewMode == ZView)
	{
		Hide_Collider();
	}
	else
	{
		Hide_Collider2D();
	}


	m_pBodyTransform->Set_Position(target);
	m_fForceMoveTargetTime = duration;

	m_pAnimator->ChangeAnimation(animation);
	m_pAnimator->Play();
}

CMario* CMario::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CMario* pInstance = new CMario(pGraphic_Device);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Created : CMario"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CMario::Clone(void* pArg)
{
	CMario* pInstance = new CMario(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CMario"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CMario::Free()
{
	__super::Free();

	PLAYER_DATA_INFO* pPlayerInfo = new PLAYER_DATA_INFO;
	pPlayerInfo->iMaxHp = m_iMaxHp;
	pPlayerInfo->iHp = m_iHp;
	pPlayerInfo->iCoin = m_iCoin;
	pPlayerInfo->iScore = m_iScore;

	m_pClientInstance->Confirm_Data(L"Player_Data", CClientData::Create(
		pPlayerInfo
	));

	Safe_Release(m_pClientInstance);
	Safe_Release(m_pSTT);
	Safe_Release(m_pTurnTransform);
	Safe_Release(m_pTurnTransform_Black);
	Safe_Release(m_pTurnRect);
	Safe_Release(m_pTurnRect_Black);
	Safe_Release(m_pTurnTexture);
	Safe_Release(m_pTurnTexture_NoneMario);
	Safe_Release(m_pTurnTexture_Final);
	Safe_Release(m_pCamParent);
	Safe_Release(m_pTurnFrameTransform);
	Safe_Release(m_pTurnFrameRect);
	Safe_Release(m_pTurnFrameTexture);
	Safe_Release(m_pParticleTex);

	for (auto it = m_mMoveEffectList.begin(); it != m_mMoveEffectList.end(); ++it)
	{
		Safe_Release((*it).second.parent);

		for (auto it1 = (*it).second.transform.begin(); it1 != (*it).second.transform.end(); ++it1)
			Safe_Release(*it1);
		(*it).second.transform.clear();

		for (auto it1 = (*it).second.rect.begin(); it1 != (*it).second.rect.end(); ++it1)
			Safe_Release(*it1);
		(*it).second.rect.clear();
	}

	m_mMoveEffectList.clear();
}

HRESULT CMario::ScreenCaptureBind(IDirect3DTexture9** _targetTex)
{
	// 1) 뷰포트, 뷰/프로젝션 매트릭스 가져오기
	D3DVIEWPORT9 vp;
	m_pGraphic_Device->GetViewport(&vp);

	D3DXMATRIX V, P;
	m_pGraphic_Device->GetTransform(D3DTS_VIEW, &V);
	m_pGraphic_Device->GetTransform(D3DTS_PROJECTION, &P);

	// 2) 월드 좌표 → 스크린 좌표 변환
	D3DXMATRIX I;
	D3DXMatrixIdentity(&I);

	_float3 wPos = m_pBodyTransform->Get_State(STATE::POSITION);
	D3DXVECTOR3 world(wPos.x, wPos.y, wPos.z), scr;
	D3DXVec3Project(&scr, &world, &vp, &P, &V, &I);

	// 3) 클라이언트 영역 크기
	RECT rcClient = {};
	GetClientRect(g_hWnd, &rcClient);
	const _int winX = rcClient.right - rcClient.left;    // 화면 너비 (픽셀)
	const _int winY = rcClient.bottom - rcClient.top;    // 화면 높이 (픽셀)

	// 4) 캐릭터 월드 스케일을 가져와서, 캡처 크기에 반영
	_float3 vScale = m_pBodyTransform->Get_State(STATE::SCALE) * 0.9f;
	//    vScale.x, vScale.y, vScale.z 중 하나를 기준으로 픽셀 크기를 조정
	//    (예: x축 스케일에 비례해서 캡처 영역 너비를 결정)
	const float BASE_RATIO = 0.13f;           // 기본 캡처 비율 (화면 너비 대비)
	const float SCALE_FACTOR = vScale.x;      // 스케일 배수 (캐릭터 크기 반영)

	// 캡처 픽셀 크기(너비/높이)를 동적으로 계산
	_int CAP_W = static_cast<_int>(winX * BASE_RATIO * SCALE_FACTOR);
	_int CAP_H = CAP_W;   // 정사각형 영역을 원하면 CAP_W와 동일하게 설정

	CAP_W = static_cast<_int>(CAP_W * 0.85f); // 50%로 줄이려면 0.5f
	if (CAP_W < 1) CAP_W = 1;               // 최소 1픽셀 이상

	// 5) 스크린 좌표(scr) 중심으로 사각형 영역을 잡되, 약간 여유를 두도록 반지름을 조정
	int halfW = CAP_W / 2;
	int halfH = CAP_H / 2;

	int left = static_cast<int>(scr.x) - halfW;
	int top = static_cast<int>(scr.y) - halfH;
	int right = static_cast<int>(scr.x) + halfW;
	int bottom = static_cast<int>(scr.y) + halfH;

	// 6) 화면 경계를 벗어나지 않도록 클램핑
	left = max(0, left);
	top = max(0, top);
	right = min<_int>(vp.Width - 1, right);
	bottom = min<_int>(vp.Height - 1, bottom);

	// 경계를 조정하다 보면 너비/높이가 변경될 수 있으므로 재계산
	int capW = right - left + 1;
	int capH = bottom - top + 1;

	// 7) (선택) 캡처 사각형 비율에 맞춰 월드 스케일로 TurnRect 크기 설정
	//    (기존 로직 유지)
	const float WORLD_X = 1.3f;
	float ratio = static_cast<float>(capH) / capW;
	m_pTurnTransform->Set_Scale(_float3(WORLD_X, WORLD_X * ratio, 1.f));
	m_pTurnTransform_Black->Set_Scale(_float3(WORLD_X, WORLD_X * ratio, 1.f));
	m_pTurnFrameTransform->Set_Scale(_float3(1.f, 1.f, 1.f) * 1.05f * 2.f);
	m_pTurnFrameTransform->Set_ScaleZ(1.f);

	_float3 frameSize = m_pTurnFrameTransform->Get_State(STATE::SCALE);
	m_pTurnFrameTransform->Set_Parent(m_pTurnTransform_Black);
	m_pTurnFrameTransform->Set_State
	(
		STATE::LOCALPOS,
		_float3(-frameSize.x * 0.25f, frameSize.y * 0.25f, 0.f)
	);
	m_vFrameOrgSize = m_pTurnFrameTransform->Get_State(STATE::SCALE);

	// 8) _targetTex이 nullptr이면 캡처 없이 스케일 조정만 하고 리턴
	if (!_targetTex)
		return S_OK;

	// 9) 기존의 텍스처가 있으면 해제 후 새로 캡처
	Safe_Release(*_targetTex);
	*_targetTex = static_cast<IDirect3DTexture9*>
		(m_pSTT->ScreenCapture(left, top, capW, capH + 30));
	if (!*_targetTex)
		return E_FAIL;

	return S_OK;
}