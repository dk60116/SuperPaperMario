#include "Skill_Ui.h"

CSkill_Ui::CSkill_Ui(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CUIObject{ pGraphic_Device }
{
}

CSkill_Ui::CSkill_Ui(const CSkill_Ui& Prototype)
	: CUIObject(Prototype)
{
}

HRESULT CSkill_Ui::Initialize(void* pArg)
{
	SKILL_DESC* pFadeDesc = static_cast<SKILL_DESC*>(pArg);
	m_iLevel = ENUM_CLASS(pFadeDesc->eLevel);
	m_index = pFadeDesc->index;
	m_fX = pFadeDesc->pos.x;
	m_fY = pFadeDesc->pos.y;
	if (pFadeDesc == nullptr)
		return E_FAIL;
	if (FAILED(Ready_Components()))
		return E_FAIL;
	if (FAILED(Initialize_Components()))
		return E_FAIL;

	// 사이즈
	m_fSizeX = 25.f;
	m_fSizeY = 25.f;
	//// Size 기준 중점 에 위치하기.
	// 위치 

	__super::Initialize(pArg);

	return S_OK;
}

HRESULT CSkill_Ui::Initialize_Prototype()
{
	return S_OK;
}

void CSkill_Ui::Priority_Update(_float fTimeDelta)
{

}

float CSkill_Ui::getSmoothValue(_float fTimeDelta) {
	if (sum_time > duration) return 0.0f; // 바깥은 0
	sum_time += fTimeDelta;
	if (sum_time > duration) sum_time = duration; // 최대값은 duration
	return sinf(((1.f / 6) + (sum_time / duration) * (5.f / 6)) * 3.14159265f);
}
void CSkill_Ui::Update(_float fTimeDelta)
{
	if (sum_time != duration)
	{
		m_fDynamic_SizeX = m_fDynamic_SizeY = 25.f * getSmoothValue(fTimeDelta) * 2;
	}
	m_pVIBufferCom->Set_VertexColor(D3DCOLOR_ARGB(int(m_fFadeAlpha * 255), 255, 255, 255));
}

void CSkill_Ui::Late_Update(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_UI, this);
}

HRESULT CSkill_Ui::Render()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);

	// 뒤에 있는 검은 배경 그리기
	if (FAILED(m_pTextureCom->Bind_Texture(10)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();

	__super::Begin(m_pTransformCom);
	m_pVIBufferCom->Render();
	__super::End();



	// 색있는거 그리기
	if (FAILED(m_pTextureCom->Bind_Texture(m_index)))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();

	m_pTransformCom->Scaling(m_fDynamic_SizeX, m_fDynamic_SizeY, 1.f);
	m_pTransformCom->Set_State(STATE::POSITION,
		_float3(m_fX - m_fWinSizeX * 0.5f
			, -m_fY + m_fWinSizeY * 0.5f
			, 0.f));

	m_pGraphic_Device->GetTransform(D3DTS_VIEW, &m_OldViewMatrix);
	m_pGraphic_Device->GetTransform(D3DTS_PROJECTION, &m_OldProjMatrix);
	m_pTransformCom->Bind_Matrix();

	m_pGraphic_Device->SetTransform(D3DTS_VIEW, &m_ViewMatrix);
	m_pGraphic_Device->SetTransform(D3DTS_PROJECTION, &m_ProjMatrix);
	m_pVIBufferCom->Render();
	__super::End();




	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
	return S_OK;
}

HRESULT CSkill_Ui::Ready_Components()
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
		, TEXT("Prototype_Component_Texture_Skill")
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;

	return S_OK;
}

HRESULT CSkill_Ui::Initialize_Components()
{
	return S_OK;
}

CSkill_Ui* CSkill_Ui::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CSkill_Ui* pInstance = new CSkill_Ui(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CSkill_Ui"));
	}
	return pInstance;
}

CGameObject* CSkill_Ui::Clone(void* pArg)
{
	CSkill_Ui* pInstance = new CSkill_Ui(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CSkill_Bar_Ui"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CSkill_Ui::Free()
{
	__super::Free();
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pTextureCom);
}
