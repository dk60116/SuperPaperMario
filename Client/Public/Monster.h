#pragma once


BEGIN(Client)
class CMonster abstract : public CModularCreature
{
public:
	typedef struct tagEventBlockInfo
	{
		class CCollider* pCollider;
		AABB aabb;
	}EVENT_BLOCK_INFO;

protected:
	enum class MOVE { MOVE, STOP, MOVE_END };

protected:
	CMonster(LPDIRECT3DDEVICE9 pGraphic_Device);
	CMonster(const CMonster& Prototype);
	virtual ~CMonster() = default;

public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);
	virtual HRESULT Render();

#pragma region 2D
public:
	virtual void On_Collision_Enter(CCollider* pOther);
	virtual void On_Collision_Stay(CCollider* pOther);
	virtual void On_Collision_Exit(CCollider* pOther);
#pragma endregion




public:
	virtual void On_Collision_Enter(CGameObject* pOther, const _float3& vPush) override;
	virtual void On_Collision_Stay(CGameObject* pOther, const _float3& vPush) override;
	virtual void On_Collision_Exit(CGameObject* pOther, const _float3& vPush) override;
public:
	const _bool IsDead() const;
	virtual void Get_Damaged(const _uint damage);
	virtual void Move(_float fTimeDelta);
	void Damage_With_Effect(_float3 PlayerPos, _float3 MyPos, const _uint Damage = 0);

	void Event_Block_DownCast(void* pArg); // 해당 Block의 Collider 정보가 필요. 

protected:
	_int m_iHp = { 1 };
	_float m_fDeadTime = {};
	_float m_fDeadLimit = { 0.7f };
	_float m_fChangeDirTime = {};
	MOVE m_eMoveDir = { MOVE::MOVE_END };
	_bool m_IsOrtho = { true };
	_float m_fMoveAngle = {};
	_float m_fTimeDelta = {};
public:
	virtual void Destroy() override;
	virtual void Free() override;
};

END