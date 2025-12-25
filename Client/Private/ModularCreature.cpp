#include "ModularCreature.h"

CModularCreature::CModularCreature(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CGameObject{ pGraphic_Device }
{
}

CModularCreature::CModularCreature(const CModularCreature& Prototype)
	: CGameObject(Prototype)
{

}

void CModularCreature::Set_VertexColor(D3DCOLOR _color)
{
	for (auto ver : m_Modules)
		ver->Change_SpriteColor(_color);
}

HRESULT CModularCreature::Initialize(void* pArg)
{
	MODULAR_DESC* pModularDesc = static_cast<MODULAR_DESC*>(pArg);
	if (FAILED(Ready_Components()))
		return E_FAIL;

	CAnimation::tagAnimationDesc animInfo;
	animInfo.startPos[3] = _float2(0.f, 0.f);


	return S_OK;
}

HRESULT CModularCreature::Initialize_Prototype()
{

	return S_OK;
}

void CModularCreature::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
	if (m_IsPlatform) return;

	if (m_pAnimator && !m_bAwake)
	{
		m_pAnimator->Play(fTimeDelta);
		m_bAwake = true;
	}
}

void CModularCreature::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
	if (m_IsPlatform) return;

	if (m_pBodyTransform)
		m_pBodyTransform->Bind_Timer(fTimeDelta);

	for (auto md : m_Modules)
	{
		if (md->Get_Transform())
			md->Get_Transform()->Bind_Timer(fTimeDelta);
	}

	if (m_pAnimator)
		m_pAnimator->Update(fTimeDelta);

	
	if (m_pPhysics)
		m_pPhysics->Update(fTimeDelta);
}

void CModularCreature::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	
	if (m_IsPlatform) 
		return;

	if (m_pPhysics)
		m_pPhysics->Late_Update(fTimeDelta);

	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_BLEND, this);

	__super::Compute_CamDistance(m_pBodyTransform);
}

HRESULT CModularCreature::Render()
{
	if (!m_bAlphaBlend)
		SetOn_RenderState();

	if (!m_pCamTransform)
		return E_FAIL;

	_float3 myPos = m_pBodyTransform->Get_State(STATE::POSITION);
	_float3 camPos = m_pCamTransform->Get_State(STATE::POSITION);

	_float3 myLook = m_pBodyTransform->Get_State(STATE::LOOK);
	_float3 camLook = m_pCamTransform->Get_State(STATE::LOOK);

	_float3 toObject = myPos - camPos;
	D3DXVec3Normalize(&toObject, &toObject);

	_float3 normalizedObjLook = myLook;
	D3DXVec3Normalize(&normalizedObjLook, &normalizedObjLook);

	_float dot = D3DXVec3Dot(&normalizedObjLook, &toObject);

	vector<CModule*> sortedModules = m_Modules;

	if (dot > 0)
		m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	else
		m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);

	sort(sortedModules.begin(), sortedModules.end(),
		[](CModule* a, CModule* b)
		{
			return a->Get_PartIndex() < b->Get_PartIndex(); // 오름차순
		});

	for (_int i = 0; i < sortedModules.size(); ++i)
	{
		m_pBodyTransform->Bind_Matrix();

		CTransform* pTransform = sortedModules[i]->Get_Transform();

		float depthOffset = 0.0001f * i;

		if (pTransform)
		{
			_float3 pos = sortedModules[i]->Get_Transform()->Get_State(STATE::LOCALPOS);
			if (dot > 0)
				depthOffset *= -1.f;
			pos.z = depthOffset;
			sortedModules[i]->Get_Transform()->Set_State(STATE::LOCALPOS, pos);
			sortedModules[i]->Get_Transform()->Bind_Matrix();
		}
		else
			return E_FAIL;

		if (FAILED(sortedModules[i]->Get_Texture()->Bind_Texture(sortedModules[i]->Get_TexutureIndex())))
			return E_FAIL;

		CVIBuffer_ColorRect* pTexture = sortedModules[i]->Get_Buffer();

		if (pTexture)
		{
			sortedModules[i]->Get_Buffer()->Bind_Buffers();
			sortedModules[i]->Get_Buffer()->Render();
		}
		else
			return E_FAIL;
	}

	Reset_RenderState();

	return S_OK;
}

void CModularCreature::Free()
{
	__super::Free();

	for (auto module : m_Modules)
		Safe_Release(module);

	Safe_Release(m_pColliderCom2D);
	Safe_Release(m_pBodyTransform);
	Safe_Release(m_pCamTransform);
	
	Safe_Release(m_pAnimator);
	Safe_Release(m_pPhysics);

	if (m_IsCloned)
	{
		if (m_pCollider)
		{
			m_pCollider->release();
			m_pCollider = nullptr;

			delete m_pColliderCallback;
			m_pColliderCallback = nullptr;
		}
	}

	m_Modules.clear();
}

void CModularCreature::Destroy()
{

}

void CModularCreature::On_Collision_Enter(CGameObject* pOther, const _float3& vPush)
{
}

void CModularCreature::On_Collision_Enter(CCollider* pOther)
{
	_float fEpsilon = 0.001f;
	_float3 vPushVector = {};
	_float fDiff = {};
	vPushVector = CCollisionUtils::Get_PushVector2D({ m_pColliderCom2D->Get_Min(), m_pColliderCom2D->Get_Max() },
		{ pOther->Get_Min(), pOther->Get_Max() });

	if (pOther->Get_Owner()->Get_ObjectType() == CGameObject::OBJECTTYPE::OBJECT_MAP ||
		pOther->Get_Owner()->Get_ObjectType() == CGameObject::OBJECTTYPE::OBJECT_EVENT_BLOCK)
	{
		if (vPushVector.y < 0.f)
		{
			// 1. 마리오의 바닥 좌표와 블록의 위 좌표 구하기
			_float fMarioBottom = m_pColliderCom2D->Get_Min().y;
			_float fBlockTop = pOther->Get_Max().y - fEpsilon;

			// 2. 둘의 차이(=올려줘야 하는 y 보정값)
			fDiff = fBlockTop - fMarioBottom;

			if (fDiff > 0) // 마리오가 블록 위에 '박힌' 상태일 때만 보정
			{
				_float3 vPos = m_pColliderCom2D->Get_Position();
				vPos.y += fDiff;
				m_pBodyTransform->Set_State(STATE::POSITION, vPos);
				//m_pColliderCom2D->move(vPos - m_pColliderCom2D->Get_Position());
				m_pPhysics->Set_Ground(true);
			}
		}
		else if (vPushVector.x < 0.f)
		{
			_float fMarioLeft = m_pColliderCom2D->Get_Min().x;
			_float fBlockRight = pOther->Get_Max().x + fEpsilon;

			// 2. 둘의 차이(올려줘야 하는 x 보정값)
			fDiff = fBlockRight - fMarioLeft;

			if (fDiff > 0)
			{
				_float3 vPos = m_pBodyTransform->Get_State(STATE::POSITION);
				vPos.x += fDiff;
				m_pBodyTransform->Set_State(STATE::POSITION, vPos);
				//m_pColliderCom2D->move(vPos - m_pColliderCom2D->Get_Position());
				m_pPhysics->Set_Ground(true);
			}
		}
		else if (vPushVector.x > 0.f)
		{
			// Mario가 Block의 왼쪽에서 오른쪽으로 박힘 (오른쪽 벽에 닿음)
			_float fMarioRight = m_pColliderCom2D->Get_Max().x;
			_float fBlockLeft = pOther->Get_Min().x - fEpsilon;
			fDiff = fBlockLeft - fMarioRight;

			if (fDiff < 0) // 이미 block 안에 박힌 경우만
			{
				_float3 vPos = m_pBodyTransform->Get_State(STATE::POSITION);
				vPos.x += fDiff; // fDiff가 음수이므로 왼쪽으로 이동
				m_pBodyTransform->Set_State(STATE::POSITION, vPos);
				m_pPhysics->Set_Ground(false); // 벽에 부딪힌 건 ground가 아님
			}
		}
	}

}

void CModularCreature::On_Collision_Stay(CCollider* pOther)
{
	_float fEpsilon = 0.0001f;
	_float3 vPushVector = {};
	_float fDiff = {};
	vPushVector = CCollisionUtils::Get_PushVector2D({ m_pColliderCom2D->Get_Min(), m_pColliderCom2D->Get_Max() },
		{ pOther->Get_Min(), pOther->Get_Max() });

	if (pOther->Get_Owner()->Get_ObjectType() == CGameObject::OBJECTTYPE::OBJECT_MAP ||
		pOther->Get_Owner()->Get_ObjectType() == CGameObject::OBJECTTYPE::OBJECT_EVENT_BLOCK)
	{
		if (vPushVector.y < 0.f)
		{
			// 1. 마리오의 바닥 좌표와 블록의 위 좌표 구하기
			_float fMarioBottom = m_pColliderCom2D->Get_Min().y;
			_float fBlockTop = pOther->Get_Max().y - fEpsilon;

			// 2. 둘의 차이(=올려줘야 하는 y 보정값)
			fDiff = fBlockTop - fMarioBottom;

			if (fDiff > 0) // 마리오가 블록 위에 '박힌' 상태일 때만 보정
			{
				_float3 vPos = m_pBodyTransform->Get_State(STATE::POSITION);
				vPos.y += fDiff;
				m_pBodyTransform->Set_State(STATE::POSITION, vPos);
				//m_pColliderCom2D->move(vPos - m_pColliderCom2D->Get_Position());
				m_pPhysics->Set_Ground(true);
			}
		}
		//else if (vPushVector.x < 0.f)
		//{
		//	_float fMarioLeft = m_pColliderCom2D->Get_Min().x;
		//	_float fBlockRight = pOther->Get_Max().x + fEpsilon;

		//	// 2. 둘의 차이(올려줘야 하는 x 보정값)
		//	fDiff = fBlockRight - fMarioLeft;

		//	if (fDiff > 0)
		//	{
		//		_float3 vPos = m_pBodyTransform->Get_State(STATE::POSITION);
		//		vPos.x += fDiff;
		//		m_pBodyTransform->Set_State(STATE::POSITION, vPos);
		//		//m_pColliderCom2D->move(vPos - m_pColliderCom2D->Get_Position());
		//		m_pPhysics->Set_Ground(true);
		//	}
		//}
		//else if (vPushVector.x > 0.f)
		//{
		//	// Mario가 Block의 왼쪽에서 오른쪽으로 박힘 (오른쪽 벽에 닿음)
		//	_float fMarioRight = m_pColliderCom2D->Get_Max().x;
		//	_float fBlockLeft = pOther->Get_Min().x - fEpsilon;
		//	fDiff = fBlockLeft - fMarioRight;

		//	if (fDiff < 0) // 이미 block 안에 박힌 경우만
		//	{
		//		_float3 vPos = m_pBodyTransform->Get_State(STATE::POSITION);
		//		vPos.x += fDiff; // fDiff가 음수이므로 왼쪽으로 이동
		//		m_pBodyTransform->Set_State(STATE::POSITION, vPos);
		//		m_pPhysics->Set_Ground(false); // 벽에 부딪힌 건 ground가 아님
		//	}
		//}
	}
}

void CModularCreature::On_Collision_Exit(CCollider* pOther)
{
	m_pPhysics->Set_Ground(false);
}

void CModularCreature::Hide_Collider()
{
	m_pPhysics->Set_Collider(nullptr);
	m_pCollider->setPosition(ToPxExVec3(_float3(0.f, -50.f, 0.f)));
}

void CModularCreature::Hide_Collider2D()
{
	m_pColliderCom2D->Set_Position({ 0.f, -50.f, 0.f });
}


void CModularCreature::Hide_Collider(PxController* collider)
{
	m_pPhysics->Set_Collider(nullptr);
	collider->setPosition(ToPxExVec3(_float3(0.f, -50.f, 0.f)));
}

void CModularCreature::Able_Collider()
{
	m_pCollider->setPosition(ToPxExVec3(_float3(m_pBodyTransform->Get_State(STATE::POSITION))));
	m_pPhysics->Set_Collider(m_pCollider);
}

void CModularCreature::Able_Collider(PxController* collider)
{
	collider->setPosition(ToPxExVec3(_float3(m_pBodyTransform->Get_State(STATE::POSITION))));
	m_pPhysics->Set_Collider(collider);
}

vector<class CModule*>& CModularCreature::Get_ModuleList()
{
	return m_Modules;
}

CModule* CModularCreature::Get_Module(const _int part)
{
	return m_Modules[part];
}

const _bool CModularCreature::Is_Platform() const
{
	return m_IsPlatform;
}

void CModularCreature::Set_Platform(const _bool IsPlatform)
{
	m_IsPlatform = IsPlatform;
}

HRESULT CModularCreature::Ready_Components()
{
	CTransform::TRANSFORM_DESC transformDesc{};
	transformDesc.fSpeedPerSec = 5.f;
	transformDesc.fRotationPerSec = D3DXToRadian(90.0f);

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Transform"),
		TEXT("Com_Transform"), reinterpret_cast<CComponent**>(&m_pBodyTransform), &transformDesc)))
		return E_FAIL;  

	m_pBodyTransform->Set_Position(_float3(0.f, 0.f, 0.f));

	return S_OK;
}

void CModularCreature::SetOn_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
}

void CModularCreature::Reset_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
}

HRESULT CModularCreature::Create_PartsInfo(const LEVEL eLevel, const _int part, const _wstring& name, const _float3 position, _bool staticTexture)
{
	CTransform::TRANSFORM_DESC eTransformDesc{};

	CModule::MODULE_DESC moduleDesc;
	moduleDesc.parent = this;
	moduleDesc.iPart = part;
	moduleDesc.strName = name;
	moduleDesc.transform = nullptr;
	moduleDesc.buffer = nullptr;
	moduleDesc.texture = nullptr;

	if (!m_pCamTransform)
	{
		CGameObject* camObj = m_pGameInstance->Get_GameObject(ENUM_CLASS(eLevel), TEXT("Layer_Camera"));

		if (camObj)
		{
			m_pCamTransform = dynamic_cast<CTransform*>(camObj->Get_Component(L"Com_Transform"));
			Safe_AddRef(m_pCamTransform);
		}
		else
			return E_FAIL;
	}

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Transform"),
		L"Com_Transfm_" + name, reinterpret_cast<CComponent**>(&moduleDesc.transform), &eTransformDesc)))
		return E_FAIL;

	moduleDesc.transform->Set_Position(position);

	if (FAILED(__super::Add_Component(staticTexture ? ENUM_CLASS(LEVEL::LEVEL_STATIC) : ENUM_CLASS(eLevel), L"Prototype_Component_Texture_" + name,
		L"Com_Texture_" + name, reinterpret_cast<CComponent**>(&moduleDesc.texture))))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_VIBuffer_ColorRect"),
		L"Com_VIBuffer_" + name, reinterpret_cast<CComponent**>(&moduleDesc.buffer))))
		return E_FAIL;

	moduleDesc.transform->Set_Parent(m_pBodyTransform);
	CModule* pNewModule = nullptr;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Module"),
		L"Com_Moduler_" + name, reinterpret_cast<CComponent**>(&pNewModule), &moduleDesc)))
		return E_FAIL; 

	m_Modules.push_back(pNewModule);

	return S_OK;
}

HRESULT CModularCreature::Create_Collider(_float3 fSize, _uint iLevel)
{
	// PHYSX 콜라이더

	//_float3 size = m_pBodyTransform->Get_State(STATE::SCALE) * 0.5f;
	m_pBodyTransform->Bind_Matrix();

	PxBoxControllerDesc desc;
	desc.halfSideExtent = fSize.x-0.7f;
	desc.halfHeight = fSize.y;
	desc.halfForwardExtent = fSize.z-0.2f;
	desc.material = nullptr; // 직접 설정하지 않으면 PhysX 매니저에서 디폴트 material 사용하도록 할거임 
	desc.position = PxExtendedVec3(2.f, 2.f, 2.f); // 초기 위치
	desc.stepOffset = 0.1f; // 0.1 높이 까지는 그냥 계단처럼 이동 가능하게 함 
	desc.slopeLimit = cosf(PxPi / 4); // 45도 경사까지 이동 가능
	desc.contactOffset = 0.01f; // 민감도 낮을 수록 땅에 더 잘 붙음 하지만 땅이 얇을 떄 뚫고 갈 가능성 있음 
	desc.upDirection = PxVec3(0, 1, 0);
	m_pCollider = m_pGameInstance->Create_Controller(desc, this);

	CBoxCollider::BOXCOLLIIDER_DESC eBoxColliderDesc;
	eBoxColliderDesc.bIsTrigger = false;
	eBoxColliderDesc.eColliderShape = CCollider::SHAPE::BOX;
	eBoxColliderDesc.pGameObject = this;
	eBoxColliderDesc.pOwnerTransform = m_pBodyTransform;
	eBoxColliderDesc.vScale = fSize * _float3(0.5f, 2.f, 0.7f); // 이렇게 해야 비율이 1이다. 0.5f 기준.
	eBoxColliderDesc.iLevel = iLevel;

	eBoxColliderDesc.collisonMask = static_cast<PxU32>(COLLISIONGROUP::STATIC_BLOCK) |  // 예: 충돌 허용 그룹
									static_cast<PxU32>(COLLISIONGROUP::EVENT_BLOCK) |
									static_cast<PxU32>(COLLISIONGROUP::ENEMY) |
									static_cast<PxU32>(COLLISIONGROUP::COLLIDER_BLOCK) |
									static_cast<PxU32>(COLLISIONGROUP::PLAYER);

	// Collider 추가.
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_BoxCollider"),
		TEXT("Com_Collider"), reinterpret_cast<CComponent**>(&m_pColliderCom2D), &eBoxColliderDesc)))
		return E_FAIL;

	CPhysics::tagPhysicsDesc physicsDesc{};
	physicsDesc.pTransform = m_pBodyTransform;
	physicsDesc.pCollider = m_pCollider;
	physicsDesc.pCollider2D = m_pColliderCom2D;
	physicsDesc.useGravity = true;


	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Physics"),
		TEXT("Com_Physics"), reinterpret_cast<CComponent**>(&m_pPhysics), &physicsDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CModularCreature::Create_Animation(const wstring name, CAnimation::tagAnimationDesc options)
{
	if (!m_pAnimator)
		return E_FAIL;

	if (m_pAnimator->Has_Animation(name))
		return E_FAIL;

	CAnimation* animation = CAnimation::Create();

	options.vOffset = m_vOffset;

	if (FAILED(animation->InitAnimation(name, this, options)))
	{
		Safe_Release(animation);
		return E_FAIL;
	}

	m_pAnimator->Add_Animation(name, animation);

	return S_OK;
}

HRESULT CModularCreature::Create_Animator(CAnimator2D::ANIMATORDESC animatorDesc)
{
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Animator2D"),
		L"Com_Animaotr2D", reinterpret_cast<CComponent**>(&m_pAnimator), reinterpret_cast<void*>(&animatorDesc))))
		return E_FAIL;

	return S_OK;
}

void CModularCreature::Change_TextureIndex(const _uint part, const _uint index)
{
	m_Modules[part]->Change_SpriteIndex(index);
}
