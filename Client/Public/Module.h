#pragma once

#include "Component.h"

BEGIN(Engine)
class CVIBuffer_ColorRect;
class CTexture;
class CTransform;
END


BEGIN(Client)
class CModule final : public CComponent
{
public:
	typedef struct tagModuleDesc
	{
		class CModularCreature* parent;
		_float fSpeedPerSec;
		_float fRotationPerSec;
		_uint iPart;
		_wstring strName;
		CTransform* transform;
		CVIBuffer_ColorRect* buffer;
		CTexture* texture;

	}MODULE_DESC;

private:
	CModule(LPDIRECT3DDEVICE9 pGraphic_Device);
	CModule(const CModule& Prototype);
	virtual ~CModule() = default;

public:
	virtual HRESULT Initialize(void* pArg = nullptr) override;
	virtual HRESULT Initialize_Prototype() override;
	
public:
	static CModule* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CComponent* Clone(void* pArg) override;
	virtual void Free() override;

public:
	CModularCreature* Get_Parent() const { return m_pParent; }
	CTransform* Get_Transform() const { return m_pTransform; }
	CVIBuffer_ColorRect* Get_Buffer() const { return m_pBufferCom; }
	const _float3 Get_Offset() const { return m_vOffset; }
	const _uint Get_TexutureIndex() const;
	CTexture* Get_Texture() const { return m_pTexture; }
	const _uint Get_PartIndex() const { return m_iPart; }

	HRESULT Change_SpriteIndex(const _uint index);
	HRESULT Change_SpriteColor(const D3DCOLOR color);
	HRESULT Change_Texture(class CTexture* texture);

	const _bool Get_AbleAnimation() const;
	const void Set_AbleAnimation(const _bool able);

private:
	virtual HRESULT Ready_Components(MODULE_DESC* pModuleDesc);

private:
	// 컴포넌트로 추가.
	CTransform* m_pTransform = { nullptr };
	CVIBuffer_ColorRect* m_pBufferCom = { nullptr };
	CTexture* m_pTexture = { nullptr }, * m_pDefaultTexture = { nullptr };
	_float3 m_vOffset = _float3(0.f, 0.f, 0.f);
	_bool m_bAbleAnimation = true;
	// 부모 지정 필요.
	class CModularCreature* m_pParent = { nullptr };
	CTransform* m_pParentTransform = { nullptr };
	_uint m_iPart = {};
	_uint m_iSpriteIndex = 0;
};

END

