#pragma once

/* 게임오브젝트들의 부모가 되는 클래스 */

BEGIN(Engine)

class ENGINE_DLL CEffectObject abstract : public CGameObject
{
public:
	typedef struct tagEffectInfo{
		_float3 vPos = _float3(0.f, 0.f, 0.f);
	}EFFECT_INFO;

protected:
	explicit CEffectObject(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CEffectObject(const CEffectObject& Prototype);
	virtual ~CEffectObject() = default;

public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);
	virtual HRESULT Render();

	virtual void SetUp_RenderState();
	virtual void ReSet_RenderState();
	
	HRESULT Ready_DefaultComponent();


public:
	virtual void Reset_Effects(const _float3 vPos);
	void Billboard_Camera(class CTransform* pTransform);
protected:
	class CTransform* m_pTransformCom = { nullptr };
	class CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	class CTexture* m_pTextureCom = { nullptr };

	_float m_fPlayTime = {};
	_float m_fDeadTime = {};
	_uint m_iTextureIdx = { 0 };
public:
	CGameObject* Clone(void* pArg) PURE;
	virtual void Free() override;
};

END

