#pragma once
#include "GameObject.h"
#include "ElevatorSpot.h"
#include "Elevator.h"


BEGIN(Client)
class CElevatorGroup final : public Engine::CGameObject
{
public:
	typedef struct tagElvatorGroupDesc : public BASE_DESC
	{
		_float3 vStartPos;
		_float fRotationTime;
		vector<pair<_float3, CElevator::ROTATE_TYPE>> vElevatorInfos;
		vector<_float3> vElevatorSpotInfos;
	}ELEVATORGROUP_DESC;

private:
	explicit CElevatorGroup(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CElevatorGroup(const CElevatorGroup& Prototype);
	virtual ~CElevatorGroup() = default;


#pragma region GET_SET
public:
	const _bool Get_PossibleSync() const;
	const _bool Is_Ride() const;
#pragma endregion

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void Sync_Elevator(CTransform* pTransform);
	void Execute_Elevator(_uint iIdx);
	void GetOff_Elevator();

private:
	vector<CElevator*> m_ElevatorGroups = { };
	CElevatorSpot*     m_ElevatorSpots[2] = {}; // 시작과 끝.

	CTransform* m_pRideTransform = { nullptr };
	_bool m_IsPossible_Sync = { false };
	_uint m_iElevatorCount = {};
	_uint m_iCurrentIdx = {}; // 현재 엘리베이터 몇번째 인덱스에 닿았는지?
	_uint m_iElevatorEnd = {}; // 몇번째 엘리베이터가 끝인지?
	_float m_fRotationTime = {}; // 한바퀴에 대한 회전 시간 => 끝나면 
	_float m_fCurrentTime = {}; // 한바퀴에 대한 회전 현재 시간 => 끝나면 

	_bool m_IsRide = { false };

private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Child_Objects(ELEVATORGROUP_DESC* pDesc);

public:
	static CElevatorGroup* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
