#include "PlayerScoreFont.h"


CPlayerScoreFont::CPlayerScoreFont(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CUIObject{ pGraphic_Device }
{
}

CPlayerScoreFont::CPlayerScoreFont(const CPlayerScoreFont& Prototype)
	: CUIObject(Prototype)
{
}


void CPlayerScoreFont::Set_Score(_uint iScore)
{
	iScore = iScore > 9999999 ? 9999999 : iScore;
	m_iScore = iScore;

	_wstring zero = L"0";
	_wstring strHp{};

	_uint iNumDigit = 6;
	_uint iZeroCnt = 6; // 앞에 붙일 zero

	for (_uint i = 0; i < iNumDigit; i++)
	{
		iScore /= 10;
		if (iScore > 0)
			iZeroCnt--;
		else
			break;

	}

	for (_uint i = 0; i < iZeroCnt; i++)
		strHp += zero;
	strHp += to_wstring(m_iScore);

	for (_uint i = 0; i < iNumDigit + 1; i++)
	{
		m_iNumbers[i] = strHp[i] - '0';
	}
}

HRESULT CPlayerScoreFont::Initialize(void* pArg)
{
	PLAYERSCOREFONT_DESC* pDesc = static_cast<PLAYERSCOREFONT_DESC*>(pArg);

	if (FAILED(Ready_Static_Components()))
		return E_FAIL;

	if (FAILED(Ready_Components(pDesc)))
		return E_FAIL;

	m_fSizeX = 50.f;
	m_fSizeY = 50.f;
	// Size 기준 중점 에 위치하기.
	m_fX = m_fSizeX * 0.5f + 520.f;
	m_fY = m_fSizeY * 0.5f + 30.f;

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	m_iScore = pDesc->iScore;
	Set_Score(m_iScore);

	/*m_pPlayer = pDesc->pPlayer;
	Safe_AddRef(m_pPlayer);*/

	m_iLevel = ENUM_CLASS(pDesc->eLevel);


	m_pGameInstance->Subscribe(m_iLevel, TEXT("AddScore"), this, [this](void* pData) {
		m_iScore += *static_cast<_uint*>(pData);
		Set_Score(m_iScore);
		});

	return S_OK;
}

HRESULT CPlayerScoreFont::Initialize_Prototype()
{
	return S_OK;
}

void CPlayerScoreFont::Priority_Update(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_UI, this);
}

void CPlayerScoreFont::Update(_float fTimeDelta)
{
}

void CPlayerScoreFont::Late_Update(_float fTimeDelta)
{
}

HRESULT CPlayerScoreFont::Render()
{
	OnRenderState();

	_float fIntervalX = 35.f;
	_float fOriginX = m_fX;


	for (_uint i = 0; i < 7; i++)
	{
		/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
		m_pVIBufferCom->Bind_Buffers();

		if (FAILED(m_pTextureCom->Bind_Texture(m_iNumbers[i])))
			return E_FAIL;

		m_fX += fIntervalX;
		__super::Begin(m_pTransformCom);
		m_pVIBufferCom->Render();
		__super::End();
	}

	m_fX = fOriginX;

	OffRenderState();

	return S_OK;
}

HRESULT CPlayerScoreFont::Ready_Components(PLAYERSCOREFONT_DESC* pFontDesc)
{


	return S_OK;
}

HRESULT CPlayerScoreFont::Ready_Static_Components()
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

void CPlayerScoreFont::OnRenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
	m_pGraphic_Device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
}

void CPlayerScoreFont::OffRenderState()
{
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
}

CPlayerScoreFont* CPlayerScoreFont::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CPlayerScoreFont* pInstance = new CPlayerScoreFont(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CPlayerScoreFont"));
	}
	return pInstance;
}

CGameObject* CPlayerScoreFont::Clone(void* pArg)
{
	CPlayerScoreFont* pInstance = new CPlayerScoreFont(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CPlayerScoreFont"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CPlayerScoreFont::Free()
{
	__super::Free();
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTextureCom);
	//Safe_Release(m_pPlayer);
}
