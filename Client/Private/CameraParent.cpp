#include "CameraParent.h"
#include "Transform.h"
#include "GameInstance.h"
#include "Layer.h"
#include "Camera.h"

#include "Cleft.h"

CCameraParent::CCameraParent(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CGameObject{ pGraphic_Device }
{
}

CCameraParent::CCameraParent(const CCameraParent& Prototype)
	: CGameObject(Prototype)
{
}

HRESULT CCameraParent::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CCameraParent::Initialize(void* pArg)
{
	if (FAILED(Ready_Static_Components(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components(pArg)))
		return E_FAIL;

	return S_OK;
}

void CCameraParent::Priority_Update(_float fTimeDelta)
{
#ifdef _DEBUG
	if (m_pGameInstance->Get_Input()->GetKeyDown(Alpha1))
	{
		if (m_eViewMode == CMario::XView)
			m_eViewMode = CMario::ZView;
		else
			m_eViewMode = CMario::XView;
	}
#endif
}

void CCameraParent::Update(_float fTimeDelta)
{
	m_pTransform->Bind_Timer(fTimeDelta);

	if (m_eViewMode == CMario::XView)
	{
		_float3 vAngle = m_pTransform->Get_State(STATE::ANGLE);

		if (vAngle.y <= 0.f)
			m_pCamera->Set_Type(CCamera::CameraType::OTHORGRAPHIC);
	}

	m_pTransform->Bind_Matrix();
}

void CCameraParent::Late_Update(_float fTimeDelta)
{
}

HRESULT CCameraParent::Render()
{
	return S_OK;
}

HRESULT CCameraParent::Ready_Static_Components(void* pArg)
{
	CAMERAPARENTDESC* camPDesc = reinterpret_cast<CAMERAPARENTDESC*>(pArg);

	CTransform::TRANSFORM_DESC transformDesc{};
	transformDesc.fSpeedPerSec = 5.f;
	transformDesc.fRotationPerSec = D3DXToRadian(90.0f);

	if (FAILED(__super::Add_Component(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Prototype_Component_Transform"),
		TEXT("Com_Transform"), reinterpret_cast<CComponent**>(&m_pTransform), &transformDesc)))
		return E_FAIL;

	m_pCamera = camPDesc->camera;

	if (m_pCamera)
		Safe_AddRef(m_pCamera);
	else
		return E_FAIL;

	m_pCamTransform = camPDesc->camTransform;

	if (m_pCamTransform)
		Safe_AddRef(m_pCamTransform);
	else
		return E_FAIL;

	m_pCamTransform->Set_Parent(m_pTransform);

	return S_OK;
}

HRESULT CCameraParent::Ready_Components(void* pArg)
{
	CAMERAPARENTDESC* pDesc = static_cast<CAMERAPARENTDESC*>(pArg);

	return S_OK;
}

CCameraParent* CCameraParent::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CCameraParent* pInstance = new CCameraParent(pGraphic_Device);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CCameraParent"));
	}

	return pInstance;
}

CGameObject* CCameraParent::Clone(void* pArg)
{
	CCameraParent* pInstance = new CCameraParent(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CCameraParent"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CCameraParent::Free()
{
	__super::Free();

	Safe_Release(m_pTransform);
	Safe_Release(m_pCamera);
	Safe_Release(m_pCamTransform);
}

CTransform* CCameraParent::Get_Transform()
{
	return m_pTransform;
}

void CCameraParent::OnTurnProjectionHandler(CMario::ViewMode viewMode)
{
	m_eViewMode = viewMode;

	m_pGameInstance->PlayEffectSound(L"Flip_Sound.wav", CHANNELID::SOUND_MODE_CHANGE, 0.5f);
	switch (viewMode)
	{
	case Client::CMario::XView:
		m_pTransform->Do_Turn_World(_float3(0.f, 0.f, 0.f), 0.2f);
		break;
	case Client::CMario::ZView:
		m_pTransform->Do_Turn_World(_float3(0.f, 90.f, 0.f), 0.2f);
		break;
	default:
		break;
	}

	m_pCamera->Change_PrjoectionMode(m_eViewMode == CMario::XView ? CCamera::CameraType::OTHORGRAPHIC : CCamera::CameraType::PERSPECTIVE);
}
