#pragma once

#include "ModularCreature.h"

BEGIN(Engine)
class CTransform;
class CVIBuffer_Rect;
class CTexture;
class CScreenToTexture;
END

BEGIN(Engine)

class COChunk final : public CModularCreature
{
public:
	enum OChunkBodyParts { Foot_Right, Foot_Left, Pelvis, Belly, Body, Tooth, Head, Jaw, EyeBrew_Left, EyeBrew_Right, Brow, Hand_Right, Hand_Left, BodyPart_Count };
	enum OChunkStates { Idle, Obserbe, Combat, Punch_Ready, Punch, Punch_FullCount, PunchDamage, TonadoPre, Tonado, PistolPre, PistolShoot, Shooted_L, Shooted_R, ShootReturn, Stun, Look_Right, Look_Forward, Turn_Left, IsGround, Turn_Right, Jump_Start, Jumping, Jump_AddForce, Crouch, Damaged, Dead, OChunkState_Count };
	enum MarioStatus { M_Fall };
	enum PlaySkill { Skill_Pistol, Skill_Tonado, Skill_Count };

public:
	typedef struct OChunkPartDescripition
	{
		OChunkBodyParts ePartType;     // 파트 타입 (enum)
		_wstring  wstrPartName;       // 파트 이름 (TEXT 매크로 쓸 거면 std::wstring)
		_float3   vOffset;            // 파트 오프셋 좌표
	}OCHUNK_PARTDESC;

	typedef struct OChunkSubPartDescription
	{
		_bool enable = true;
		CTransform* parent = nullptr;
		CTransform* transform = nullptr;
		CVIBuffer_Rect* rect = nullptr;
		CTexture* texture = nullptr;
	}SUBPART;

	typedef struct OChunkMoveParticle
	{
		wstring name = L"";
		_bool enable = false;
		_float duration = 0.3f;
		CTransform* parent = nullptr;
		vector<CTransform*> transform = {};
		vector<CVIBuffer_Rect*> rect = {};
		CTexture* texture = nullptr;
	}OCHUNK_PARTICLE;

	typedef struct tagOchunkDesc : public CModularCreature::MODULAR_DESC
	{
		vector<OCHUNK_PARTDESC> vecPartsDesc;
	}OCHUNK_DESC;

private:
	COChunk(LPDIRECT3DDEVICE9 pGraphic_Device);
	COChunk(const COChunk& Prototype);
	virtual ~COChunk() = default;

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
	const _uint Get_Hp() const;
	const _uint Get_MaxHp() const;
	const _bool Is_Jumping() const;

	void Get_Damage(_uint damage);
	void Transform_To_Collider();

#pragma region PhysX
	virtual void On_Collision_Enter(CGameObject* pOther);
	virtual void On_Collision_Stay(CGameObject* pOther);
	virtual void On_Collision_Exit(CGameObject* pOther);
	virtual void On_Overlap_Enter(CGameObject* pOther);;
	virtual void On_Overlap_Stay(CGameObject* pOther);
	virtual void On_Overlap_Exit(CGameObject* pOther);
#pragma endregion

private:
	void Update_Move(_float fTimeDelta);
	void Update_Turn(_float fTimeDelta);
	void Update_Combat(_float fTimeDelta);
	void Update_Skill(_float fTimeDelta);
	void Update_Mario(_float fTimeDelta);
	void Update_Tonado(_float fTimeDelta);
	void Update_Pistol(_float fTimeDelta);
	void Update_Stun(_float fTimeDelta);
	void Update_HitDelay(_float fTimeDelta);
	void Update_Dead(_float fTimeDelta);
	void Update_Particle(_float fTimeDelta);

	void Render_Particle();

private:
	void Play_Run();
	void Play_Punch();
	void Play_Skill();

private:
	_uint m_iHp = {};
	_uint m_iMaxHp = {};

	class CMario* m_pMario = nullptr;

private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components(OCHUNK_DESC* pOChunkDesc);

private:
	void Play_Effect(wstring name);
	void Stop_Effect(wstring name);

private:
	_float m_fPunchReadyTime = 0.f, m_fPunchTime = 0.f, m_fPunchCool = 2.f;
	_float m_fDmgTime = 0.f, m_fPunchDmgTargetTime = 0.2f;
	_float m_fCrouchTime = 0.f, m_fCrouchDmgTargetTime = 0.7f;
	_float m_fSkillTime = 0.f, m_fSkillCool = 2.5f;

	_float3 m_vMoveDir = _float3(0.f, 0.f, 0.f), m_vPrevDirection = _float3(0.f, 0.f, 0.f);
	_float m_fAccelerationX = 0.f, m_fAccelerationZ = 0.f;

	_float m_fMoveSpeed = 0.f;
	_float m_fRunSpeed = 1.5f, m_fTonadoSpeed = 3.f;
	_float m_fTonadoSpinSpeed = 10.f;
	_float m_fAccelLimit = 0.06f;
	_float m_fTimeDelta = 0.f;
	_float m_fTurnSpeed = 7.f;
	_float m_fJumpPower = 6.f;
	_float m_fObserbeDist = 1.5f;

	_float m_fTonadoTime = 0.f, m_fTonadoTargetTime = 0.5f;
	_float m_fTonadoPreTime = 0.f, m_fTonadoPreTargetTime = 0.f;
	_float m_fSpinTime = 0.f, m_fSpinTargetTime = 6.f;
	_float m_fTonado_CalcDirTime = 0.f, m_fTonado_CalcDirTarget = 0.5f;
	
	_float m_fPistolTime = 0.f, m_fPistolEndTime = 0.5f;
	_float m_fPistolShootTime = 0.f; _float m_fPistolStoolTargetTime = 1.f;
	_float m_fPistolMoveTime_L = 0.f, m_fPistolMoveTime_R = 0.f, m_fPistolMoveTarget = 0.5f;
	_bool m_bShootLeft = true;
	_float m_fPistolGoTime_L = 0.f, m_fPistolGoTime_R = 0.f;
	_float m_fPistolReutnTime_L = 0.f, m_fPistolReturnTime_R = 0.f;
	_float3 m_vOriginLHPos = {}, m_vOriginRHPos = {};
	_float m_fPistolFlyTime = 1.f;
	_float m_pPistolFlyDelay = 1.5f;
	_float m_fPistolReturnTimne = 0.f;

	_float m_fStunTime = 0.f, m_fStunTargetTime = 3.f;
	_float m_fHitTime = 0.f, m_fHitTargetTime = 1.f;

	_float m_fDeadTime = 0.f, m_fDeadTargetTime = 3.f;

	_uint m_iPunchCount = 0;
	_uint m_iSkillIndex = 0;

	_float m_fTonadoDirX = 0.f;

	map<_int, _bool> m_mStateMap = {};
	map<_int, _bool> m_mPrevStateMap = {};

	map<_int, _bool> m_mMarioStateMap = {};
	map<_int, _bool> m_mMarioPrevStateMap = {};

	map<wstring, OCHUNK_PARTICLE> m_mCombatEffectList = {};
	CTexture* m_pParticleTex = nullptr;

	PlaySkill m_ePlaySkill = Skill_Tonado;

	_bool m_bNotAction = false;

private:
	map<wstring, class CCollider*> m_mPartsColliders = {};

public:
	static COChunk* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END

