#include "FadeInOutUI.h"

CFadeInOutUI::CFadeInOutUI(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CUIObject{ pGraphic_Device }
{
}

CFadeInOutUI::CFadeInOutUI(const CFadeInOutUI& Prototype)
	: CUIObject(Prototype)
{
}

HRESULT CFadeInOutUI::Initialize(void* pArg)
{
	if (FAILED(Ready_Components()))
		return E_FAIL;
	if (FAILED(Initialize_Components()))
		return E_FAIL;

	m_fSizeX = 1290.f;
	m_fSizeY = 730.f;
	// Size 기준 중점 에 위치하기.
	m_fX = m_fSizeX * 0.5f;
	m_fY = m_fSizeY * 0.5f;
	FADE_DESC* pFadeDesc = static_cast<FADE_DESC*>(pArg);
	m_iLevel = ENUM_CLASS(pFadeDesc->eLevel);


	__super::Initialize(pArg);

	m_pGameInstance->Subscribe(m_iLevel, TEXT("Set_Dark"), this, [this](void*) {
		this->Set_Dark();
		});
	m_pGameInstance->Subscribe(m_iLevel, TEXT("Set_Light"), this, [this](void*) {
		this->Set_Light();
		});
	return S_OK;
}

HRESULT CFadeInOutUI::Initialize_Prototype()
{
	return S_OK;
}

void CFadeInOutUI::Priority_Update(_float fTimeDelta)
{
}

void CFadeInOutUI::Update(_float fTimeDelta)
{
	if (m_fFadeAlpha < m_fTargetAlpha)
	{
		m_fFadeAlpha += fTimeDelta * 1.f; // 페이드 인 속도 조절
		if (m_fFadeAlpha > m_fTargetAlpha)
			m_fFadeAlpha = m_fTargetAlpha; // 목표 알파 값에 도달하면 멈춤
	}
	else if (m_fFadeAlpha > m_fTargetAlpha)
	{
		m_fFadeAlpha -= fTimeDelta * 1.f; // 페이드 아웃 속도 조절
		if (m_fFadeAlpha < m_fTargetAlpha)
			m_fFadeAlpha = m_fTargetAlpha; // 목표 알파 값에 도달하면 멈춤
	}


	m_pVIBufferCom->Set_FadeAlpha(m_fFadeAlpha);
	m_pVIBufferCom->Update_VertexColor();
}

void CFadeInOutUI::Late_Update(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_FADE, this);
}

HRESULT CFadeInOutUI::Render()
{
	// m_pGraphic_Device->SetRenderState(D3DRS_LIGHTING, FALSE); // 조명 끄기

	// 텍스처 + 정점 알파 연산 명확히 설정
	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);

	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
	m_pGraphic_Device->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);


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

void CFadeInOutUI::Set_Dark()
{
	m_fTargetAlpha = 1.f; // 목표 알파 값은 완전히 투명하게 설정
}

void CFadeInOutUI::Set_Light()
{
	m_fTargetAlpha = 0.f; // 현재 알파 값을 초기화하여 페이드 인 효과를 시작
}

HRESULT CFadeInOutUI::Ready_Components()
{
	/* For.Com_VIBuffer_Rect */
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_VIBuffer_Fade")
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

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Texture_Fade")
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;

	return S_OK;
}

HRESULT CFadeInOutUI::Initialize_Components()
{
	return S_OK;
}

CFadeInOutUI* CFadeInOutUI::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CFadeInOutUI* pInstance = new CFadeInOutUI(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CFadeInOutUI"));
	}
	return pInstance;
}

CGameObject* CFadeInOutUI::Clone(void* pArg)
{
	CFadeInOutUI* pInstance = new CFadeInOutUI(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CPlayerHPUI"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CFadeInOutUI::Free()
{
	__super::Free();
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pTextureCom);

}
