#pragma once
class CEffect_Star : public CEffectObject
{
public:
	typedef struct tagStarInfo :public CEffectObject::EFFECT_INFO{
		LEVEL eLevel;
	}STAR_INFO;
private:
	CEffect_Star(LPDIRECT3DDEVICE9 pGraphic_Device);
	CEffect_Star(const CEffect_Star& Prototype);
	virtual ~CEffect_Star() = default;

public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);
	virtual HRESULT Render();


	virtual void Reset_Effects(const _float3 vPos);

	/*void SetUp_RenderState();
	void ReSet_RenderState();*/
public:
	HRESULT Ready_Components(void* pArg);


private:
	_float m_fLiveTime = {};
	_bool m_IsHalf = { false };
	_float m_fSize = {};
public:
	static CEffect_Star* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	CEffectObject* Clone(void* pArg) override;
	virtual void Free() override;
};

