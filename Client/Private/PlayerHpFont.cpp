#include "PlayerHPFont.h"


CPlayerHPFont::CPlayerHPFont(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CUIObject{ pGraphic_Device }
{
}

CPlayerHPFont::CPlayerHPFont(const CPlayerHPFont& Prototype)
	: CUIObject(Prototype)
{
}


void CPlayerHPFont::Set_Hp(_uint iHp)
{
	iHp = iHp <= 0 ? 0 : iHp;
	m_iHp = iHp > m_iMaxHp ? m_iMaxHp : iHp;

	wstring strHp = (m_iHp < 10 ? L"0" : L"") + to_wstring(m_iHp);

	// 각 자리별로 m_iNumbers에 저장 (0~9)
	m_iNumbers[0] = strHp[0] - L'0';
	m_iNumbers[1] = strHp[1] - L'0';
}

void CPlayerHPFont::Set_MaxHp(_uint iHp)
{
	iHp = iHp <= 0 ? 0 : iHp;
	m_iMaxHp = iHp;

	wstring strHp = (iHp < 10 ? L"0" : L"") + to_wstring(iHp);

	// 각 자리별로 m_iNumbers에 저장 (0~9)
	m_iNumbers[3] = strHp[0] - L'0';
	m_iNumbers[4] = strHp[1] - L'0';
}

HRESULT CPlayerHPFont::Initialize(void* pArg)
{
	PLAYERHPFONT_DESC* pDesc = static_cast<PLAYERHPFONT_DESC*>(pArg);

	if (FAILED(Ready_Static_Components()))
		return E_FAIL;

	if (FAILED(Ready_Components(pDesc)))
		return E_FAIL;

	m_fSizeX = 50.f;
	m_fSizeY = 50.f;
	// Size 기준 중점 에 위치하기.
	m_fX = m_fSizeX * 0.5f + 80.f;
	m_fY = m_fSizeY * 0.5f + 30.f;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	m_pPlayer = pDesc->pPlayer;
	Safe_AddRef(m_pPlayer);

	m_iHp = pDesc->iHp;
	m_iMaxHp = pDesc->iMaxHp;

	wstring strHp = (m_iHp < 10 ? L"0" : L"") + to_wstring(m_iHp);
	m_iNumbers[0] = strHp[0] - L'0';
	m_iNumbers[1] = strHp[1] - L'0';

	m_iNumbers[2] = 10;

	wstring strMaxHp = (m_iMaxHp < 10 ? L"0" : L"") + to_wstring(m_iMaxHp);
	m_iNumbers[3] = strMaxHp[0] - L'0';
	m_iNumbers[4] = strMaxHp[1] - L'0';

	m_iLevel = ENUM_CLASS(pDesc->eLevel);

	m_pGameInstance->Subscribe(m_iLevel, TEXT("AddHp"), this, [this](void* pData) {
		Set_Hp(m_iHp + *static_cast<_uint*>(pData));
		});

	m_pGameInstance->Subscribe(m_iLevel, TEXT("Damage"), this, [this](void*) {
		Set_Hp(m_iHp - 1);
		});


	return S_OK;
}

HRESULT CPlayerHPFont::Initialize_Prototype()
{
	return S_OK;
}

void CPlayerHPFont::Priority_Update(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_UI, this);
}

void CPlayerHPFont::Update(_float fTimeDelta)
{
}

void CPlayerHPFont::Late_Update(_float fTimeDelta)
{

}

HRESULT CPlayerHPFont::Render()
{
	OnRenderState();

	_float fIntervalX = 35.f;
	_float fOriginX = m_fX;

	for (_uint i = 0; i < 5; i++)
	{
		// 정점에 월드 Matrix 적용.

		/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
		if (FAILED(m_pTextureCom->Bind_Texture(m_iNumbers[i])))
			return E_FAIL;

		m_pVIBufferCom->Bind_Buffers();
		m_fX += fIntervalX;
		__super::Begin(m_pTransformCom);

		m_pTransformCom->Bind_Matrix();
		m_pVIBufferCom->Render();
		__super::End();
	}

	m_fX = fOriginX;

	OffRenderState();

	return S_OK;
}

HRESULT CPlayerHPFont::Ready_Components(PLAYERHPFONT_DESC* pFontDesc)
{


	return S_OK;
}

HRESULT CPlayerHPFont::Ready_Static_Components()
{
	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Texture_NumberFont")
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;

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

void CPlayerHPFont::OnRenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
}

void CPlayerHPFont::OffRenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
}

CPlayerHPFont* CPlayerHPFont::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CPlayerHPFont* pInstance = new CPlayerHPFont(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CPlayerHPFont"));
	}
	return pInstance;
}

CGameObject* CPlayerHPFont::Clone(void* pArg)
{
	CPlayerHPFont* pInstance = new CPlayerHPFont(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CPlayerHPFont"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CPlayerHPFont::Free()
{
	__super::Free();
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTextureCom);
	Safe_Release(m_pPlayer);
}
