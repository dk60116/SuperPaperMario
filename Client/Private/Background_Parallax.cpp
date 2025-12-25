#include "Background_Parallax.h"
#include "GameInstance.h"
#include <cmath>

CBackground_Parallax::CBackground_Parallax(LPDIRECT3DDEVICE9 pGraphic_Device)
	:Engine::CGameObject{ pGraphic_Device }
{
}

CBackground_Parallax::CBackground_Parallax(const CBackground_Parallax& Prototype)
	: Engine::CGameObject(Prototype)
{
}

HRESULT CBackground_Parallax::Initialize(void* pArg)
{
	if (FAILED(Ready_Components(pArg)))
		return E_FAIL;
	return S_OK;
}

HRESULT CBackground_Parallax::Initialize_Prototype()
{
	return S_OK;
}

void CBackground_Parallax::Priority_Update(_float fTimeDelta)
{

}

void CBackground_Parallax::Update(_float fTimeDelta)
{
	_float4x4		ViewMatrix;

	m_pGraphic_Device->GetTransform(D3DTS_VIEW, &ViewMatrix);

	D3DXMatrixInverse(&ViewMatrix, nullptr, &ViewMatrix);

	base_pos = fmod(ViewMatrix.m[3][0] * m_fParallax_factor, m_fScale);
	// _float3 backgound_pos = { base_pos,2, 0 };
	// m_pTransformCom->Set_State(STATE::POSITION, backgound_pos);

}

void CBackground_Parallax::Late_Update(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_BACKGROUND, this);
}

HRESULT CBackground_Parallax::Render()
{

	_float4x4			OldViewMatrix, OldProjMatrix;

	m_pGraphic_Device->GetTransform(D3DTS_VIEW, &OldViewMatrix);
	m_pGraphic_Device->GetTransform(D3DTS_PROJECTION, &OldProjMatrix);

	m_pGraphic_Device->SetTransform(D3DTS_VIEW, &m_ViewMatrix);
	m_pGraphic_Device->SetTransform(D3DTS_PROJECTION, &m_ProjMatrix);

	m_pGraphic_Device->SetRenderState(D3DRS_ZENABLE, FALSE);
	m_pGraphic_Device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);

	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHAREF, 205);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
	for (int i = -5; i < 6; i++)
	{
		_float3 backgound_pos = { base_pos + i * m_fScale,m_fHeight_offset, 0 };
		m_pTransformCom->Set_State(STATE::POSITION, backgound_pos);
		m_pTransformCom->Bind_Matrix();

		if (FAILED(m_pTextureCom->Bind_Texture(m_iTextureId)))
			return E_FAIL;

		/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩한다. */
		m_pVIBufferCom->Bind_Buffers();


		m_pVIBufferCom->Render();

	}

	m_pGraphic_Device->SetRenderState(D3DRS_ZENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);

	m_pGraphic_Device->SetTransform(D3DTS_VIEW, &OldViewMatrix);
	m_pGraphic_Device->SetTransform(D3DTS_PROJECTION, &OldProjMatrix);

	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);


	return S_OK;
}

HRESULT CBackground_Parallax::Ready_Components(void* pArg)
{
	ParallaxBackgroundDesc* pParallaxDesc = reinterpret_cast<ParallaxBackgroundDesc*>(pArg);

	if (pParallaxDesc == nullptr)
		return E_FAIL;
	m_fScale = pParallaxDesc->fScale;
	m_fHeight_offset = pParallaxDesc->fHeight_offset;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), reinterpret_cast<CComponent**>(&m_pVIBufferCom))))
		return E_FAIL;

	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(ENUM_CLASS(pParallaxDesc->eLevel), TEXT("Prototype_Component_Texture_BackGround"),
		TEXT("Com_Texture"), reinterpret_cast<CComponent**>(&m_pTextureCom))))
		return E_FAIL;


	/* For.Com_Transform */
	CTransform::TRANSFORM_DESC		TransformDesc{};
	TransformDesc.fSpeedPerSec = 5.f;
	TransformDesc.fRotationPerSec = D3DXToRadian(90.0f);

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Transform"),
		TEXT("Com_Transform"), reinterpret_cast<CComponent**>(&m_pTransformCom), &TransformDesc)))
		return E_FAIL;
	//if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Transform"),
	//	TEXT("Com_Transform1"), reinterpret_cast<CComponent**>(&m_pTransformCom1), &TransformDesc)))
	//	return E_FAIL;
	//if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Transform"),
	//	TEXT("Com_Transform2"), reinterpret_cast<CComponent**>(&m_pTransformCom2), &TransformDesc)))
	//	return E_FAIL;


	m_pTransformCom->Scaling(m_fScale, m_fScale, 1.f);

	D3DXMatrixIdentity(&m_ViewMatrix);
	D3DXMatrixOrthoLH(&m_ProjMatrix, g_iWinSizeX / 80, g_iWinSizeY / 80, 0.f, 1.f);

	m_fParallax_factor = pParallaxDesc->parallaxFactor;
	m_iTextureId = pParallaxDesc->textureId;

	return S_OK;
}

CBackground_Parallax* CBackground_Parallax::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CBackground_Parallax* pInstance = new CBackground_Parallax(pGraphic_Device);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Created : CBackGround"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CBackground_Parallax::Clone(void* pArg)
{
	CBackground_Parallax* pInstance = new CBackground_Parallax(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CBackground_Parallax"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CBackground_Parallax::Free()
{
	__super::Free();

	Safe_Release(m_pTransformCom);
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTextureCom);
	//Safe_Release(m_pTransformCom1);
	//Safe_Release(m_pTransformCom2);
}
