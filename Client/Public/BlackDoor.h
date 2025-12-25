#pragma once
#include "GameObject.h"

BEGIN(Engine)
class CVIBuffer_Cube;
class CTransform;
class CTexture;
class CPhysics;
END

BEGIN(Client)
class CBlackDoor final : public Engine::CGameObject
{
public:
	typedef struct tagBlackDoorDesc : public BASE_DESC
	{
		_float3 vStartPos;
		_uint iTextureNumber;
	}BLACKDOOR_DESC;

private:
	explicit CBlackDoor(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CBlackDoor(const CBlackDoor& Prototype);
	virtual ~CBlackDoor() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	void SetOn_RenderState();
	void Reset_RenderState();
	void Add_Position(const _float3& vPos);
private:
	/* 멤버 변수를 직접 들고 있을 때 */
	CVIBuffer_Cube* m_pVIBufferCom = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	_uint m_iTextureNumber = {};

private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components(BLACKDOOR_DESC* eDoorDesc);

public:
	static CBlackDoor* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
