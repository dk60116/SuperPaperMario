#pragma once
#include "Component.h"

BEGIN(Engine)
class ENGINE_DLL CTransform final : public CComponent
{
public:
	typedef struct tagTransformDesc
	{
		_float fSpeedPerSec;
		_float fRotationPerSec;
	}TRANSFORM_DESC;

	typedef struct tagTransformDirections
	{
		_float3 forward = { 0.f, 0.f, 0.f };
		_float3 back = { 0.f, 0.f, 0.f };
		_float3 left = { 0.f, 0.f, 0.f };
		_float3 right = { 0.f, 0.f, 0.f };
		_float3 up = { 0.f, 0.f, 0.f };
		_float3 down = { 0.f, 0.f, 0.f };
	}TRANSFORM_DIR;

#pragma region GetSet
public:
	// State 설정 및 가져오기. RIGHT, UP, LOOK, POS
	_float3 Get_State(const STATE& eState) const;

	void Set_State(const STATE& eState, _float3 vState);

	void Set_Parent(CTransform* pTarget);

	_float3 Get_Scaled() const
	{
		_float3 vRight, vUp, vLook;
		vRight = Get_State(STATE::RIGHT);
		vUp = Get_State(STATE::UP);
		vLook = Get_State(STATE::LOOK);

		return {
			D3DXVec3Length(&vRight)
			, D3DXVec3Length(&vUp)
			, D3DXVec3Length(&vLook) };
	}

	const _float4x4* Get_WorldMatrix()
	{
		return &m_WorldMatrix;
	}

	void Set_World_Matrix(const _float4x4& matrix)
	{
		m_WorldMatrix = matrix;
	}

	const _float4x4* Get_WorldMatrix_Inverse();

public:
	void Set_Position(const _float3 pos);
	void Set_PositionX(const _float value);
	void Set_PositionY(const _float value);
	void Set_PositionZ(const _float value);

	void Set_Rotation(_float3 rot);
	void Set_RotationX(_float value);
	void Set_RotationY(_float value);
	void Set_RotationZ(_float value);

	void Set_Scale(_float3 scale);
	void Set_ScaleX(_float value);
	void Set_ScaleY(_float value);
	void Set_ScaleZ(_float value);

	void Add_Position(_float3 direction);
	void Add_Rotation(_float3 angle);

	void Go_Straight(_float fTimeDelta);
	void Go_Backward(_float fTimeDelta);
	void Go_Right(_float fTimeDelta);
	void Go_Left(_float fTimeDelta);
	void Go_Up(_float fTimeDelta);
	void Go_Down(_float fTimeDelta);

	void Look_At(const _float3& vTarget);
	void Move_To(const _float3& vTarget, const _float& fLimitRange, _float fTimeDelta);

	void Rotation(const _float3& vAxis, const _float fRadian);
	void Rotation(const _float& _pitch, const _float& _yaw, const _float& _roll);
	void Turn(const _float3& vAxis, _float fTimeDelta);
	void Scaling(_float fScaleX, _float fScaleY, _float fScaleZ);

	void Do_Move_World(const _float3& vTarget, const _float duration);
	void Do_Turn_World(const _float3& vTarget, const _float duration);
	void Do_Spin_World(const _float3& deltaDeg, const _float duration);
	void Do_Move_Local(const _float3& vTarget, const _float duration);
	void Do_Turn_Local(const _float3& vTarget, const _float duration);
	void Do_Scale(const _float3& vTarget, const _float duration);

	void Stop_Do();

	void Obital_Target(const _float3& vTarget, const _float Distance, _float* CameraAngle, _float fTimeDelta);
public:
	// Graphic Device에 월드행렬 적용
	void Update_World();
	void Update_Direction();
	void Bind_Matrix(_bool doUpdate = true);

private:
	explicit CTransform(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CTransform(const CTransform& Prototype);
	virtual ~CTransform() = default;

public:
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.

public:
	void Bind_Timer(const _float fTImeDelta);
	bool IsNotTurning() const
	{
		return !m_bTurning;
	}
private:
	_float3 m_Position, m_EulerAngles, m_LocalScale;
	_float3 m_WorldPos, m_WorldEulerAngles;
	D3DXQUATERNION m_Quaternion, m_WorldQuaternion;
	_float4x4 m_WorldMatrix = {};
	_float4x4 m_WorldMatrixInverse = {};
	_float m_fSpeedPerSec = {};
	_float m_fRotationPerSec = {};
	CTransform* m_pParent = nullptr;
	list<CTransform*> m_lChildList;
	TRANSFORM_DIR m_Directions = {};
	_float3 m_vTurnAngleDelta = {};

public:
	static CTransform* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CComponent* Clone(void* pArg) override;
	virtual void Free() override;

private:
	_bool m_bMoving = false;
	_float3 m_vMoveStartPos = {};
	_float3 m_vMoveTargetPos = {};
	_float m_fMoveDuration = 0.f;
	_float m_fMoveElapsed = 0.f;

	_bool m_bTurning = false;
	_float m_fTurnDuration = 0.f;
	_float m_fTurnElapsed = 0.f;
	D3DXQUATERNION m_qTurnStart{};
	D3DXQUATERNION m_qTurnTarget{};

	_bool    m_bSpin = false;
	_float3 m_vSpinDelta = {};
	_float3 m_vSpinSpeed = {};
	_float   m_fSpinTime = 0.f;
	_float   m_fSpinAcc = 0.f;

	_bool m_bScaling = false;
	_float3 m_vScalingStartSize = {};
	_float3 m_vScalingTargetSize = {};
	_float m_fScalingDuration = 0.f;
	_float m_fScalingElapsed = 0.f;

	D3DXVECTOR3 m_vTurnAxis = {};     // 회전축
	_float      m_fTurnAngle = 0.f;

	_float m_fTimeDelta = 0.f;
};

END

