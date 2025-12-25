#pragma once
#include "GameObject.h"
#include "UIObject.h"

BEGIN(Engine)
class CVIBuffer_Rect;
class CTransform;
class CTexture;
END

BEGIN(Client)
class CPlayerScoreFont final : public CUIObject
{
public:
	typedef struct tagPlayerScoreFontDesc : public BASE_DESC
	{
		class CMario* pPlayer;
		_uint iScore;
	}PLAYERSCOREFONT_DESC;

private:
	explicit CPlayerScoreFont(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CPlayerScoreFont(const CPlayerScoreFont& Prototype);
	virtual ~CPlayerScoreFont() = default;

#pragma region Get_Set
public:
	void Set_Score(_uint iScore);
#pragma endregion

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
	_uint m_iNumbers[7] = {};
	_uint m_iScore = {};
	

private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components(PLAYERSCOREFONT_DESC* pPlayerHPUIDesc);
	void OnRenderState();
	void OffRenderState();

public:
	static CPlayerScoreFont* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END

