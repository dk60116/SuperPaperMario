#include "RightDoor.h"


CRightDoor::CRightDoor(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CGameObject{ pGraphic_Device }
{
}

CRightDoor::CRightDoor(const CRightDoor& Prototype)
	: CGameObject(Prototype)
{
}

HRESULT CRightDoor::Initialize(void* pArg)
{
	if (nullptr == pArg)
		return E_FAIL;

	RIGHTDOOR_DESC* pDoorDesc = static_cast<RIGHTDOOR_DESC*>(pArg);

	if (FAILED(Ready_Static_Components()))
		return E_FAIL;

	if (FAILED(Ready_Components(pDoorDesc)))
		return E_FAIL;

	m_iTextureNumber = pDoorDesc->iTextureNumber;

	// 시작 위치 지정.
	m_pTransformCom->Bind_Matrix();
	m_pTransformCom->Set_State(STATE::POSITION, pDoorDesc->vStartPos);
	m_pTransformCom->Set_Scale(_float3{ 2.f, 2.f, 2.f });
	m_pTransformCom->Add_Position(_float3(0.f, 0.f, 1.f + 0.0002f));

	return S_OK;
}

HRESULT CRightDoor::Initialize_Prototype()
{
	return S_OK;
}

void CRightDoor::Priority_Update(_float fTimeDelta)
{
}

void CRightDoor::Update(_float fTimeDelta)
{
}

void CRightDoor::Late_Update(_float fTimeDelta)
{
	if (m_bLateRender)
		m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_REALLATEBLEND, this);
	else
		m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_BLEND, this);
	__super::Compute_CamDistance(m_pTransformCom);
}

HRESULT CRightDoor::Render()
{
	if (m_bLateRender)
	{
		m_pGraphic_Device->SetRenderState(D3DRS_ZENABLE, FALSE);      // Z 테스트 안 함
		m_pGraphic_Device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE); // Z 기록도 안 함
	}

	// 정점에 월드 Matrix 적용.
	m_pTransformCom->Bind_Matrix();

	if (FAILED(m_pTextureCom->Bind_Texture(m_iTextureNumber)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();
	SetOn_RenderState();
	m_pVIBufferCom->Render();
	Reset_RenderState();

	if (m_bLateRender)
	{
		m_pGraphic_Device->SetRenderState(D3DRS_ZENABLE, TRUE);       // Z 테스트 함
		m_pGraphic_Device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);  // Z 기록도 함
	}
	return S_OK;
}

void CRightDoor::On_CollisionEnter(CCollider* pMyCollider, CCollider* pOtherCollider, const _float3& vPushVector)
{

}

void CRightDoor::Open_Door()
{
	_float fTimeDelta = m_pGameInstance->Get_TimeDelta(TEXT("Timer_60"));

	m_pTransformCom->Bind_Timer(fTimeDelta);
	m_pTransformCom->Do_Turn_World(_float3(0.f, -145.f, 0.f), 0.5f);
	// m_fCurTime = m_fOpenTime;
	// m_fBindTime = fTimeDelta;
}

void CRightDoor::Close_Door()
{
	_float fTimeDelta = m_pGameInstance->Get_TimeDelta(TEXT("Timer_60"));

	m_pTransformCom->Bind_Timer(fTimeDelta);
	m_pTransformCom->Do_Turn_World(_float3(0.f, 0.f, 0.f), 0.5f);
}

void CRightDoor::SetOn_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);

	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
}

void CRightDoor::Reset_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
}

void CRightDoor::Add_Position(const _float3& vPos)
{
	m_pTransformCom->Add_Position(vPos);
}

void CRightDoor::Render_Mode_Change()
{
	m_bLateRender = !m_bLateRender;
}

bool CRightDoor::IsNotTurning()
{
	return m_pTransformCom->IsNotTurning();
}

bool CRightDoor::IsLateRender()
{
	return m_bLateRender;
}

HRESULT CRightDoor::Ready_Static_Components()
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

HRESULT CRightDoor::Ready_Components(RIGHTDOOR_DESC* eDoorDesc)
{

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(ENUM_CLASS(eDoorDesc->eLevel)
		, TEXT("Prototype_Component_Texture_Door")
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;
	return S_OK;
}

CRightDoor* CRightDoor::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CRightDoor* pInstance = new CRightDoor(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CRightDoor"));
	}
	return pInstance;
}

CGameObject* CRightDoor::Clone(void* pArg)
{
	CRightDoor* pInstance = new CRightDoor(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CRightDoor"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CRightDoor::Free()
{
	__super::Free();
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTextureCom);
}
