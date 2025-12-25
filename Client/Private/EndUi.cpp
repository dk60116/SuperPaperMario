#include "EndUi.h"

CEndUi::CEndUi(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CUIObject{ pGraphic_Device }
{
}

CEndUi::CEndUi(const CEndUi& Prototype)
	: CUIObject(Prototype)
{
}

HRESULT CEndUi::Initialize(void* pArg)
{
	tagEndUiDesc* pLogoUiDesc = reinterpret_cast<tagEndUiDesc*>(pArg);

	if (nullptr == pLogoUiDesc)
		return E_FAIL;

	m_iLevel = ENUM_CLASS(pLogoUiDesc->eLevel);

	if (FAILED(Ready_Components(pLogoUiDesc->strTextureTag)))
		return E_FAIL;
	if (FAILED(Initialize_Components()))
		return E_FAIL;


	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;
	m_fX = pLogoUiDesc->start_pos.x;
	m_fY = pLogoUiDesc->start_pos.y;
	start.x = pLogoUiDesc->start_pos.x;
	start.y = pLogoUiDesc->start_pos.y;
	end.x = pLogoUiDesc->end_pos.x;
	end.y = pLogoUiDesc->end_pos.y;
	m_fSizeX = pLogoUiDesc->size.x;
	m_fSizeY = pLogoUiDesc->size.y;
	flightTime = pLogoUiDesc->flight_time;


	vx = (end.x - start.x) / flightTime;
	vy = (end.y - start.y - 0.5f * gravity * flightTime * flightTime) / flightTime;
	return S_OK;
}

HRESULT CEndUi::Initialize_Prototype()
{
	return S_OK;
}

void CEndUi::Priority_Update(_float fTimeDelta)
{
}

void CEndUi::Update(_float fTimeDelta)
{
	if (isDone)
		return;

	time += fTimeDelta;
	if (time >= flightTime) {
		pos = end;
		isDone = true;
		return;
	}

	float x = start.x + vx * time;
	float y = start.y + vy * time + 0.5f * gravity * time * time;

	m_fX = x;
	m_fY = y;
}

void CEndUi::Late_Update(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_TITLE, this);
}

HRESULT CEndUi::Render()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);

	m_pTransformCom->Bind_Matrix();

	if (FAILED(m_pTextureCom->Bind_Texture(0)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();

	__super::Begin(m_pTransformCom);
	m_pVIBufferCom->Render();
	__super::End();

	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);

	return S_OK;
}

HRESULT CEndUi::Ready_Components(_wstring _textureTage)
{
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

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_MAIN3)
		, _textureTage
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;

	return S_OK;
}

HRESULT CEndUi::Initialize_Components()
{
	m_fSizeX = 400.f;
	m_fSizeY = 400.f;
	// Size 기준 중점 에 위치하기.
	m_fX = 1000;
	m_fY = m_fSizeY * 0.5f;
	return S_OK;
}

CEndUi* CEndUi::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CEndUi* pInstance = new CEndUi(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CEndUi"));
	}
	return pInstance;
}

CGameObject* CEndUi::Clone(void* pArg)
{
	CEndUi* pInstance = new CEndUi(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CEndUi"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CEndUi::Free()
{
	__super::Free();
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pTextureCom);
}
