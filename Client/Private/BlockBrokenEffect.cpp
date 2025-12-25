#include "BlockBrokenEffect.h"
#include "GameInstance.h"

CBlockBrokenEffect::CBlockBrokenEffect(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CEffectObject{ pGraphic_Device }
{
}

CBlockBrokenEffect::CBlockBrokenEffect(const CBlockBrokenEffect& Prototype)
	: CEffectObject{ Prototype.m_pGraphic_Device }
{
}

HRESULT CBlockBrokenEffect::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	return S_OK;
}

HRESULT CBlockBrokenEffect::Initialize(void* pArg)
{
	BLOCK_INFO* pDesc = static_cast<BLOCK_INFO*>(pArg);

	if (FAILED(__super::Initialize(pDesc)))
		return E_FAIL;

	if (FAILED(Ready_Components(pDesc)))
		return E_FAIL;

	m_pTransformCom->Set_State(STATE::POSITION, pDesc->vPos);
	m_pTransformCom->Set_State(STATE::SCALE, pDesc->vScale);

	m_fLifeTime = 0.f;
	m_fDeadTime = 3.f;


	return S_OK;
}

void CBlockBrokenEffect::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CBlockBrokenEffect::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
	if(m_bEffectStart)
	{
		if (m_fLifeTime >= 0.f)
		{
			m_fLifeTime -= fTimeDelta;
			m_vVelocity.y += m_fGravity * fTimeDelta;
			m_vVelocity *= 0.98f; // 공기 저항

			_float3 vPos = m_pTransformCom->Get_State(STATE::POSITION);
			vPos += m_vVelocity * fTimeDelta;
			m_pTransformCom->Set_State(STATE::POSITION, vPos);
		}
		else
			m_IsDead = true;
	}
}


void CBlockBrokenEffect::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);

}

HRESULT CBlockBrokenEffect::Render()
{
	m_pTransformCom->Bind_Matrix();

	if (FAILED(m_pTextureCom->Bind_Texture(m_iTextureIdx)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();

	SetUp_RenderState();
	m_pVIBufferCom->Render();
	ReSet_RenderState();

	return S_OK;
}

void CBlockBrokenEffect::Reset_Effects(const _float3 vPos)
{
	__super::Reset_Effects(vPos);
	m_bEffectStart = true;
	m_vVelocity.x = m_pGameInstance->Rand(-2.0f, 2.0f);   // 좌우 튕김
	m_vVelocity.y = m_pGameInstance->Rand(3.0f, 5.5f);    // 강하게 위로 튕김
	m_vVelocity.z = m_pGameInstance->Rand(-2.0f, 2.0f);   // 앞뒤 튕김

	_float3 m_vInitialRotation = {};  // 초기 회전 값
	m_vInitialRotation.z = m_pGameInstance->Rand(0.f, 360.f);
	m_pTransformCom->Set_Rotation(m_vInitialRotation);

	m_fLifeTime = 3.f;
}

void CBlockBrokenEffect::Rotate()
{
	if (!m_bRotated)
	{
		m_pTransformCom->Set_Rotation(_float3(0.f, 90.f, 0.f));
	}
	else
	{
		m_pTransformCom->Set_Rotation(_float3(0.f, 0.f, 0.f));
	}
}


HRESULT CBlockBrokenEffect::Ready_Components(BLOCK_INFO* pDesc)
{
	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Texture_BrokenBlock_Effect")
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;

	return S_OK;
}

CBlockBrokenEffect* CBlockBrokenEffect::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CBlockBrokenEffect* pInstance = new CBlockBrokenEffect(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Create : CBlockBrokenEffect"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

CGameObject* CBlockBrokenEffect::Clone(void* pArg)
{
	CBlockBrokenEffect* pInstance = new CBlockBrokenEffect(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CBlockBrokenEffect"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

void CBlockBrokenEffect::Free()
{
	__super::Free();
}
