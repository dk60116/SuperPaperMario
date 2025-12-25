#pragma once
//#include "Client_Defines.h"
#include "UIObject.h"
#include "PlayerCoinFont.h"

BEGIN(Engine)
class CVIBuffer_Rect;
class CTransform;
class CTexture;
END

BEGIN(Client)
class CPlayerCoinUI final : public CUIObject
{
public:
	typedef struct tagPlayerCoinUIDesc
	{
		LEVEL eLevel;
	}PLAYERCOINUI_DESC;

private:
	explicit CPlayerCoinUI(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CPlayerCoinUI(const CPlayerCoinUI& Prototype);
	virtual ~CPlayerCoinUI() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	/* 멤버 변수를 직접 들고 있을 때 */
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	CPlayerCoinFont* m_pPlayerCoinFont = { nullptr };

private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components(PLAYERCOINUI_DESC* pDesc);
	HRESULT Ready_Child_Objects(PLAYERCOINUI_DESC* pDesc);
	void OnRenderState();
	void OffRenderState();

public:
	static CPlayerCoinUI* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END

