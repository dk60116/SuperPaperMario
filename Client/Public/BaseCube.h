#pragma once
#include "GameObject.h"

BEGIN(Client)

class CBaseCube : public CGameObject
{
public:
	typedef struct tagCube_DESC : public BASE_DESC
	{
		_float3 vScale = { 1.f, 1.f, 1.f };
		_float3 vRotate = { 0.f, 0.f, 0.f };
		_float3 vPos = { 0.f, 0.f, 0.f };
		_int iIndex = { 0 };
	} CUBE_DESC;

protected:
	explicit CBaseCube(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CBaseCube(const CBaseCube& Prototype);
	virtual ~CBaseCube() = default;

protected:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

protected:
	CVIBuffer_Cube* m_pVIBufferCom = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	PxRigidActor* m_pActor = { nullptr };
	int m_iIndex = { 0 };

public:
	const int& Get_Index() const { return m_iIndex; }
	const CTransform* Get_Transform() const;
	void Set_Index(const int& iIndex) { m_iIndex = iIndex; }
	const _float3 Get_Min();
	const _float3 Get_Center();
	const _float3 Get_Max();

protected:
	class CCollider* m_pColliderCom = { nullptr };


protected:
	HRESULT Ready_VIBuffer();
	HRESULT Ready_Transform();
	HRESULT Ready_Texture(const _wstring& _prototype_tag, const LEVEL& _cur_level = LEVEL::LEVEL_STATIC);
	HRESULT Ready_Collider(const PxVec3& _pos, const PxVec3& _scale, const PxActorTypeFlags& _type_flag = PxActorTypeFlag::eRIGID_STATIC, const bool& _actor_flag = true);



public:
	virtual void Free() override;
};

END
