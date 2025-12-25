#pragma once
//#include "Client_Defines.h"
#include "UIObject.h"
#include "PlayerHpFont.h"

BEGIN(Engine)
class CVIBuffer_Rect;
class CTransform;
class CTexture;
END

BEGIN(Client)
class CPlayerHPUI final : public CUIObject
{
public:
	typedef struct tagPlayerHPUIDesc
	{
		LEVEL eLevel;
	}PLAYERHPUI_DESC;
private:
	explicit CPlayerHPUI(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CPlayerHPUI(const CPlayerHPUI& Prototype);
	virtual ~CPlayerHPUI() = default;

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
	CPlayerHPFont* m_pPlayerHpFont = { nullptr };

private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components(PLAYERHPUI_DESC* pPlayerHPUIDesc);
	HRESULT Ready_Child_Objects(PLAYERHPUI_DESC* pDesc);
	void OnRenderState();
	void OffRenderState();

public:
	static CPlayerHPUI* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END

