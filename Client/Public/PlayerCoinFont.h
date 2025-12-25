#pragma once
//#include "Client_Defines.h"
#include "UIObject.h"

BEGIN(Engine)
class CVIBuffer_Rect;
class CTransform;
class CTexture;
END



BEGIN(Client)
class CPlayerCoinFont final : public CUIObject
{
public:
	typedef struct tagPlayerCoinFontDesc : public BASE_DESC
	{
		class CMario* pPlayer;
		_uint iCoin;
	}PLAYERCOINFONT_DESC;

private:
	explicit CPlayerCoinFont(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CPlayerCoinFont(const CPlayerCoinFont& Prototype);
	virtual ~CPlayerCoinFont() = default;

#pragma region Get_Set
public:
	void Set_Coin(_uint iCoin);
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
	class CMario* m_pPlayer = { nullptr };
	_uint m_iNumbers[4] = {};
	_uint m_iCoin = {};
	

private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components(PLAYERCOINFONT_DESC* pPlayerHPUIDesc);
	void OnRenderState();
	void OffRenderState();

public:
	static CPlayerCoinFont* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END

