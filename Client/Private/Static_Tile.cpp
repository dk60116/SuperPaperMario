#include "Static_Tile.h"

CStatic_Tile::CStatic_Tile(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CGameObject(pGraphic_Device)
{
}

CStatic_Tile::CStatic_Tile(const CStatic_Tile& Prototype)
	: CGameObject(Prototype)
{
}

HRESULT CStatic_Tile::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CStatic_Tile::Initialize(void* pArg)
{

	if (FAILED(Ready_Components()))
		return E_FAIL;

	STATIC_TILE_DESC* pStaticTileDesc = static_cast<STATIC_TILE_DESC*>(pArg);

	m_pGraphic_Device->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
	m_pGraphic_Device->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

	m_pTransformCom->Set_State(STATE::POSITION, pStaticTileDesc->vPos);
	m_pTransformCom->Set_State(STATE::ANGLE, pStaticTileDesc->vRotate);
	m_pTransformCom->Scaling(pStaticTileDesc->vScale.x, pStaticTileDesc->vScale.y, pStaticTileDesc->vScale.z);

	m_iIndex = pStaticTileDesc->iIndex;

	return S_OK;
}

void CStatic_Tile::Priority_Update(_float fTimeDelta)
{
}

void CStatic_Tile::Update(_float fTimeDelta)
{

}

void CStatic_Tile::Late_Update(_float fTimeDelta)
{
	_float4x4 m_ViewMatrix;
	m_pGraphic_Device->GetTransform(D3DTS_VIEW, &m_ViewMatrix);
	// 역행렬
	D3DXMatrixInverse(&m_ViewMatrix, nullptr, &m_ViewMatrix);
	if (fabs(m_pTransformCom->Get_State(STATE::POSITION).x - m_ViewMatrix._41) < 50.f)
		m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_NONBLEND, this);
}

HRESULT CStatic_Tile::Render()
{
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	m_pTransformCom->Bind_Matrix();


	if (FAILED(m_pTextureCom->Bind_Texture(m_iIndex)))
		return E_FAIL;

	m_pVIBufferCom->Bind_Buffers();
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);


	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHAREF, 128);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);

	m_pVIBufferCom->Render();
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	m_pGraphic_Device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
	return S_OK;
}

const int& CStatic_Tile::Get_Index() const
{
	return m_iIndex;
}

const CTransform* CStatic_Tile::Get_Transform() const
{
	return m_pTransformCom;
}

HRESULT CStatic_Tile::Ready_Components()
{
	/* For.Com_VIBuffer*/
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_VIBuffer_Rect"),
		TEXT("Com_VIBuffer"), reinterpret_cast<CComponent**>(&m_pVIBufferCom))))
		return E_FAIL;

	/* For.Com_Transform */
	CTransform::TRANSFORM_DESC		TransformDesc{};
	TransformDesc.fSpeedPerSec = 5.f;
	TransformDesc.fRotationPerSec = D3DXToRadian(90.0f);

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Transform"),
		TEXT("Com_Transform"), reinterpret_cast<CComponent**>(&m_pTransformCom), &TransformDesc)))
		return E_FAIL;

	// Texture
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Texture_Tile"),
		TEXT("Com_Texture"), reinterpret_cast<CComponent**>(&m_pTextureCom))))
		return E_FAIL;

	return S_OK;
}

CStatic_Tile* CStatic_Tile::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CStatic_Tile* pInstance = new CStatic_Tile(pGraphic_Device);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Created : CStatic_Tile"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

CGameObject* CStatic_Tile::Clone(void* pArg)
{
	CStatic_Tile* pInstance = new CStatic_Tile(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CStatic_Tile"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CStatic_Tile::Free()
{
	__super::Free();

	Safe_Release(m_pTransformCom);
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTextureCom);
}
