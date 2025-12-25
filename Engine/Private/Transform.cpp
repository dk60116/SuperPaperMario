#include "Transform.h"

CTransform::CTransform(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CComponent{ pGraphic_Device }
{
}

CTransform::CTransform(const CTransform& Prototype)
	: CComponent(Prototype)
	, m_WorldMatrix{ Prototype.m_WorldMatrix }
{
}

HRESULT CTransform::Initialize_Prototype()
{
	m_Position = { 0.f, 0.f, 0.f };
	m_EulerAngles = { 0.f, 0.f, 0.f };
	m_LocalScale = { 1.f, 1.f, 1.f };
	D3DXMatrixIdentity(&m_WorldMatrix);
	m_Quaternion = D3DXQUATERNION(0.f, 0.f, 0.f, 1.f);
	m_WorldQuaternion = m_Quaternion;
	return S_OK;
}

HRESULT CTransform::Initialize(void* pArg)
{
	TRANSFORM_DESC* pTransformDesc = static_cast<TRANSFORM_DESC*>(pArg);
	m_fSpeedPerSec = pTransformDesc->fSpeedPerSec;
	m_fRotationPerSec = pTransformDesc->fRotationPerSec;

	m_Position = { 0.f, 0.f, 0.f };
	m_EulerAngles = { 0.f, 0.f, 0.f };
	m_LocalScale = { 1.f, 1.f, 1.f };
	m_Quaternion = D3DXQUATERNION(0.f, 0.f, 0.f, 1.f);
	m_WorldQuaternion = m_Quaternion;

	return S_OK;
}

void CTransform::Bind_Timer(const _float fTImeDelta)
{
	m_fTimeDelta = fTImeDelta;
}

CTransform* CTransform::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CTransform* pInstance = new CTransform(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Create Failed : CTransform"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

CComponent* CTransform::Clone(void* pArg)
{
	CTransform* pInstance = new CTransform(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CTransform"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

_float3 CTransform::Get_State(const STATE& eState) const
{
	switch (eState)
	{
	case STATE::POSITION:
		return m_WorldPos;
	case STATE::ANGLE:
		return m_WorldEulerAngles;
	case STATE::LOCALANGLE:
		return m_EulerAngles;
	case STATE::LOCALPOS:
		return m_Position;
	case STATE::SCALE:
		return m_LocalScale;
	case STATE::LOOK:
		return m_Directions.forward;
	case STATE::BACK:
		return m_Directions.back;
	case STATE::LEFT:
		return m_Directions.left;
	case STATE::RIGHT:
		return m_Directions.right;
	case STATE::UP:
		return m_Directions.up;
	case STATE::DOWN:
		return m_Directions.down;
	case STATE::TEMPANGLE:
		return _float3(D3DXToDegree(m_EulerAngles.x), D3DXToDegree(m_EulerAngles.y), D3DXToDegree(m_EulerAngles.z));
	default:
		return _float3(0.f, 0.f, 0.f);
	}
}

void CTransform::Set_State(const STATE& eState, _float3 vState)
{
	switch (eState)
	{
	case STATE::LOOK:
	{
		if (D3DXVec3LengthSq(&vState) < 1e-6f) break;

		_float3 fwd = vState;          D3DXVec3Normalize(&fwd, &fwd);
		_float3 up = { 0.f, 1.f, 0.f };

		if (fabsf(D3DXVec3Dot(&fwd, &up)) > 0.999f)
			up = { 0.f, 0.f, 1.f };

		_float3 right;  D3DXVec3Cross(&right, &up, &fwd);  D3DXVec3Normalize(&right, &right);
		D3DXVec3Cross(&up, &fwd, &right); D3DXVec3Normalize(&up, &up);

		_float4x4 rot;  D3DXMatrixIdentity(&rot);
		rot._11 = right.x;  rot._12 = right.y;  rot._13 = right.z;
		rot._21 = up.x;     rot._22 = up.y;     rot._23 = up.z;
		rot._31 = fwd.x;    rot._32 = fwd.y;    rot._33 = fwd.z;

		D3DXQUATERNION qWorld;  D3DXQuaternionRotationMatrix(&qWorld, &rot);

		if (m_pParent)
		{
			D3DXQUATERNION invP;  D3DXQuaternionInverse(&invP, &m_pParent->m_WorldQuaternion);
			m_Quaternion = invP * qWorld;
		}
		else
			m_Quaternion = qWorld;

		D3DXQuaternionNormalize(&m_Quaternion, &m_Quaternion);
	} break;
	case STATE::RIGHT:
	{
		if (D3DXVec3LengthSq(&vState) < 1e-6f) break;

		_float3 right = vState;  D3DXVec3Normalize(&right, &right);
		_float3 up = { 0.f, 1.f, 0.f };
		if (fabsf(D3DXVec3Dot(&right, &up)) > 0.999f)
			up = { 0.f, 0.f, 1.f };

		_float3 fwd;   D3DXVec3Cross(&fwd, &right, &up);   D3DXVec3Normalize(&fwd, &fwd);
		D3DXVec3Cross(&up, &fwd, &right); D3DXVec3Normalize(&up, &up);

		_float4x4 rot; D3DXMatrixIdentity(&rot);
		rot._11 = right.x;  rot._12 = right.y;  rot._13 = right.z;
		rot._21 = up.x;     rot._22 = up.y;     rot._23 = up.z;
		rot._31 = fwd.x;    rot._32 = fwd.y;    rot._33 = fwd.z;

		D3DXQUATERNION qWorld; D3DXQuaternionRotationMatrix(&qWorld, &rot);
		if (m_pParent)
		{
			D3DXQUATERNION invP; D3DXQuaternionInverse(&invP, &m_pParent->m_WorldQuaternion);
			m_Quaternion = invP * qWorld;
		}
		else
			m_Quaternion = qWorld;

		D3DXQuaternionNormalize(&m_Quaternion, &m_Quaternion);
	} break;
	case STATE::UP:
	{
		if (D3DXVec3LengthSq(&vState) < 1e-6f) break;

		_float3 up = vState;   D3DXVec3Normalize(&up, &up);
		_float3 fwd = { 0.f, 0.f, 1.f };
		if (fabsf(D3DXVec3Dot(&up, &fwd)) > 0.999f)
			fwd = { 1.f, 0.f, 0.f };

		_float3 right; D3DXVec3Cross(&right, &up, &fwd);  D3DXVec3Normalize(&right, &right);
		D3DXVec3Cross(&fwd, &right, &up);  D3DXVec3Normalize(&fwd, &fwd);

		_float4x4 rot; D3DXMatrixIdentity(&rot);
		rot._11 = right.x;  rot._12 = right.y;  rot._13 = right.z;
		rot._21 = up.x;     rot._22 = up.y;     rot._23 = up.z;
		rot._31 = fwd.x;    rot._32 = fwd.y;    rot._33 = fwd.z;

		D3DXQUATERNION qWorld; D3DXQuaternionRotationMatrix(&qWorld, &rot);
		if (m_pParent)
		{
			D3DXQUATERNION invP; D3DXQuaternionInverse(&invP, &m_pParent->m_WorldQuaternion);
			m_Quaternion = invP * qWorld;
		}
		else
			m_Quaternion = qWorld;

		D3DXQuaternionNormalize(&m_Quaternion, &m_Quaternion);
	}
	break;
	case STATE::POSITION:
	{
		if (m_pParent)
		{
			_float4x4 invParent;
			D3DXMatrixInverse(&invParent, nullptr, &m_pParent->m_WorldMatrix);
			D3DXVec3TransformCoord(&m_Position, &m_WorldPos, &invParent);
		}
		else
			m_Position = vState;
	}
	break;
	case STATE::ANGLE:
	{
		if (m_pParent)
		{
			_float3 rad =
			{
				D3DXToRadian(vState.x),
				D3DXToRadian(vState.y),
				D3DXToRadian(vState.z)
			};
			D3DXQUATERNION qWorld;
			D3DXQuaternionRotationYawPitchRoll(&qWorld, rad.y, rad.x, rad.z);
			D3DXQuaternionNormalize(&qWorld, &qWorld);

			D3DXQUATERNION qInvParent;
			D3DXQuaternionInverse(&qInvParent, &m_pParent->m_WorldQuaternion);
			m_Quaternion = qInvParent * qWorld;
		}
		else
		{
			_float3 rad =
			{
				D3DXToRadian(vState.x),
				D3DXToRadian(vState.y),
				D3DXToRadian(vState.z)
			};
			D3DXQuaternionRotationYawPitchRoll(&m_Quaternion, rad.y, rad.x, rad.z);
		}
		D3DXQuaternionNormalize(&m_Quaternion, &m_Quaternion);
	}
	break;
	case STATE::LOCALANGLE:
	{
		m_EulerAngles = vState;

		D3DXQUATERNION qRot;
		D3DXQuaternionRotationYawPitchRoll(&qRot, vState.y, vState.x, vState.z);
		D3DXQuaternionNormalize(&qRot, &qRot);

		m_Quaternion = qRot;
	}
	break;
	case STATE::SCALE:
		m_LocalScale = vState;
		break;
	case STATE::LOCALPOS:
		m_Position = vState;
		break;
	default:
		break;
	}

	Update_World();
}

void CTransform::Set_Parent(CTransform* pTarget)
{
	if (pTarget == m_pParent)
		return;

	Update_World();

	if (nullptr != m_pParent)
	{
		Safe_Release(m_pParent);
		m_pParent = nullptr; // RefCount가 0이 아니면 Null을 받지않음.
	}
	else
	{
		if (pTarget == nullptr)
		{
			m_pParent->m_lChildList.remove(this);
			return;
		}
	}

	if (pTarget == nullptr)
		return;

	_float4x4 invParentMatrix;
	if (D3DXMatrixInverse(&invParentMatrix, nullptr, &pTarget->m_WorldMatrix))
	{
		D3DXVECTOR3 newLocalPos;
		D3DXVec3TransformCoord(&newLocalPos, &m_WorldPos, &invParentMatrix);
		m_Position = _float3(newLocalPos);
	}

	if (!pTarget)
		return;

	m_pParent = nullptr;
	m_pParent = pTarget;

	Safe_AddRef(m_pParent);

	m_pParent->m_lChildList.push_back(this);

	Update_World();
}

const _float4x4* CTransform::Get_WorldMatrix_Inverse()
{
	D3DXMatrixInverse(&m_WorldMatrixInverse, nullptr, &m_WorldMatrix);
	return &m_WorldMatrixInverse;
}

void CTransform::Set_Position(const _float3 pos)
{
	m_Position = pos;
	Update_World();
}

void CTransform::Set_PositionX(const _float value)
{
	m_Position.x = value;
	Update_World();
}

void CTransform::Set_PositionY(const _float value)
{
	m_Position.y = value;
	Update_World();
}

void CTransform::Set_PositionZ(const _float value)
{
	m_Position.z = value;
	Update_World();
}

void CTransform::Set_Rotation(_float3 rot)
{
	_float3 radian =
	{
		D3DXToRadian(rot.x),
		D3DXToRadian(rot.y),
		D3DXToRadian(rot.z)
	};

	D3DXQUATERNION deltaRot;
	D3DXQuaternionRotationYawPitchRoll(&deltaRot, radian.y, radian.x, radian.z);

	m_Quaternion = deltaRot;
	D3DXQuaternionNormalize(&m_Quaternion, &m_Quaternion);

	m_EulerAngles = radian;
	Update_World();
}

void CTransform::Set_RotationX(_float value)
{
	m_EulerAngles.x = D3DXToRadian(value);

	D3DXQUATERNION qRot;
	D3DXQuaternionRotationYawPitchRoll(&qRot, m_EulerAngles.y, m_EulerAngles.x, m_EulerAngles.z);

	D3DXQuaternionNormalize(&m_Quaternion, &qRot);
	Update_World();
}

void CTransform::Set_RotationY(_float value)
{
	m_EulerAngles.y = D3DXToRadian(value);

	D3DXQUATERNION qRot;
	D3DXQuaternionRotationYawPitchRoll(&qRot, m_EulerAngles.y, m_EulerAngles.x, m_EulerAngles.z);

	D3DXQuaternionNormalize(&m_Quaternion, &qRot);
	Update_World();
}

void CTransform::Set_RotationZ(_float value)
{
	m_EulerAngles.z = D3DXToRadian(value);

	D3DXQUATERNION qRot;
	D3DXQuaternionRotationYawPitchRoll(&qRot, m_EulerAngles.y, m_EulerAngles.x, m_EulerAngles.z);

	D3DXQuaternionNormalize(&m_Quaternion, &qRot);
	Update_World();
}

void CTransform::Set_Scale(_float3 scale)
{
	m_LocalScale = scale;
	Update_World();
}

void CTransform::Set_ScaleX(_float value)
{
	m_LocalScale.x = value;
	Update_World();
}

void CTransform::Set_ScaleY(_float value)
{
	m_LocalScale.y = value;
	Update_World();
}

void CTransform::Set_ScaleZ(_float value)
{
	m_LocalScale.z = value;
	Update_World();
}

void CTransform::Add_Position(_float3 direction)
{
	m_Position += direction;
	Update_World();
}

void CTransform::Add_Rotation(_float3 angle)
{
	_float3 radian =
	{
		D3DXToRadian(angle.x),
		D3DXToRadian(angle.y),
		D3DXToRadian(angle.z)
	};

	D3DXQUATERNION deltaRot;
	D3DXQuaternionRotationYawPitchRoll(&deltaRot, radian.y, radian.x, radian.z);

	m_Quaternion *= deltaRot;
	D3DXQuaternionNormalize(&m_Quaternion, &m_Quaternion);

	m_EulerAngles += radian;

	Update_World();
}

void CTransform::Go_Straight(_float fTimeDelta)
{
	m_Position += m_Directions.forward * fTimeDelta * m_fSpeedPerSec;
	Update_World();
}

void CTransform::Go_Backward(_float fTimeDelta)
{
	m_Position += m_Directions.back * fTimeDelta * m_fSpeedPerSec;
	Update_World();
}

void CTransform::Go_Right(_float fTimeDelta)
{
	m_Position += m_Directions.right * fTimeDelta * m_fSpeedPerSec;
	Update_World();
}

void CTransform::Go_Left(_float fTimeDelta)
{
	m_Position += m_Directions.left * fTimeDelta * m_fSpeedPerSec;
	Update_World();
}

void CTransform::Go_Up(_float fTimeDelta)
{
	m_Position += m_Directions.up * fTimeDelta * m_fSpeedPerSec;
	Update_World();
}

void CTransform::Go_Down(_float fTimeDelta)
{
	m_Position += m_Directions.down * fTimeDelta * m_fSpeedPerSec;
	Update_World();
}

// 바라보는 방향을 타겟으로 설정.
void CTransform::Look_At(const _float3& vTarget)
{
	_float3			vScaled = Get_Scaled();

	_float3			vRight{}, vUp{}, vLook{};

	vLook = vTarget - Get_State(STATE::POSITION);

	_float3			vUpDir = _float3(0.f, 1.f, 0.f);

	D3DXVec3Cross(&vRight, &vUpDir, &vLook);
	D3DXVec3Cross(&vUp, &vLook, &vRight);

	Set_State(STATE::RIGHT, *D3DXVec3Normalize(&vRight, &vRight) * vScaled.x);
	Set_State(STATE::UP, *D3DXVec3Normalize(&vUp, &vUp) * vScaled.y);
	Set_State(STATE::LOOK, *D3DXVec3Normalize(&vLook, &vLook) * vScaled.z);
}

void CTransform::Move_To(const _float3& vTarget, const _float& fLimitRange, _float fTimeDelta)
{
	_float3			vPosition = Get_State(STATE::POSITION);
	_float3			vMoveDir = vTarget - vPosition;

	if (D3DXVec3Length(&vMoveDir) >= fLimitRange)
	{
		vPosition += *D3DXVec3Normalize(&vMoveDir, &vMoveDir) * m_fSpeedPerSec * fTimeDelta;
		Set_State(STATE::POSITION, vPosition);
	}
}

// 초기 기준 벡터에서 축기준으로 Radian만큼 회전.
void CTransform::Rotation(const _float3& vAxis, const _float fRadian)
{
	D3DXQUATERNION qRotation;
	D3DXQuaternionRotationAxis(&qRotation, &vAxis, fRadian);

	// 회전값 직접 설정 (절대 회전)
	m_Quaternion = qRotation;

	// EulerAngle 기록용 (선택)
	D3DXVECTOR3 euler;
	D3DXQuaternionToAxisAngle(&qRotation, &euler, nullptr); // 혹은 별도 유틸 함수 사용

	Update_World();
}

void CTransform::Rotation(const _float& _pitch, const _float& _yaw, const _float& _roll)
{
	D3DXQUATERNION qRotation;
	D3DXQuaternionRotationYawPitchRoll(&qRotation, _yaw, _pitch, _roll);

	m_Quaternion = qRotation;

	D3DXVECTOR3 euler;
	D3DXQuaternionToAxisAngle(&qRotation, &euler, nullptr);
	Update_World();
}

// 현재 벡터에서 축 기준으로 회전.
void CTransform::Turn(const _float3& vAxis, _float fTimeDelta)
{
	D3DXQUATERNION qRotation;
	D3DXQuaternionRotationAxis(&qRotation, &vAxis, m_fRotationPerSec * fTimeDelta);

	m_Quaternion = m_Quaternion * qRotation;

	D3DXQuaternionNormalize(&m_Quaternion, &m_Quaternion);
	Update_World();
}

void CTransform::Scaling(_float fScaleX, _float fScaleY, _float fScaleZ)
{
	m_LocalScale = _float3(fScaleX, fScaleY, fScaleZ);
	Update_World();
}

void CTransform::Do_Move_World(const _float3& vTarget, const _float duration)
{
	_float3 localTarget = vTarget;
	if (m_pParent)
	{
		_float4x4 invParent;
		D3DXMatrixInverse(&invParent, nullptr, &m_pParent->m_WorldMatrix);
		D3DXVec3TransformCoord(&localTarget, &vTarget, &invParent);
	}

	m_bMoving = true;
	m_vMoveStartPos = m_Position;
	m_vMoveTargetPos = localTarget;
	m_fMoveDuration = max(duration, 0.0001f);
	m_fMoveElapsed = 0.f;
}

void CTransform::Do_Turn_World(const _float3& vTarget, const _float duration)
{
	m_bTurning = true;
	m_qTurnStart = m_Quaternion;
	m_fTurnDuration = max(duration, 0.0001f);
	m_fTurnElapsed = 0.f;

	_float3 rad =
	{
		D3DXToRadian(vTarget.x),
		D3DXToRadian(vTarget.y),
		D3DXToRadian(vTarget.z)
	};

	D3DXQUATERNION qWorldTarget;
	D3DXQuaternionRotationYawPitchRoll(&qWorldTarget,
		rad.y,
		rad.x,
		rad.z);
	D3DXQuaternionNormalize(&qWorldTarget, &qWorldTarget);

	if (m_pParent)
	{
		D3DXQUATERNION qInvParent;
		D3DXQuaternionInverse(&qInvParent, &m_pParent->m_WorldQuaternion);
		m_qTurnTarget = qInvParent * qWorldTarget;
	}
	else
	{
		m_qTurnTarget = qWorldTarget;
	}

	D3DXQuaternionNormalize(&m_qTurnTarget, &m_qTurnTarget);
}

void CTransform::Do_Spin_World(const _float3& deltaDeg, const _float duration)
{
	// 라디안으로 변환
	m_vSpinDelta.x = D3DXToRadian(deltaDeg.x);
	m_vSpinDelta.y = D3DXToRadian(deltaDeg.y);
	m_vSpinDelta.z = D3DXToRadian(deltaDeg.z);

	m_fSpinTime = max(duration, 0.0001f);
	m_fSpinAcc = 0.f;

	// 초당 속도
	m_vSpinSpeed = m_vSpinDelta / m_fSpinTime;

	// ‘스핀’ 모드 ON
	m_bSpin = true;
	m_bTurning = false;      // 기존 SLERP 모드는 꺼 둡니다
}

void CTransform::Do_Move_Local(const _float3& vTarget, const _float duration)
{
	m_bMoving = true;
	m_vMoveStartPos = Get_State(STATE::LOCALPOS);
	m_vMoveTargetPos = vTarget;
	m_fMoveDuration = max(duration, 0.0001f);
	m_fMoveElapsed = 0.f;
}

void CTransform::Do_Turn_Local(const _float3& vTarget, const _float duration)
{
	m_bTurning = true;
	m_qTurnStart = m_Quaternion;
	m_fTurnDuration = max(duration, 0.0001f);
	m_fTurnElapsed = 0.f;

	// Degree to Radian 변환
	_float3 vTargetRad =
	{
		D3DXToRadian(vTarget.x),
		D3DXToRadian(vTarget.y),
		D3DXToRadian(vTarget.z)
	};

	// 목표 회전을 쿼터니언으로 변환
	D3DXQuaternionRotationYawPitchRoll
	(
		&m_qTurnTarget,
		vTargetRad.y,  // Yaw
		vTargetRad.x,  // Pitch
		vTargetRad.z   // Roll
	);

	D3DXQuaternionNormalize(&m_qTurnTarget, &m_qTurnTarget);
}

void CTransform::Do_Scale(const _float3& vTarget, const _float duration)
{
	m_bScaling = true;
	m_vScalingStartSize = Get_State(STATE::SCALE);
	m_vScalingTargetSize = vTarget;
	m_fScalingDuration = max(duration, 0.0001f);
	m_fScalingElapsed = 0.f;
}

void CTransform::Stop_Do()
{
	m_bMoving = false;
	m_bScaling = false;
	m_bTurning = false;
	m_bSpin = false;
}

void CTransform::Obital_Target(const _float3& vTarget, const _float Distance, _float* CameraAngle, _float fTimeDelta)
{
	//	_float3 Distance = vTarget - _float3(0.f, 0.f, 10.f);
	//
	//	_float4x4 rotmat{};
	//	D3DXMatrixIdentity(&rotmat);
	//	_float3 vUp = _float3(0.f, 1.f, 0.f);
	//	D3DXMatrixRotationAxis(&rotmat, &vUp, (90.f));
	//	//D3DXMatrixRotationY(&rotmat, D3DXToRadian(90.f));
	//	_float3 rotatedPos{};
	//	D3DXVec3TransformCoord(&rotatedPos, &Distance, &rotmat);
	//	Set_State(STATE::POSITION, rotatedPos);

		//크자이공부
	_float4x4 matTrans{}, matObital{};
	_float3 vPos = Get_State(STATE::POSITION);
	D3DXMatrixTranslation(&matTrans, vTarget.x - vPos.x, vPos.y, vPos.z - vTarget.z);

	if (*CameraAngle < D3DXToRadian(90.f)) {
		*CameraAngle += D3DXToRadian(15.f) * fTimeDelta;
	}
	else
		*CameraAngle = D3DXToRadian(90.f);
	D3DXMatrixRotationY(&matObital, *CameraAngle);

	_float4x4 matWorld = matTrans * matObital;
	Set_World_Matrix(matWorld);


	//_float3 vOffset = Get_State(STATE::POSITION) - vTarget;

	//// 2. offset을 회전
	//D3DXMATRIX matRot;
	//if (*CameraAngle < D3DXToRadian(90.f)) {
	//	*CameraAngle += D3DXToRadian(15.f) * fTimeDelta;
	//}
	//else
	//	*CameraAngle = D3DXToRadian(90.f);
	//D3DXMatrixRotationY(&matRot, *CameraAngle);
	//_float3 vRotatedOffset;
	//D3DXVec3TransformCoord(&vRotatedOffset, &vOffset, &matRot);

	//// 3. 회전된 offset을 플레이어 위치에 더함
	//_float3 vFinalPos = vTarget + vRotatedOffset;

	//// 4. 위치 적용
	//Set_State(STATE::POSITION, vFinalPos);
	////각도를 저장해서 90도가 될 때까지 특정 속도로 회전.

}

void CTransform::Update_World()
{
	if (nullptr != m_pParent)
		m_pParent->Update_World();

	

	_float4x4 matScale;
	D3DXMatrixScaling(&matScale, m_LocalScale.x, m_LocalScale.y, m_LocalScale.z);

	_float4x4 matRotation;
	D3DXQUATERNION quat = m_Quaternion;
	D3DXMatrixRotationQuaternion(&matRotation, &quat);

	_float4x4 matTranslation;
	D3DXMatrixTranslation(&matTranslation, m_Position.x, m_Position.y, m_Position.z);

	m_WorldMatrix = matScale * matRotation * matTranslation;

	if (m_pParent)
		m_WorldMatrix *= m_pParent->m_WorldMatrix;

	m_WorldPos = _float3(m_WorldMatrix._41, m_WorldMatrix._42, m_WorldMatrix._43);

	D3DXVECTOR3 dummyScale, dummyTranslation;
	D3DXQUATERNION worldQuat;
	D3DXMatrixDecompose(&dummyScale, &worldQuat, &dummyTranslation, &m_WorldMatrix);

	D3DXMatrixDecompose(&dummyScale, &m_WorldQuaternion, &dummyTranslation, &m_WorldMatrix);
	D3DXQuaternionNormalize(&m_WorldQuaternion, &m_WorldQuaternion);

	D3DXMATRIX rotMat;
	D3DXMatrixRotationQuaternion(&rotMat, &m_WorldQuaternion);

	_float pitch = asinf(-rotMat._32);
	_float yaw = atan2f(rotMat._31, rotMat._33);
	_float roll = atan2f(rotMat._12, rotMat._22);

	auto Normalize360 = [](float deg)
		{
			deg = D3DXToDegree(deg);
			if (deg < 0.f) deg += 360.f;
			return deg;
		};

	m_WorldEulerAngles = _float3
	(
		Normalize360(pitch),
		Normalize360(yaw),
		Normalize360(roll)
	);

	Update_Direction();
}

void CTransform::Update_Direction()
{
	_float4x4 rotMatrix;
	D3DXQUATERNION quat = m_WorldQuaternion;
	D3DXMatrixRotationQuaternion(&rotMatrix, &quat);

	const D3DXVECTOR3 forward(0.f, 0.f, 1.f);
	const D3DXVECTOR3 up(0.f, 1.f, 0.f);
	const D3DXVECTOR3 right(1.f, 0.f, 0.f);

	D3DXVECTOR3 n_fwd, n_up, n_right;
	D3DXVec3TransformNormal(&n_fwd, &forward, &rotMatrix);
	D3DXVec3TransformNormal(&n_up, &up, &rotMatrix);
	D3DXVec3TransformNormal(&n_right, &right, &rotMatrix);

	m_Directions.forward = _float3(n_fwd);
	m_Directions.up = _float3(n_up);
	m_Directions.right = _float3(n_right);

	m_Directions.back = -m_Directions.forward;
	m_Directions.down = -m_Directions.up;
	m_Directions.left = -m_Directions.right;
}


void CTransform::Bind_Matrix(_bool doUpdte)
{
	Update_World();

	if (doUpdte)
	{

		if (m_bMoving)
		{
			m_fMoveElapsed += m_fTimeDelta;

			_float t = m_fMoveElapsed / m_fMoveDuration;
			t = min(t, 1.f);

			_float3 newPos = m_vMoveStartPos + (m_vMoveTargetPos - m_vMoveStartPos) * t;
			m_Position = newPos;

			if (t >= 1.f)
				m_bMoving = false;
		}

		if (m_bTurning)
		{
			m_fTurnElapsed += m_fTimeDelta;

			_float t = m_fTurnElapsed / m_fTurnDuration;
			t = min(t, 1.f);

			// SLERP 보간
			D3DXQUATERNION qInterp;
			D3DXQuaternionSlerp(&qInterp, &m_qTurnStart, &m_qTurnTarget, t);
			D3DXQuaternionNormalize(&qInterp, &qInterp);
			m_Quaternion = qInterp;

			if (t >= 1.f)
				m_bTurning = false;
		}

		if (m_bSpin)
		{
			// 이번 프레임이 얼마만큼의 회전을 소화할지
			m_fTimeDelta = min(m_fTimeDelta, m_fSpinTime - m_fSpinAcc);

			// 각 축마다 이번 프레임 회전량(rad)
			_float3 stepRad = m_vSpinSpeed * m_fTimeDelta;

			// 프레임 회전 쿼터니언
			D3DXQUATERNION qStep;
			D3DXQuaternionRotationYawPitchRoll(
				&qStep,
				stepRad.y,   // yaw (Y)
				stepRad.x,   // pitch (X)
				stepRad.z);  // roll (Z)

			// 월드 기준 회전: qNew = qCurrent * qStep
			m_Quaternion = m_Quaternion * qStep;
			D3DXQuaternionNormalize(&m_Quaternion, &m_Quaternion);

			m_fSpinAcc += m_fTimeDelta;
			if (m_fSpinAcc >= m_fSpinTime)
				m_bSpin = false;                // 완료
		}
		if (m_bScaling)
		{
			m_fScalingElapsed += m_fTimeDelta;

			_float t = m_fScalingElapsed / m_fScalingDuration;
			t = min(t, 1.f);

			_float3 newSize = m_vScalingStartSize + (m_vScalingTargetSize - m_vScalingStartSize) * t;
			m_LocalScale = newSize;

			if (t >= 1.f)
				m_bScaling = false;
		}
	}

	m_pGraphic_Device->SetTransform(D3DTS_WORLD, &m_WorldMatrix);
}

void CTransform::Free()
{
	__super::Free();

	if (m_pParent)
		Safe_Release(m_pParent);
}