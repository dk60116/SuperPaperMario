#include "Camera.h"
CCamera::CCamera(LPDIRECT3DDEVICE9 pGraphic_Device)
	: Engine::CGameObject{ pGraphic_Device }
{
}

CCamera::CCamera(const CCamera& Prototype)
	: Engine::CGameObject(Prototype)
{
}

HRESULT CCamera::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CCamera::Initialize(void* pArg)
{

	if (FAILED(Ready_Static_Components(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components(pArg)))
		return E_FAIL;

	CAMERA_DESC* pCameraDesc = static_cast<CAMERA_DESC*>(pArg);

	m_vEye = pCameraDesc->vEye;
	m_vAt = pCameraDesc->vAt;
	m_fFovy = pCameraDesc->fFovy;
	m_fAspect = static_cast<_float>(g_iWinSizeX) / g_iWinSizeY;
	m_fNear = pCameraDesc->fNear;
	m_fFar = pCameraDesc->fFar;
	m_fMouseSensor = pCameraDesc->fMouseSensor;

	m_pTransformCom->Set_State(STATE::POSITION, pCameraDesc->vEye);
	m_pTransformCom->Look_At(pCameraDesc->vAt);

	//// 시점 고정하기.
	//m_OldPoint.x = g_iWinSizeX >> 1;
	//m_OldPoint.y = g_iWinSizeY >> 1;

	//POINT ptMouse = m_OldPoint;
	//ClientToScreen(g_hWnd, &ptMouse);
	//SetCursorPos(ptMouse.x, ptMouse.y);

	//m_OldPoint = ptMouse;

	m_eType = CameraType::OTHORGRAPHIC;

	return S_OK;
}

void CCamera::Priority_Update(_float fTimeDelta)
{

}

void CCamera::Update(_float fTimeDelta)
{
	if (GetForegroundWindow() != g_hWnd)
		return;

	POINT ptMouse = {};
	GetCursorPos(&ptMouse);
	ScreenToClient(g_hWnd, &ptMouse);

	_int iMouseMove = {};
	//카메라의 모드 상태를 모든 객체가 알고있어야함.
	//카메라의 모드가 직교투영 모드면 Z움직임 봉인.

	//모드 변환할 때 가능하다면 선형보관 식으로 회전할 수 있게
	//특정 몬스터들은 무조건 카메라를 쳐다보게.
	//테두리 있는 몬스터들은 카메라의 변화를 감지하면 카메라의 각도에 맞춰 회전

	//기본적으로 카메라는 마리오를 따라다니되, 맵의 끝이 보이려고 하면
	//그때는 못가게


	m_pGraphic_Device->SetTransform(D3DTS_VIEW, m_pTransformCom->Get_WorldMatrix_Inverse());

	if (m_eType == CameraType::PERSPECTIVE)
	{
		D3DXMatrixPerspectiveFovLH(&m_ProjMatrix, m_fFovy, m_fAspect, m_fNear, m_fFar);
		m_pGraphic_Device->SetTransform(D3DTS_PROJECTION, &m_ProjMatrix);
	}
	else if (m_eType == CameraType::OTHORGRAPHIC)
	{
		const _float size = 0.975f;
		const _float viewHeight = 5.9f * size;
		const _float viewWidth = viewHeight * m_fAspect;

		D3DXMatrixOrthoLH(&m_ProjMatrix,
			viewWidth * size,
			viewHeight * size,
			m_fNear, m_fFar);

		m_pGraphic_Device->SetTransform(D3DTS_PROJECTION, &m_ProjMatrix);
	}


#ifdef _DEBUG
	if (m_pGameInstance->Get_Input()->GetMouseButton(1))
	{
		if (iMouseMove = ptMouse.x - m_OldPoint.x)
		{
			m_pTransformCom->Turn(_float3(0.f, 1.f, 0.f), iMouseMove * fTimeDelta * m_fMouseSensor);
		}
		if (iMouseMove = ptMouse.y - m_OldPoint.y)
		{
			m_pTransformCom->Turn(m_pTransformCom->Get_State(STATE::RIGHT), iMouseMove * fTimeDelta * m_fMouseSensor);
		}
	}
	m_OldPoint = ptMouse;

	if (m_pGameInstance->Get_Input()->GetKeyDown(Alpha0))
	{
		m_pTransformCom->Set_Position(_float3(0.f, 0.f, -5.f));
		m_pTransformCom->Set_Rotation(_float3(0.f, 0.f, 0.f));
	}
	if (!m_bFreeMode)
	{
		if (m_pGameInstance->Get_Input()->GetKey(W))
		{
			m_pTransformCom->Go_Straight(fTimeDelta);
		}
		if (m_pGameInstance->Get_Input()->GetKey(S))
		{
			m_pTransformCom->Go_Backward(fTimeDelta);
		}

		if (m_pGameInstance->Get_Input()->GetKey(A))
		{
			m_pTransformCom->Go_Left(fTimeDelta);
		}
		if (m_pGameInstance->Get_Input()->GetKey(D))
		{
			m_pTransformCom->Go_Right(fTimeDelta);
		}
	}
	else
	{
		if (m_pGameInstance->Get_Input()->GetKey(D))
		{
			m_pTransformCom->Go_Straight(fTimeDelta);
		}
		if (m_pGameInstance->Get_Input()->GetKey(A))
		{
			m_pTransformCom->Go_Backward(fTimeDelta);
		}

		if (m_pGameInstance->Get_Input()->GetKey(W))
		{
			m_pTransformCom->Go_Left(fTimeDelta);
		}
		if (m_pGameInstance->Get_Input()->GetKey(S))
		{
			m_pTransformCom->Go_Right(fTimeDelta);
		}
	}

	if (m_pGameInstance->Get_Input()->GetKey(Q))
	{
		m_pTransformCom->Add_Position(_float3(0.f, -1.f, 0.f) * fTimeDelta * 5.f);
	}
	if (m_pGameInstance->Get_Input()->GetKey(E))
	{
		m_pTransformCom->Add_Position(_float3(0.f, 1.f, 0.f) * fTimeDelta * 5.f);
	}
	
	if (m_pGameInstance->Get_Input()->GetKeyDown(Alpha1))
	{
		if (m_eType == CameraType::PERSPECTIVE)
			m_eType = CameraType::OTHORGRAPHIC;
		
		else
			m_eType = CameraType::PERSPECTIVE;
	}
#endif
	m_pTransformCom->Bind_Matrix();
}

void CCamera::Late_Update(_float fTimeDelta)
{
	//카메라가 직접 회전하는 게 아니라 플레이어가 회전을 하고
	//카메라는 그걸 따라가게?
	//카메라의 위치는 플레이어로부터 거리로 m_fCameraDistance만큼 떨어지게?
	//각도에 따른 위치는 함수로 조정?
}

HRESULT CCamera::Render()
{
	return S_OK;
}

HRESULT CCamera::Ready_Static_Components(void* pArg)
{
	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC)
		, TEXT("Prototype_Component_Transform")
		, TEXT("Com_Transform")
		, reinterpret_cast<CComponent**>(&m_pTransformCom), pArg
	)))
		return E_FAIL;

	return S_OK;
}

HRESULT CCamera::Ready_Components(void* pArg)
{

	return S_OK;
}

CCamera* CCamera::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CCamera* pInstance = new CCamera(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CCamera"));
	}
	return pInstance;
}

CGameObject* CCamera::Clone(void* pArg)
{
	CCamera* pInstance = new CCamera(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CCamera"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CCamera::Free()
{
	__super::Free();
	Safe_Release(m_pTransformCom);
}

void CCamera::Change_PrjoectionMode(const CameraType type)
{
	m_eType = type;
}
