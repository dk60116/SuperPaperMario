#pragma once
class CEffect_Monster_Dead : public CEffectObject
{
public:
	typedef struct tagDustInfo :public CEffectObject::EFFECT_INFO{
		LEVEL eLevel;
	}DUST_INFO;
private:
	CEffect_Monster_Dead(LPDIRECT3DDEVICE9 pGraphic_Device);
	CEffect_Monster_Dead(const CEffect_Monster_Dead& Prototype);
	virtual ~CEffect_Monster_Dead() = default;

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


private:
	_float m_fLiveTime = {};
public:
	static CEffect_Monster_Dead* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	CEffectObject* Clone(void* pArg) override;
	virtual void Free() override;
};

