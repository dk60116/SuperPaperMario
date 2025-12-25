#pragma once
//#include "Client_Defines.h"
#include "UIObject.h"
#include "PlayerScoreFont.h"

BEGIN(Engine)
class CVIBuffer_Rect;
class CTransform;
class CTexture;
END

BEGIN(Client)
class CPlayerScoreUI final : public CUIObject
{
public:
	typedef struct tagPlayerScoreUIDesc
	{
		LEVEL eLevel;
	}PLAYERSCOREUI_DESC;

private:
	explicit CPlayerScoreUI(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CPlayerScoreUI(const CPlayerScoreUI& Prototype);
	virtual ~CPlayerScoreUI() = default;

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
	CPlayerScoreFont* m_pPlayerScoreFont = { nullptr };

private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components(PLAYERSCOREUI_DESC* pDesc);
	HRESULT Ready_Child_Objects(PLAYERSCOREUI_DESC* pDesc);
	void OnRenderState();
	void OffRenderState();

public:
	static CPlayerScoreUI* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END

