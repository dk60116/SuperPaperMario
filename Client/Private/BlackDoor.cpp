#include "BlackDoor.h"

CBlackDoor::CBlackDoor(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CGameObject{ pGraphic_Device }
{
}

CBlackDoor::CBlackDoor(const CBlackDoor& Prototype)
	: CGameObject(Prototype)
{
}

HRESULT CBlackDoor::Initialize(void* pArg)
{
	if (nullptr == pArg)
		return E_FAIL;

	BLACKDOOR_DESC* pDoorDesc = static_cast<BLACKDOOR_DESC*>(pArg);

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

HRESULT CBlackDoor::Initialize_Prototype()
{
	return S_OK;
}

void CBlackDoor::Priority_Update(_float fTimeDelta)
{
}

void CBlackDoor::Update(_float fTimeDelta)
{
}

void CBlackDoor::Late_Update(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_NONBLEND, this);
	__super::Compute_CamDistance(m_pTransformCom);
}

HRESULT CBlackDoor::Render()
{

	// 정점에 월드 Matrix 적용.
	m_pTransformCom->Bind_Matrix();

	if (FAILED(m_pTextureCom->Bind_Texture(m_iTextureNumber)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();
	SetOn_RenderState();
	m_pVIBufferCom->Render();
	Reset_RenderState();

	return S_OK;
}

void CBlackDoor::SetOn_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
}

void CBlackDoor::Reset_RenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
}

void CBlackDoor::Add_Position(const _float3& vPos)
{
	m_pTransformCom->Add_Position(vPos);
}

HRESULT CBlackDoor::Ready_Static_Components()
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

HRESULT CBlackDoor::Ready_Components(BLACKDOOR_DESC* eDoorDesc)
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

CBlackDoor* CBlackDoor::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CBlackDoor* pInstance = new CBlackDoor(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CBlackDoor"));
	}
	return pInstance;
}

CGameObject* CBlackDoor::Clone(void* pArg)
{
	CBlackDoor* pInstance = new CBlackDoor(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CBlackDoor"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CBlackDoor::Free()
{
	__super::Free();
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTextureCom);
}
