#pragma once 
#include "GameObject.h"

BEGIN(Engine)
class CTexture;
class CTransform;
class CVIBuffer_Terrain;
END

BEGIN(Client)

class CStatic_Tile final : public CGameObject
{
private:
	CStatic_Tile(LPDIRECT3DDEVICE9 pGraphic_Device);
	CStatic_Tile(const CStatic_Tile& Prototype);
	virtual ~CStatic_Tile() = default;
public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:

	/* 멤버변수르ㅗ 직접들고 있을때? */
	CVIBuffer_Terrain* m_pVIBufferCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
public:
	const int& Get_Index() const;
	const CTransform* Get_Transform() const;

private: /* 이 객체에게 필요한 컴포넌트들을 복제하여 추가해주는 기능. */
	HRESULT Ready_Components();

private:
	int m_iIndex = { 0 };


public:
	static CStatic_Tile* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;

};

END