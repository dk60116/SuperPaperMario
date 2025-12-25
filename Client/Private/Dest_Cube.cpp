#include "Dest_Cube.h"
#include "VIBuffer_Cube.h"
#include "Transform.h"
#include "Texture.h"
#include "GameInstance.h"

bool  CDest_Cube::delta_check = false;
float CDest_Cube::m_fFrame = 0.f;

CDest_Cube::CDest_Cube(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CTrigger(pGraphic_Device)
{
}

CDest_Cube::CDest_Cube(const CDest_Cube& Prototype)
	: CTrigger(Prototype)
{
}

HRESULT CDest_Cube::Initialize(void* pArg)
{
	m_eObjectType = OBJECTTYPE::OBJECT_MAP;
	if (FAILED(Ready_Components(pArg)))
		return E_FAIL;

	STATIC_TILE_DESC* pStaticTileDesc = static_cast<STATIC_TILE_DESC*>(pArg);

	m_pTransformCom->Set_State(STATE::POSITION, pStaticTileDesc->vPos);
	m_pTransformCom->Set_State(STATE::ANGLE, pStaticTileDesc->vRotate);
	m_pTransformCom->Scaling(pStaticTileDesc->vScale.x, pStaticTileDesc->vScale.y, pStaticTileDesc->vScale.z);

	PxTransform transform(PxVec3(pStaticTileDesc->vPos.x, pStaticTileDesc->vPos.y, pStaticTileDesc->vPos.z));
	PxBoxGeometry geometry(pStaticTileDesc->vScale.x * 0.5f, pStaticTileDesc->vScale.y * 0.5f, pStaticTileDesc->vScale.z * 0.5f);
	m_pActor = m_pGameInstance->Create_triggerActor(&transform,
		&geometry,
		PxActorTypeFlag::eRIGID_STATIC,
		nullptr,
		this);

	m_pGameInstance->Add_ActorToScene(m_pActor);

	return S_OK;
}

HRESULT CDest_Cube::Initialize_Prototype()
{
	return S_OK;
}

void CDest_Cube::Priority_Update(_float fTimeDelta)
{
}

void CDest_Cube::Update(_float fTimeDelta)
{
	if (delta_check)
		return;
	delta_check = true;
	m_fFrame += 30.f * fTimeDelta;
	if (m_fFrame >= 31.f)
		m_fFrame = 0.f;
}

void CDest_Cube::Late_Update(_float fTimeDelta)
{
	if (delta_check)
		delta_check = false;
	_float4x4 m_ViewMatrix;
	m_pGraphic_Device->GetTransform(D3DTS_VIEW, &m_ViewMatrix);
	D3DXMatrixInverse(&m_ViewMatrix, nullptr, &m_ViewMatrix);
	if (fabs(m_pTransformCom->Get_State(STATE::POSITION).x - m_ViewMatrix._41) < 50.f)
		m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_NONBLEND, this);
	// m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_NONBLEND, this);
}

HRESULT CDest_Cube::Render()
{
	m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
	// 정점에 월드 Matrix 적용.
	m_pTransformCom->Bind_Matrix();

	if (FAILED(m_pTextureCom->Bind_Texture(static_cast<_uint>(m_fFrame))))
		return E_FAIL;

	/* 그리기위해 이용할 자원과 설정들을 장치에 바인딩합니다. */
	m_pVIBufferCom->Bind_Buffers();
	m_pVIBufferCom->Render();
	// m_pGraphic_Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);

	return S_OK;
}

void CDest_Cube::Compute_CamDistance()
{
	__super::Compute_CamDistance(m_pTransformCom);
}

const int& CDest_Cube::Get_Index() const
{
	return m_iIndex;
}

const CTransform* CDest_Cube::Get_Transform() const
{
	return m_pTransformCom;
}

HRESULT CDest_Cube::Ready_Components(void* pArg)
{
	/* For.Com_VIBuffer_Rect */
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_VIBuffer_Cube")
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


	// Map Edit 로더에서만 가져올 것이 아니라서 변수 받아서 써야 함 // 이거 STATIC으로 바꿀거임 
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Texture_SandCube")
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;

	return S_OK;
}

CDest_Cube* CDest_Cube::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CDest_Cube* pInstance = new CDest_Cube(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CDest_Cube"));
	}
	return pInstance;
}

CGameObject* CDest_Cube::Clone(void* pArg)
{
	CDest_Cube* pInstance = new CDest_Cube(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CDest_Cube"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

void CDest_Cube::Free()
{
	__super::Free();
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTextureCom);
	m_pGameInstance->Remove_ActorFromScene(m_pActor);
	if (m_pActor)
		m_pActor->release();
}
