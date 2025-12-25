#include "Title_StartUI.h"

CTitle_StartUI::CTitle_StartUI(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CUIObject{ pGraphic_Device }
{
}

CTitle_StartUI::CTitle_StartUI(const CTitle_StartUI& Prototype)
	: CUIObject(Prototype)
{
	// Shader는 Ready_Components에서 정의
}

HRESULT CTitle_StartUI::Initialize(void* pArg)
{
	if (FAILED(Ready_Components()))
		return E_FAIL;

	TITLE_UI_DESC* pDesc = static_cast<TITLE_UI_DESC*>(pArg);
	if (FAILED(Initialize_Components(pDesc)))
		return E_FAIL;


	//__super::Initialize(pArg);
	/*
	* ①	NDC 공간 좌상단 근처 좌표를 정함 (ex. -0.9, +0.9, 0.1)
	  ②	ViewProjection 역행렬 구함 (카메라의 View, Projection으로 계산)
	  ③	NDC 좌표에 역행렬 곱해서 정확한 월드 좌표 얻음
	  ④	얻어진 좌표를 UI 객체 Transform으로 설정
	*/

	// 먼저 해야할 것. 직선으로 쫙깔기
	m_pTransformCom->Bind_Matrix();
	m_vNDC = pDesc->vNDC;
	//m_pTransformCom->Set_State(STATE::SCALE, { 2.f, 1.2f, 2.f });
	
	return S_OK;
}

HRESULT CTitle_StartUI::Initialize_Prototype()
{
	return S_OK;
}

void CTitle_StartUI::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
	if (m_IsDead)
		return;

	_float3 vNDC = m_vNDC;
	_float3 vWorld = {};

	_float4x4 matView, matProj, matInvView, matInvProj;
	m_pGraphic_Device->GetTransform(D3DTS_PROJECTION, &matProj);
	m_pGraphic_Device->GetTransform(D3DTS_VIEW, &matView);

	// 역행렬 계산
	D3DXMatrixInverse(&matInvProj, nullptr, &matProj);
	D3DXMatrixInverse(&matInvView, nullptr, &matView);

	// 카메라 위치 추출
	_float3 vCamPos =
	{
		matInvView._41,
		matInvView._42,
		matInvView._43
	};

	// NDC → View → World 변환
	D3DXVec3TransformCoord(&vNDC, &vNDC, &matInvProj);
	D3DXVec3TransformCoord(&vWorld, &vNDC, &matInvView);

	// 위치 설정
	m_pTransformCom->Set_State(STATE::POSITION, vWorld);

	// 거리 기반 스케일 계산
	_float3 vToUI = vWorld - vCamPos;
	const _float fDistance = 4.0f; // or 5.0f

	_float fFovY = D3DXToRadian(90.f);
	_float fViewportH = static_cast<_float>(g_iWinSizeY);
	_float fPixelWorldSize = 2.0f * fDistance * tanf(fFovY * 0.5f) / fViewportH;

	_float fFixedPixelW = g_iWinSizeX / 5.f;
	_float fFixedPixelH = g_iWinSizeY / 5.f;

	_float fScaleX = fFixedPixelW * fPixelWorldSize;
	_float fScaleY = fFixedPixelH * fPixelWorldSize;

	m_pTransformCom->Set_State(STATE::SCALE, { fScaleX, fScaleY, 1.f });
}

void CTitle_StartUI::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
	
	
	if (m_IsDead)
		return;
}

void CTitle_StartUI::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	m_pGameInstance->Add_RenderGroup(RENDERGROUP::RG_BLEND, this);
	__super::Compute_CamDistance(m_pTransformCom);

	if (m_fDeadTime > m_fCurTime)
	{
		m_fCurTime += fTimeDelta;
		_float fProgress = m_fCurTime / m_fDeadTime;
		fProgress = min(fProgress, 1.f);
		m_fAnimationAcc = fProgress;
	}
	else
	{
		m_IsDead = true;
		m_fAnimationAcc = 1.f;
	}
}

HRESULT CTitle_StartUI::Render()
{
	// Transform 정렬.
	
	m_pTransformCom->Bind_Matrix();


	m_pVIBufferCom->Bind_Buffers();
	if (FAILED(m_pTextureCom->Bind_Texture(0)))
		return E_FAIL;

	Set_On_RenderState();
	m_pVIBufferCom->Render();
	Reset_RenderState();


	if (m_pShader)
	{
		CTitleShader::TITLE_SHADER_INFO pDesc = {};

		pDesc.WorldMatrix = *m_pTransformCom->Get_WorldMatrix();
		m_pGraphic_Device->GetTransform(D3DTS_VIEW, &pDesc.ViewMatrix);
		m_pGraphic_Device->GetTransform(D3DTS_PROJECTION, &pDesc.ProjMatrix);

		// 시간 정보
		pDesc.fTimeAcc = m_fAnimationAcc;
		pDesc.fSpread = 1.0f;      // ↗ 방향으로 퍼지는 시간 (전체 1초면, 이 값으로 딜레이 조절)
		pDesc.fDuration = 1.0f;  // 말리는 애니메이션 지속시간


		if (FAILED(m_pTextureCom->Bind_Texture(0)))
			return E_FAIL;

		// 바인딩 및 렌더링
		m_pShader->Bind_Shader(&pDesc);
		m_pVIBufferCom->Bind_Buffers();
		m_pVIBufferCom->Render();
		m_pShader->Reset_Shader();
	}


	return S_OK;
}


void CTitle_StartUI::Set_On_RenderState()
{
}

void CTitle_StartUI::Reset_RenderState()
{

}




HRESULT CTitle_StartUI::Ready_Components()
{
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

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Texture_Fade")
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Title_Shader")
		, TEXT("Com_Shader")
		, reinterpret_cast<CComponent**>(&m_pShader)
	)))
		return E_FAIL;

	return S_OK;
}

HRESULT CTitle_StartUI::Initialize_Components(TITLE_UI_DESC* pDesc)
{
	m_iLevel = ENUM_CLASS(pDesc->eLevel);
	m_fDeadTime = 2.f;

	return S_OK;
}

CTitle_StartUI* CTitle_StartUI::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CTitle_StartUI* pInstance = new CTitle_StartUI(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CTitle_StartUI"));
	}
	return pInstance;
}

CGameObject* CTitle_StartUI::Clone(void* pArg)
{
	CTitle_StartUI* pInstance = new CTitle_StartUI(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CTitle_StartUI"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CTitle_StartUI::Free()
{
	__super::Free();
	Safe_Release(m_pShader);
	Safe_Release(m_pVIBufferCom);
	Safe_Release(m_pTransformCom);
	Safe_Release(m_pTextureCom);

}