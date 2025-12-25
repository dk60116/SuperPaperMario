#pragma once

#include "ModularCreature.h"

BEGIN(Engine)
class CTransform;
class CVIBuffer_Rect;
class CTexture;
class CScreenToTexture;
END

BEGIN(Client)

typedef struct tagPlayerInfo
{

}PLAYER_INFO;

class CMario final : public CModularCreature
{
public:
	enum ViewMode { XView, ZView };
	enum MarioBodyParts { Arm_Right, Hand_Right, Foot_Right, Body, Head, Foot_Left, Arm_Left, Hand_Left, Face, BodyPart_Count };
	enum MairoParts_Damage { Arm_Right_Damage, Hand_Right_Damage, Foot_Right_Damage, Head_Damage, Body_Damage, Foot_Left_Damage, Arm_Left_Damage, Hand_Left_Damage, Face_Damage, BodyPart_Count_Damage };
	enum MarioStates { Idle, Look_Right, Look_Forward, Turn_Left, IsGround, IsLand, Turn_Right, Jump_Start, Jumping, Jump_AddForce, Crouch, State_Count, CamTurnStart, CameraTurning, CamTurnHalf, CamTurnQuater, CamTurnFinal, CamTurn_End, CamTurn_Fall, Attacked, Damaged, Invincible, ForceMove};

public:
	typedef struct MarioPartDesc
	{
		MarioBodyParts ePartType;     // 파트 타입 (enum)
		_wstring  wstrPartName;       // 파트 이름 (TEXT 매크로 쓸 거면 std::wstring)
		_float3   vOffset;            // 파트 오프셋 좌표
	}MARIO_PARTDESC;

	typedef struct MarioMoveParticle
	{
		wstring name = L"";
		_bool enable = false;
		_float duration = 0.3f;
		CTransform* parent = nullptr;
		vector<CTransform*> transform = {};
		vector<CVIBuffer_Rect*> rect = {};
		CTexture* texture = nullptr;
	}MARIO_PARTICLE;

	typedef struct tagMarioDesc : public CModularCreature::MODULAR_DESC
	{
		vector<MARIO_PARTDESC> vecPartsDesc;
	}MARIO_DESC;

private:
	CMario(LPDIRECT3DDEVICE9 pGraphic_Device);
	CMario(const CMario& Prototype);
	virtual ~CMario() = default;

private:
	LEVEL m_eLevel = { LEVEL::LEVEL_END };
public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg = nullptr) override;
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

	virtual void On_Collision_Enter(CCollider* pOther);
	virtual void On_Collision_Stay(CCollider* pOther);
	virtual void On_Collision_Exit(CCollider* pOther);

public:
	CTransform* Get_Transform();
	const _uint Get_Coin() const;
	const _uint Get_Score() const;
	const _uint Get_Hp() const;
	const _uint Get_MaxHp() const;
	const _bool Is_Jumping() const;
	const _bool Is_Platform() const;

	CPhysics* Get_Physics() const;

	void Get_Damage(_uint iDamage, _bool isRight);
	void Transform_To_Collider();

#pragma region PhysX
	virtual void On_Collision_Enter(CGameObject* pOther);
	virtual void On_Collision_Stay(CGameObject* pOther);
	virtual void On_Collision_Exit(CGameObject* pOther);
	virtual void On_Overlap_Enter(CGameObject* pOther);;
	virtual void On_Overlap_Stay(CGameObject* pOther);
	virtual void On_Overlap_Exit(CGameObject* pOther);
	virtual void On_Collision_Enter(CGameObject* pOther, const _float3& vPush);
	virtual void On_Collision_Stay(CGameObject* pOther, const _float3& vPush);
#pragma endregion

private:
	void Update_Controle(_float fTimeDelta);
	void Update_CamParent(_float fTimeDelta);
	void Update_Combat(_float fTimeDelta);
	void Update_Particle(_float fTimeDelta);

	void Render_Particle();

private:
#pragma region Stat
	_uint m_iCoin = {};
	_uint m_iScore = {};
	_uint m_iHp = {};
	_uint m_iMaxHp = {};
	_float m_fGage = {};
	_float m_fSkillBarTime = {};
#pragma endregion

	
	_float m_fFlatformTime = { 0.2f };
	_bool m_IsJumpFlatform = { false };
	_float4x4 m_IsElevatorMatrix = {};
private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components(MARIO_DESC* eMarioDesc);
	void Handle_JumpFlatform(const _float fBlockTop, const _float3 vVelocity);
	void RotateY90();
	
private:
	void Play_Effect(wstring name);
	void Stop_Effect(wstring name);

private:
	_float3 m_vMoveDir = _float3(0.f, 0.f, 0.f), m_vPrevDirection = _float3(0.f, 0.f, 0.f);
	_float m_fAccelerationX = 0.f, m_fAccelerationZ = 0.f;

	_float m_fAccelPower = 0.1f;
	_float m_fBreakPower = 0.3f;
	_float m_fAccelLimit = 0.06f;
	_float m_fTimeDelta = 0.f;
	_float m_fTurnSpeed = 7.f;
	_float m_fJumpPower = 6.f;

	map<_int, _bool> m_mStateMap = {};
	map<_int, _bool> m_mPrevStateMap = {}; 

	ViewMode m_eViewMode = XView;

	_float m_fTurnStartTargetTime = 0.75f, m_fTurnStartTime = 0.f;
	_float m_fTurnEndTime = 0.f; _float m_fTurnEndTargetTime = 1.f;
	_float m_fTurnFallTime = 0.f; _float m_fTurnFallTargetTime = 1.f;
	_float m_fTurnTargetTime = 1.f, m_fRectTurnTime = 0.f;
	_float m_fDamagedTime = 0.f, m_fDamagedTargetTimed = 0.5f;
	_float m_fInvincibleTime = 0.f, m_fInvincibleTargetTimed = 1.f;
	_float m_fTickTime = 0.f;
	_bool m_bAlpha = false;
	_float m_fDamagedGroundY = 0.f;
	_bool m_bDamagePushRight;

	map<wstring, MARIO_PARTICLE> m_mMoveEffectList = {};
	CTexture* m_pParticleTex = nullptr;

private:
	CScreenToTexture* m_pSTT = nullptr;
	CTransform* m_pTurnTransform = nullptr;
	CTransform* m_pTurnTransform_Black = nullptr;
	CVIBuffer_Rect* m_pTurnRect = nullptr;
	CVIBuffer_Rect* m_pTurnRect_Black = nullptr;

	IDirect3DTexture9* m_pTurnTexture = nullptr;
	IDirect3DTexture9* m_pTurnTexture_NoneMario = nullptr;
	IDirect3DTexture9* m_pTurnTexture_Final = nullptr;

	CTransform* m_pTurnFrameTransform = nullptr;
	CVIBuffer_Rect* m_pTurnFrameRect = nullptr;
	class CTexture* m_pTurnFrameTexture = nullptr;

	class CCameraParent* m_pCamParent = nullptr;

	_float3 m_vFrameOrgSize = {};

	_float m_fPrevGroundHeight = 0.f;
	_float m_fRunEffectRepeat = 0.2f, m_fRunEffectCrt = 0.f;

	_float m_fForceMoveTime = 0.f, m_fForceMoveTargetTime = 0.f;

	class CClientInstance* m_pClientInstance = { nullptr };
public:
	void ForceMovePlayer(_float3 target, _float duration, wstring animation = L"Run");
	LEVEL Get_Level() { return m_eLevel; }
public:
	static CMario* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;

	HRESULT ScreenCaptureBind(IDirect3DTexture9** _targetTex);
};

END