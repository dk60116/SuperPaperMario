#include "Coin.h"

CCoin::CCoin(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CItemObject{ pGraphic_Device }
{
}

CCoin::CCoin(const CMushroom& Prototype)
	: CItemObject(Prototype)
{
}

HRESULT CCoin::Initialize(void* pArg)
{
	if (nullptr == pArg)
		return E_FAIL;

	ITEM_DESC* pDesc = static_cast<ITEM_DESC*>(pArg);

	if (FAILED(Ready_Static_Components()))
		return E_FAIL;

	if (FAILED(Ready_Components(pDesc)))
		return E_FAIL;

	// 시작 위치 지정.
	if (FAILED(__super::Initialize(pDesc)))
		return E_FAIL;


	m_iLevel = pDesc->iLevel;

	m_pGameInstance->Subscribe(pDesc->iLevel, TEXT("ViewChange"), this, [this](void*) {
		this->Rotate();
		});

	return S_OK;
}

HRESULT CCoin::Initialize_Prototype()
{
	m_eCollisionGroup = COLLISIONGROUP::ITEM;
	m_eItemType = CItemObject::ITEMTYPE::ITEM_COIN;
	return S_OK;
}

void CCoin::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CCoin::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);

	if (_prevState != m_IsEnable)
	{
		_prevState = true;
		m_pGameInstance->PlayEffectSound(L"Get_Coin.wav", CHANNELID::SOUND_GET_COIN, 0.2f);

	}
	if (m_IsEvent)
	{

		if (m_bRotated)
			m_pTransformCom->Turn({ 1.f, 0.f, 0.f }, fTimeDelta * 5.f);
		else
			m_pTransformCom->Turn({ 0.f, 1.f, 0.f }, fTimeDelta * 5.f);

		m_fMoveElapsed += fTimeDelta;
		float t = m_fMoveElapsed / m_fMoveDuration;
		if (t >= 1.f)
		{
			t = 1.f;
			m_IsEvent = false;
			m_pGameInstance->Publish(m_iLevel, TEXT("AddCoin"));
			Set_Dead();

			// m_pGameInstance->PlayEffectSound(L"Coin_Block_Sound.wav", CHANNELID::SOUND_GET_COIN, 0.2f);
			Destroy();

		}

		// 직선 이동 + 포물선 상승
		_float3 vLerpPos = Engine::Lerp(m_vStartPos, m_vEndPos, t);
		// jumpHeight 곡선 공식 (Y축만 추가)
		float parabola = 4.f * t * (1.f - t); // t=0,1:0 / t=0.5:1
		vLerpPos.y += m_fJumpHeight * parabola;



		m_pTransformCom->Set_State(STATE::POSITION, vLerpPos);
		if (m_pActor)
			m_pActor->setGlobalPose(PxTransform(ToPxVec3(vLerpPos)), true);
	}
}

void CCoin::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_BLEND, this);
	__super::Compute_CamDistance(m_pTransformCom);
}

HRESULT CCoin::Render()
{
	SetOn_RenderState();
	// 정점에 월드 Matrix 적용.
	m_pTransformCom->Bind_Matrix();

	// 2D View, 3D View 때 회전해서 보여지게 설정.

	if (FAILED(m_pTextureCom->Bind_Texture(0)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();
	m_pVIBufferCom->Render();
	Reset_RenderState();

	return S_OK;
}

void CCoin::Enable_Item()
{
	__super::Enable_Item();
	PxTransform newPose(ToPxVec3(m_vActualPos));
	// Collider는 위에 적용.
	m_pActor->setGlobalPose(newPose, true);
	m_pTransformCom->Set_State(STATE::POSITION, m_vActualPos - _float3{ 0.f, 0.5f, 0.f });
	m_vStartPos = m_pTransformCom->Get_State(STATE::POSITION);
	m_vEndPos = m_vStartPos + _float3{ 0.f, 0.8f, 0.f };
	m_IsEvent = true;
	m_IsMove = true;
}

void CCoin::On_Collision_Enter(CGameObject* pOther)
{

}

void CCoin::On_Collision_Stay(CGameObject* pOther)
{
}

void CCoin::On_Collision_Exit(CGameObject* pOther)
{
}

void CCoin::Destroy()
{
	__super::Destroy();
	m_pGameInstance->UnSubscribe(ENUM_CLASS(LEVEL::LEVEL_MAIN), TEXT("ViewChange"), this);
}

void CCoin::Rotate()
{
	if (m_IsDead) return;
	if (!m_bRotated)
	{
		m_pTransformCom->Set_Rotation(_float3(0.f, 90.f, 0.f));
	}
	else
	{
		m_pTransformCom->Set_Rotation(_float3(0.f, 0.f, 0.f));
	}
}

void CCoin::SetOn_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
}

void CCoin::Reset_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
}

HRESULT CCoin::Ready_Static_Components()
{
	/* For.Com_VIBuffer_Rect */
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_VIBuffer_Rect")
		, TEXT("Com_VIBuffer")
		, reinterpret_cast<CComponent**>(&m_pVIBufferCom)
	)))
		return E_FAIL;

	CTransform::TRANSFORM_DESC transformDESC;
	transformDESC.fSpeedPerSec = 5.f;
	transformDESC.fRotationPerSec = D3DXToRadian(90.0f);

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Transform")
		, TEXT("Com_Transform")
		, reinterpret_cast<CComponent**>(&m_pTransformCom), &transformDESC
	)))
		return E_FAIL;

	return S_OK;
}

HRESULT CCoin::Ready_Components(ITEM_DESC* eMushRoomDesc)
{
	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(eMushRoomDesc->iLevel
		, TEXT("Prototype_Component_Texture_Coin")
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;

	return S_OK;
}

CCoin* CCoin::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CCoin* pInstance = new CCoin(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CCoin"));
	}
	return pInstance;
}

CGameObject* CCoin::Clone(void* pArg)
{
	CCoin* pInstance = new CCoin(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CCoin"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CCoin::Free()
{
	__super::Free();
	Safe_Release(m_pVIBufferCom);
}
