#include "Static_Cube.h"
#include "GameInstance.h"


CStatic_Cube::CStatic_Cube(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CBaseCube{ pGraphic_Device }
{
}

CStatic_Cube::CStatic_Cube(const CStatic_Cube& Prototype)
	: CBaseCube(Prototype)
{
}

HRESULT CStatic_Cube::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(nullptr)))
		return E_FAIL;

	CUBE_DESC* pCubeDesc = static_cast<CUBE_DESC*>(pArg);

	if (FAILED(Ready_Components(pCubeDesc)))
		return E_FAIL;

	if (FAILED(Initialize_Components(pCubeDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CStatic_Cube::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;

	return S_OK;
}

void CStatic_Cube::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CStatic_Cube::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CStatic_Cube::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	_float4x4 m_ViewMatrix;
	m_pGraphic_Device->GetTransform(D3DTS_VIEW, &m_ViewMatrix);
	// 역행렬
	D3DXMatrixInverse(&m_ViewMatrix, nullptr, &m_ViewMatrix);
	if (fabs(m_pTransformCom->Get_State(STATE::POSITION).x - m_ViewMatrix._41) < 50.f)
		m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_NONBLEND, this);
}

HRESULT CStatic_Cube::Render()
{
	if (FAILED(__super::Render()))
		return E_FAIL;
	m_pTransformCom->Bind_Matrix();

	if (FAILED(m_pTextureCom->Bind_Texture(m_iIndex)))
		return E_FAIL;

	m_pVIBufferCom->Bind_Buffers();
	m_pVIBufferCom->Render();

	return S_OK;
}

HRESULT CStatic_Cube::Ready_Components(const CUBE_DESC* pArg)
{
	PxVec3 vPos = PxVec3(pArg->vPos.x, pArg->vPos.y, pArg->vPos.z);
	PxVec3 vScale = PxVec3(pArg->vScale.x, pArg->vScale.y, pArg->vScale.z);

	__super::Ready_VIBuffer();
	__super::Ready_Transform();
	__super::Ready_Texture(TEXT("Prototype_Component_Texture_QuestionBlockBase"));
	__super::Ready_Collider(vPos, vScale, PxActorTypeFlag::eRIGID_STATIC, true);

	return S_OK;
}

HRESULT CStatic_Cube::Initialize_Components(const CUBE_DESC* pArg)
{
	m_pTransformCom->Set_State(STATE::POSITION, pArg->vPos);
	m_pTransformCom->Set_State(STATE::ANGLE, pArg->vRotate);
	m_pTransformCom->Scaling(pArg->vScale.x, pArg->vScale.y, pArg->vScale.z);

	m_iIndex = pArg->iIndex;

	return S_OK;
}

CStatic_Cube* CStatic_Cube::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CStatic_Cube* pInstance = new CStatic_Cube(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CStatic_Cube"));
	}
	return pInstance;
}

CGameObject* CStatic_Cube::Clone(void* pArg)
{
	CStatic_Cube* pInstance = new CStatic_Cube(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CStatic_Cube"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CStatic_Cube::Free()
{
	__super::Free();
}
