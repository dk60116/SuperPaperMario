#include "Physics.h"
#include "Transform.h"

CPhysics::CPhysics(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CComponent{ pGraphic_Device }
{
}

CPhysics::CPhysics(const CPhysics& Prototype)
	: CComponent(Prototype)
	, m_pTransform(Prototype.m_pTransform)
	, m_pCollider(Prototype.m_pCollider)
	, m_bUseGravity(Prototype.m_bUseGravity)
{
}

HRESULT CPhysics::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CPhysics::Initialize(void* pArg)
{
	PYHSICS_DESC* physics_Desc = reinterpret_cast<PYHSICS_DESC*>(pArg);

	m_pTransform = physics_Desc->pTransform;
	m_pCollider = physics_Desc->pCollider;
	m_bUseGravity = physics_Desc->useGravity;
	m_pCollider2D = physics_Desc->pCollider2D;

	Safe_AddRef(m_pCollider2D);

	if (m_pTransform)
		Safe_AddRef(m_pTransform);
	
	return S_OK;
}

const _float3 CPhysics::Get_Velocity() const
{
	return m_vVeclocity;
}

const _bool CPhysics::Is_Ground() const
{
	return m_bIsGround;
}

void CPhysics::Set_Ground(_bool IsGround)
{
	m_bIsGround = IsGround;
}

const _bool CPhysics::Is_Collider() const
{
	return m_pCollider;
}

void CPhysics::Set_Collider(PxController* pCollider)
{
	m_pCollider = pCollider;
}

const _float3 CPhysics::Get_Collider_Box()
{
	PxBoxController* pBoxController = static_cast<PxBoxController*>(m_pCollider);
	if (pBoxController)
		 return { pBoxController->getHalfSideExtent(),  pBoxController->getHalfHeight(), pBoxController->getHalfForwardExtent() };
	
	return { 0.f, 0.f, 0.f };
}

const _float3 CPhysics::Get_Min()
{
	_float3 vScale = Get_Collider_Box();
	_float3 vCenter = ToFloat3(m_pCollider->getPosition());

	return CCollisionUtils::Get_Min(vScale, vCenter);
}

const _float3 CPhysics::Get_Max()
{
	_float3 vScale = Get_Collider_Box();
	_float3 vCenter = ToFloat3(m_pCollider->getPosition());

	return CCollisionUtils::Get_Max(vScale, vCenter);
}

CPhysics* CPhysics::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CPhysics* pInstance = new CPhysics(pGraphic_Device);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Create Failed : CPhysics"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

CComponent* CPhysics::Clone(void* pArg)
{
	CPhysics* pInstance = new CPhysics(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CPhysics"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CPhysics::Free()
{
	__super::Free();

	Safe_Release(m_pTransform);
	Safe_Release(m_pCollider2D);
}

void CPhysics::Update(_float fTimeDelta)
{
	if (m_bUseGravity)
		Bind_Gravity(GRAVITY * 0.5f, fTimeDelta);

	if (!m_pGameInstance->Is2D())
	{
		if (!m_pCollider)
			return;

		m_pCollider->move({ m_vVeclocity.x * fTimeDelta, m_vVeclocity.y * fTimeDelta, m_vVeclocity.z * fTimeDelta }, 0.001f, 1.f, nullptr);
		PxExtendedVec3 pos = m_pCollider->getPosition();
		m_pTransform->Set_Position(_float3(float(pos.x), float(pos.y), float(pos.z)));
	}
	else
	{
		// Move 진행.
		m_pCollider2D->move({ m_vVeclocity.x * fTimeDelta, m_vVeclocity.y * fTimeDelta, m_vVeclocity.z * fTimeDelta });
		_float3 vPos = m_pCollider2D->Get_Position();
		m_pTransform->Set_Position(vPos);
	}
}

void CPhysics::Late_Update(const _float fTimeDelta)
{
	if (m_pGameInstance->Is2D())
	{
		if (m_bUseGravity)
		{

		}
	}
	else
	{
		if (m_bUseGravity)
		{
			if (Check_PushVector(_float3(0.f, -1.f, 0.f)))
			{
				Reset_Gravity();
				m_bIsGround = true;
			}
			else
				m_bIsGround = false;
		}
	}
	
}

void CPhysics::Change_Collider(PxController* collider)
{
	m_pCollider = nullptr;
	m_pCollider = collider;
}

void CPhysics::Change_Collider(CCollider* collider)
{
}

void CPhysics::Reset_Gravity()
{
	m_fGravityAcceleration = 0.f;

	if (m_vVeclocity.y < 0.f)
	{
		m_vVeclocity.y = 0.f;
	}
}

void CPhysics::Set_Position(const _float3 pos)
{
	m_pCollider2D->Set_Position(pos);
	m_pCollider->setPosition(ToPxExVec3(pos));
}

void CPhysics::Translate(const _float3 dir)
{
	if (m_pGameInstance->Is2D())
	{
		m_pCollider2D->move(dir);
	}
	else
	{
		if (m_pCollider)
			m_pCollider->move({ dir.x, dir.y, dir.z }, 0.001f, 1.f, nullptr);
	}
}

void CPhysics::Add_Force(const _float3 dirPower)
{
	m_vVeclocity += dirPower;
}

void CPhysics::Set_Velocity(const _float3 velocity)
{
	m_vVeclocity = velocity;
}

void CPhysics::Set_VelocityX(const _float value)
{
	m_vVeclocity.x = value;
}

void CPhysics::Set_VelocityY(const _float value)
{
	m_vVeclocity.y = value;
}

void CPhysics::Set_VelocityZ(const _float value)
{
	m_vVeclocity.z = value;
}

void CPhysics::Multyple_Velocity(const _float value)
{
	m_vVeclocity *= value;
}

void CPhysics::Multyple_VelocityX(const _float value)
{
	m_vVeclocity.x *= value;
}

void CPhysics::Multyple_VelocityY(const _float value)
{
	m_vVeclocity.y *= value;
}

void CPhysics::Multyplet_VelocityZ(const _float value)
{
	m_vVeclocity.z *= value;
}

_bool CPhysics::Check_PushVector(_float3 direction, const PxFilterData* filter)
{
	if (!m_pCollider)
		return false;

	_float3 normDir = {};
	D3DXVec3Normalize(&normDir, &direction);
	normDir *= 0.01f;

	PxExtendedVec3 prevPos = m_pCollider->getPosition();

	PxControllerCollisionFlags flags = m_pCollider->move(
		ToPxVec3(normDir),
		0.001f,
		0.01f,
		filter,
		nullptr
	);

	if (m_pCollider)
		m_pCollider->setPosition(prevPos);
	else
		return false;

	return flags.isSet(PxControllerCollisionFlag::eCOLLISION_SIDES) ||
		flags.isSet(PxControllerCollisionFlag::eCOLLISION_UP) ||
		flags.isSet(PxControllerCollisionFlag::eCOLLISION_DOWN);
}

void CPhysics::Bind_Gravity(const _float fGScale, const _float fTimeDelta)
{
	m_fGravityAcceleration += fGScale * fTimeDelta;

	m_vVeclocity += _float3(0, m_fGravityAcceleration, 0);
}
