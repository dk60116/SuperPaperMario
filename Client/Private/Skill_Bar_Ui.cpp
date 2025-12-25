#include "Skill_Bar_Ui.h"

CSkill_Bar_Ui::CSkill_Bar_Ui(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CUIObject{ pGraphic_Device }
{
}

CSkill_Bar_Ui::CSkill_Bar_Ui(const CSkill_Bar_Ui& Prototype)
	: CUIObject(Prototype)
{
}

HRESULT CSkill_Bar_Ui::Initialize(void* pArg)
{
	SKILLBAR_DESC* pFadeDesc = static_cast<SKILLBAR_DESC*>(pArg);
	m_iLevel = ENUM_CLASS(pFadeDesc->eLevel);
	m_fX = pFadeDesc->pos.x;
	m_fY = pFadeDesc->pos.y;

	if (pFadeDesc == nullptr)
		return E_FAIL;
	if (FAILED(Ready_Components()))
		return E_FAIL;
	if (FAILED(Initialize_Components()))
		return E_FAIL;

	// 사이즈
	m_fSizeX = 400.f;
	m_fSizeY = 400.f;
	//// Size 기준 중점 에 위치하기.
	// 위치 

	__super::Initialize(pArg);
	return S_OK;
}

HRESULT CSkill_Bar_Ui::Initialize_Prototype()
{
	return S_OK;
}

void CSkill_Bar_Ui::Priority_Update(_float fTimeDelta)
{
}

void CSkill_Bar_Ui::Update(_float fTimeDelta)
{
	m_pVIBufferCom->Set_VertexColor(D3DCOLOR_ARGB(int(m_fFadeAlpha * 255), 255, 255, 255));
}

void CSkill_Bar_Ui::Late_Update(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_UI, this);
}

HRESULT CSkill_Bar_Ui::Render()
{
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

HRESULT CSkill_Bar_Ui::Ready_Components()
{
	/* For.Com_VIBuffer_Rect */
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_VIBuffer_ColorRect")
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

	if (FAILED(__super::Add_Component(m_iLevel
		, TEXT("Prototype_Component_Texture_Skill_bar")
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;
	return S_OK;
}

HRESULT CSkill_Bar_Ui::Initialize_Components()
{
	return S_OK;
}

CSkill_Bar_Ui* CSkill_Bar_Ui::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CSkill_Bar_Ui* pInstance = new CSkill_Bar_Ui(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CSkill_Bar_Ui"));
	}
	return pInstance;
}

CGameObject* CSkill_Bar_Ui::Clone(void* pArg)
{
	CSkill_Bar_Ui* pInstance = new CSkill_Bar_Ui(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CSkill_Bar_Ui"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CSkill_Bar_Ui::Free()
{
	__super::Free();
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pTextureCom);

}
