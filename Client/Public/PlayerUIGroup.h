#pragma once
#include "UIObject.h"
#include "PlayerCoinUI.h"
#include "PlayerHPUI.h"
#include "PlayerScoreUI.h"

BEGIN(Engine)
class CVIBuffer_Rect;
class CTransform;
class CTexture;
END

BEGIN(Client)
class CPlayerUIGroup final : public CUIObject
{
public:
	typedef struct tagPlayerHPUIDesc
	{
		LEVEL eLevel;
	}PLAYERUIGROUP_DESC;
private:
	explicit CPlayerUIGroup(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CPlayerUIGroup(const CPlayerUIGroup& Prototype);
	virtual ~CPlayerUIGroup() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CPlayerCoinUI* m_pPlayerCoinUI = { nullptr };
	CPlayerHPUI*   m_pPlayerHPUI = { nullptr };
	CPlayerScoreUI* m_pPlayerScoreUI = { nullptr };

private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components();
	HRESULT Ready_Child_Objects(PLAYERUIGROUP_DESC* pDesc);

public:
	static CPlayerUIGroup* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END

