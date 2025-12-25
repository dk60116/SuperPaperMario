#include "Effect_Point.h"

CEffect_Point::CEffect_Point(LPDIRECT3DDEVICE9 pGraphic_Device)
	:CEffectObject(pGraphic_Device)
{
}

CEffect_Point::CEffect_Point(const CEffect_Point& Prototype)
	:CEffectObject(Prototype)
	, m_vTargetProjPos(Prototype.m_vTargetProjPos)
	, m_eLevel(Prototype.m_eLevel)
{
}

HRESULT CEffect_Point::Initialize_Prototype()
{
	if (FAILED(__super::Initialize_Prototype()))
		return E_FAIL;
	m_pGameInstance->Subscribe(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Change_Level"), this, [this](void* pData) {
		m_eLevel = *reinterpret_cast<LEVEL*>(pData);
		});
	return S_OK;
}

HRESULT CEffect_Point::Initialize(void* pArg)
{
	STAR_INFO* pDesc = static_cast<STAR_INFO*>(pArg);

	if (FAILED(__super::Initialize(pDesc)))
		return E_FAIL;
	m_pGameInstance->Subscribe(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Change_Level"), this, [this](void* pData) {
		m_eLevel = *reinterpret_cast<LEVEL*>(pData);
		});

	if (FAILED(Ready_Components(pArg)))
		return E_FAIL;

	m_fDeadTime = 5.2f;

	return S_OK;
}

void CEffect_Point::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
	m_fTimeDelta = fTimeDelta;
	m_fTotalTimeDelta += fTimeDelta;
	if (m_fTotalTimeDelta > 0.2f && !m_SecondFontOn)
	{
		m_SecondFontOn = true;
	}

	if (m_fTotalTimeDelta > 0.4f && !m_ThirdFontOn)
	{
		m_ThirdFontOn = true;
	}

	if (m_SecondFontOn && !m_SecondSet)
	{
		_float fSize = 0.5f;
		_float3 Scale = _float3(fSize, fSize, fSize);

		m_pTransformCom2->Do_Scale(Scale, m_fGenerateTime);
		m_pTransformCom2->Do_Move_World(m_vTargetPos[1], m_fGenerateTime);
		m_SecondSet = true;
	}

	if (m_ThirdFontOn && !m_ThirdSet)
	{
		_float fSize = 0.5f;
		_float3 Scale = _float3(fSize, fSize, fSize);

		m_pTransformCom3->Do_Scale(Scale, m_fGenerateTime);
		m_pTransformCom3->Do_Move_World(m_vTargetPos[2], m_fGenerateTime);
		m_ThirdSet = true;
	}
	m_fRadian += D3DXToRadian(180.f) * fTimeDelta;
	if (m_fRadian > D3DXToRadian(360.f))
		m_fRadian -= D3DXToRadian(360.f);

	//윈도우 좌표 상의 
	_float4x4 ProjMat{};
	m_pGraphic_Device->GetTransform(D3DTS_PROJECTION, &ProjMat);

	_float3 TempPos = _float3(0.f, 1.f, 0.1f);
	//투영 스페이스
	D3DXVec3TransformCoord(&TempPos, &TempPos, D3DXMatrixInverse(&ProjMat, nullptr, &ProjMat));
	//뷰스페이스
	_float4x4 ViewMat{};
	m_pGraphic_Device->GetTransform(D3DTS_VIEW, &ViewMat);
	D3DXVec3TransformCoord(&m_vTargetProjPos, &TempPos, D3DXMatrixInverse(&ViewMat, nullptr, &ViewMat));
	m_vTargetProjPos.y += 2.f;

}

void CEffect_Point::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
	if (m_fPlayTime > 3.2f && !m_IsPlus)
	{
		_uint iData = TextureID * 100;
		m_pGameInstance->Publish(ENUM_CLASS(m_eLevel), TEXT("AddScore"), &iData);
		m_IsPlus = true;
	}

	m_pTransformCom->Bind_Timer(fTimeDelta);
	m_pTransformCom2->Bind_Timer(fTimeDelta);
	m_pTransformCom3->Bind_Timer(fTimeDelta);

}

void CEffect_Point::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
	__super::Compute_CamDistance(m_pTransformCom2);
	__super::Compute_CamDistance(m_pTransformCom3);
	Billboard_Camera(m_pTransformCom2);
	Billboard_Camera(m_pTransformCom3);

}

HRESULT CEffect_Point::Render()
{
	SetUp_RenderState();
	m_pTransformCom->Bind_Matrix();
	m_pTransformCom2->Bind_Matrix();
	m_pTransformCom3->Bind_Matrix();

	if (FAILED(m_pTextureCom->Bind_Texture(TextureID)))
		return E_FAIL;

	if (m_pShader)
	{
		CShader_Point::SHADER_POINT_INFO pDesc{};
		pDesc.fTotalTimeDelta = m_fTotalTimeDelta;
		pDesc.fTimeDelta = m_fTimeDelta;
		pDesc.fRadian = m_fRadian;

		pDesc.WorldMatrix = *m_pTransformCom->Get_WorldMatrix();
		m_pGraphic_Device->GetTransform(D3DTS_VIEW, &pDesc.ViewMatrix);
		m_pGraphic_Device->GetTransform(D3DTS_PROJECTION, &pDesc.ProjMatrix);

		pDesc.vTargetWorldPos = m_vTargetProjPos;
		pDesc.vCenterPos = m_pTransformCom->Get_State(STATE::POSITION);

		m_pShader->Bind_Shader(&pDesc);
		m_pVIBufferCom->Bind_Buffers();

		m_pVIBufferCom->Render();

		if (m_SecondFontOn && m_SecondSet)
		{
			pDesc.fTotalTimeDelta = m_fTotalTimeDelta - 0.4f;

			if (FAILED(m_pTextureCom->Bind_Texture(0)))
				return E_FAIL;

			pDesc.WorldMatrix = *m_pTransformCom2->Get_WorldMatrix();
			m_pGraphic_Device->GetTransform(D3DTS_VIEW, &pDesc.ViewMatrix);
			m_pGraphic_Device->GetTransform(D3DTS_PROJECTION, &pDesc.ProjMatrix);
			pDesc.vCenterPos = m_pTransformCom2->Get_State(STATE::POSITION);
			pDesc.fRadian = m_fRadian - D3DXToRadian(180.f) * 0.4f;

			m_pShader->Bind_Shader(&pDesc);
			m_pVIBufferCom->Bind_Buffers();
			m_pVIBufferCom->Render();
		}

		if (m_ThirdFontOn && m_ThirdSet)
		{
			pDesc.fTotalTimeDelta = m_fTotalTimeDelta - 0.8f;

			if (FAILED(m_pTextureCom->Bind_Texture(0)))
				return E_FAIL;

			pDesc.WorldMatrix = *m_pTransformCom3->Get_WorldMatrix();
			m_pGraphic_Device->GetTransform(D3DTS_VIEW, &pDesc.ViewMatrix);
			m_pGraphic_Device->GetTransform(D3DTS_PROJECTION, &pDesc.ProjMatrix);
			pDesc.fRadian = m_fRadian - D3DXToRadian(180.f) * 0.8f;
			pDesc.vCenterPos = m_pTransformCom3->Get_State(STATE::POSITION);


			m_pShader->Bind_Shader(&pDesc);
			m_pVIBufferCom->Bind_Buffers();
			m_pVIBufferCom->Render();
		}
		m_pShader->Reset_Shader();
	}
	ReSet_RenderState();
	return S_OK;
}

void CEffect_Point::Reset_Effects(const _float3 vPos)
{
	__super::Reset_Effects(vPos);
	m_pTransformCom2->Set_Position(vPos);
	m_pTransformCom3->Set_Position(vPos);

	m_pTransformCom->Scaling(0.f, 0.f, 0.f);
	m_pTransformCom2->Scaling(0.f, 0.f, 0.f);
	m_pTransformCom3->Scaling(0.f, 0.f, 0.f);

	m_IsHalf = false;
	_float fSize = 0.5f;
	_float3 Scale = _float3(fSize, fSize, fSize);
	m_pTransformCom->Do_Scale(Scale, m_fGenerateTime);

	m_vStartPos = vPos;
	m_fRadian = D3DXToRadian(0.f);
	m_fTimeDelta = 0.f;
	m_fTotalTimeDelta = 0.f;

	m_SecondFontOn = false;
	m_SecondSet = false;
	m_IsPlus = false;
	m_ThirdFontOn = false;
	m_ThirdSet = false;

	TextureID = static_cast<_uint>(m_pGameInstance->Rand(1.f, 3.f));

	_float Pos{};
	TextureID == 1 ? Pos = 0.4f : Pos = 0.3f;
	m_pCam = dynamic_cast<CCamera*>(m_pGameInstance->Get_GameObject(ENUM_CLASS(LEVEL::LEVEL_MAIN), TEXT("Layer_Camera")));

	_float RandPosY = m_pGameInstance->Rand(0.3f, 0.8f);
	if (m_pCam)
	{

		if (m_pCam->Get_Type() == CCamera::CameraType::OTHORGRAPHIC)
		{
			m_vTargetPos[0] = vPos + _float3(Pos, RandPosY, 0.f);
			m_vTargetPos[1] = vPos + _float3(0.6f, RandPosY, 0.f);
			m_vTargetPos[2] = vPos + _float3(0.9f, RandPosY, 0.f);
		}
		else
		{
			m_vTargetPos[0] = vPos + _float3(0.f, RandPosY, -Pos);
			m_vTargetPos[1] = vPos + _float3(0.f, RandPosY, -0.6f);
			m_vTargetPos[2] = vPos + _float3(0.f, RandPosY, -0.9f);
		}
	}
	else if (m_pCam = dynamic_cast<CCamera*>(m_pGameInstance->Get_GameObject(ENUM_CLASS(LEVEL::LEVEL_MAIN2), TEXT("Layer_Camera"))))
	{
		if (m_pCam->Get_Type() == CCamera::CameraType::OTHORGRAPHIC)
		{
			m_vTargetPos[0] = vPos + _float3(Pos, RandPosY, 0.f);
			m_vTargetPos[1] = vPos + _float3(0.6f, RandPosY, 0.f);
			m_vTargetPos[2] = vPos + _float3(0.9f, RandPosY, 0.f);
		}
		else
		{
			m_vTargetPos[0] = vPos + _float3(0.f, RandPosY, -Pos);
			m_vTargetPos[1] = vPos + _float3(0.f, RandPosY, -0.6f);
			m_vTargetPos[2] = vPos + _float3(0.f, RandPosY, -0.9f);
		}
	}
	m_pTransformCom->Do_Move_World(m_vTargetPos[0], m_fGenerateTime);

}

HRESULT CEffect_Point::Ready_Components(void* pArg)
{
	/* For.Com_Texture */
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Texture_Effect_Point_Font")
		, TEXT("Com_Texture")
		, reinterpret_cast<CComponent**>(&m_pTextureCom)
	)))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Shader_Point")
		, TEXT("Com_Shader")
		, reinterpret_cast<CComponent**>(&m_pShader)
	)))
		return E_FAIL;

	CTransform::TRANSFORM_DESC transformDesc{};
	transformDesc.fSpeedPerSec = 0.f;
	transformDesc.fRotationPerSec = D3DXToRadian(0.f);

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Transform")
		, TEXT("Com_Transform2")
		, reinterpret_cast<CComponent**>(&m_pTransformCom2), &transformDesc
	)))
		return E_FAIL;

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Transform")
		, TEXT("Com_Transform3")
		, reinterpret_cast<CComponent**>(&m_pTransformCom3), &transformDesc
	)))
		return E_FAIL;
	return S_OK;
}

CEffect_Point* CEffect_Point::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CEffect_Point* pInstance = new CEffect_Point(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Create : CEffect_Point"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

CEffectObject* CEffect_Point::Clone(void* pArg)
{
	CEffect_Point* pInstance = new CEffect_Point(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CEffect_Point"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

void CEffect_Point::Free()
{
	__super::Free();
	Safe_Release(m_pShader);
	Safe_Release(m_pTransformCom2);
	Safe_Release(m_pTransformCom3);
	m_pGameInstance->UnSubscribe(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Change_Level"), this);
}