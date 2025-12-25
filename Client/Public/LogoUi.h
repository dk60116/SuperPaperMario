#pragma once
class CLogoUi : public CUIObject
{
public:
	typedef struct tagLogoUiDesc : public BASE_DESC
	{
		_wstring strTextureTag = TEXT("");
		_float2 size;
		_float2 start_pos;
		_float2 end_pos;
		_float flight_time;
	}tagLogoUiDesc;

private:
	explicit CLogoUi(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CLogoUi(const CLogoUi& Prototype);
	virtual ~CLogoUi() = default;
public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
public:
	CVIBuffer_Fade* m_pVIBufferCom = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };

private:
	HRESULT Ready_Components(_wstring _textureTage);
	HRESULT Initialize_Components();
	_float2 start = {};
	_float2 end = {};

	float time = 0.0f;
	float flightTime = 1.0f;
	float gravity = -980.0f;
	float vx;
	float vy;
	_float2 pos;
	bool isDone = false;

public:
	static CLogoUi* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

