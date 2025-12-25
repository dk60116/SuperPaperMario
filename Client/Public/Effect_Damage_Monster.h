#pragma once
class CEffect_Damage_Monster : public CEffectObject
{
public:
	typedef struct tagEffect_Damage_PlayerInfo :public CEffectObject::EFFECT_INFO{
		LEVEL eLevel;
	}DAMAGE_PLAYER_INFO;
private:
	CEffect_Damage_Monster(LPDIRECT3DDEVICE9 pGraphic_Device);
	CEffect_Damage_Monster(const CEffect_Damage_Monster& Prototype);
	virtual ~CEffect_Damage_Monster() = default;

public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);
	virtual HRESULT Render();

	virtual void Reset_Effects(const _float3 vPos);

	void SetUp_RenderState();
	void ReSet_RenderState();
public:
	HRESULT Ready_Components(void* pArg);
	class CTexture* m_pFontTextureCom = { nullptr };
	class CTransform* m_pFontTransformCom = { nullptr };
private:
	_float m_fLiveTime = {};
	_bool m_IsHalf = { false };
	_float3 m_fSize = {};
public:
	static CEffect_Damage_Monster* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	CEffectObject* Clone(void* pArg) override;
	virtual void Free() override;
};

