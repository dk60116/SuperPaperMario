#pragma once

//#include "Client_Defines.h"
#include "GameObject.h"
#include "Animator2D.h"

BEGIN(Engine)
class CTransform;
class CTexture;
class CPhysics;
END

BEGIN(Client)
class CModularCreature abstract : public CGameObject
{
public:
	typedef struct tagModularCreatureDesc : public BASE_DESC
	{
		_float3 vStartPos;
	}MODULAR_DESC;

protected:
	CModularCreature(LPDIRECT3DDEVICE9 pGraphic_Device);
	CModularCreature(const CModularCreature& Prototype);
	virtual ~CModularCreature() = default;

public:
#pragma region GET_SET
	vector<class CModule*>& Get_ModuleList();
	class CModule* Get_Module(const _int part);

	const _bool Is_Platform() const;
	void Set_Platform(const _bool IsPlatform);
#pragma endregion

public:
	void Set_VertexColor(D3DCOLOR _color);

public:
	virtual HRESULT Initialize(void* pArg = nullptr) override;
	virtual HRESULT Initialize_Prototype() override;
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual void Free() override;
	virtual void Destroy() override;

public:
	virtual void On_Collision_Enter(CGameObject* pOther, const _float3& vPush);
	virtual void On_Collision_Enter(CCollider* pOther) override;
	virtual void On_Collision_Stay(CCollider* pOther) override;
	virtual void On_Collision_Exit(CCollider* pOther) override;

public:
	virtual void Hide_Collider2D();

	virtual void Hide_Collider();
	virtual void Hide_Collider(PxController* collider);
	virtual void Able_Collider();
	virtual void Able_Collider(PxController* collider);

protected:
	HRESULT Create_PartsInfo(const LEVEL eLevel, const _int part, const _wstring& name, const _float3 position, _bool staticTexture = false);
	HRESULT Create_Animation(const wstring name, CAnimation::tagAnimationDesc options);
	HRESULT Create_Animator(CAnimator2D::ANIMATORDESC animatorDesc);
	void Change_TextureIndex(const _uint part, const _uint index);

protected:
	CTransform* m_pBodyTransform = nullptr;
	vector<class CModule*> m_Modules = {};
	CTransform* m_pCamTransform = nullptr;
	CAnimator2D* m_pAnimator = nullptr;
	PxController* m_pCollider = nullptr;
	CPhysics* m_pPhysics = nullptr;

	CCollider* m_pColliderCom2D = { nullptr };


#pragma region Platform
	_bool m_IsPlatform = { false };
#pragma endregion

private:
	HRESULT Ready_Components();
	void SetOn_RenderState();
	void Reset_RenderState();

protected:
	_bool m_bPlayer = false, m_bAwake = false;
	_float3 m_vOffset = _float3(0.f, 0.f, 0.f);

	HRESULT Create_Collider(_float3 fSize, _uint iLevel);
	CHitReport* m_pColliderCallback = nullptr;

	_bool m_bAlphaBlend = false;
};

END

