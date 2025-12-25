#pragma once
#include "GameObject.h"

BEGIN(Engine)
class CVIBuffer_Cube;
class CTransform;
class CTexture;
class CPhysics;
END

BEGIN(Client)
class CJumpPlatform final : public Engine::CGameObject
{
public:
	typedef struct tagJumpPlatformDesc : public BASE_DESC
	{
		_float3 vStartPos;
		_float3 vVelocity;
		
	}JUMPPALTFORM_DESC;

private:
	explicit CJumpPlatform(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CJumpPlatform(const CJumpPlatform& Prototype);
	virtual ~CJumpPlatform() = default;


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

#pragma region GET_SET
public:
	const _float3 Get_Min(); // 3D Collider 크기.
	const _float3 Get_Max(); // 3D Collider 크기.
	const _float3 Get_Velocity() const;

#pragma endregion




private:
	/* 멤버 변수를 직접 들고 있을 때 */
	/*CVIBuffer_Cube* m_pVIBufferCom = { nullptr };*/
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	CCollider* m_pColliderCom = { nullptr };
	PxRigidActor* m_pActor = { nullptr };

	_float3 m_vVelocity = {};

private:
	HRESULT Ready_Static_Components();
	HRESULT Ready_Components(JUMPPALTFORM_DESC* eJumpPlatformDesc);

public:
	static CJumpPlatform* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;
};

END
