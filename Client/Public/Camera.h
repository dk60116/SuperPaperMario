#pragma once
#include "GameObject.h"
#include "Transform.h"

BEGIN(Client)
class CCamera final : public Engine::CGameObject
{
public:
	enum class CameraType { PERSPECTIVE, OTHORGRAPHIC };

	typedef struct tagCameraDesc : CTransform::TRANSFORM_DESC
	{
		_float3 vEye, vAt;
		_float fFovy, fNear, fFar;
		_float fMouseSensor;
	}CAMERA_DESC;

private:
	explicit CCamera(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CCamera(const CCamera& Prototype);
	virtual ~CCamera() = default;

public:
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:
	CTransform* Get_Transform() const { return m_pTransformCom; }
	CameraType Get_Type() { return m_eType; }
	void Set_Type(CameraType eType) { m_eType = eType; }

private:
	/* 멤버 변수를 직접 들고 있을 때 */
	CTransform* m_pTransformCom = { nullptr };

	_float4x4 m_ProjMatrix = {};
	_float3 m_vEye = {}, m_vAt = {};
	_float m_fFovy = {}, m_fAspect = {}, m_fNear = {}, m_fFar = {};

private:
	POINT m_OldPoint = {};
	_float m_fMouseSensor = {};
	//_float m_fCameraDistance = { 8.3274f };

private:
	HRESULT Ready_Static_Components(void* pArg);
	HRESULT Ready_Components(void* pArg);

public:
	static CCamera* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg) override;
	virtual void Free() override;

public:
	void Change_PrjoectionMode(const CameraType type);

	void Change_FreeMode() { m_bFreeMode = !m_bFreeMode; }

private:
	CameraType m_eType = CameraType::PERSPECTIVE;
	_bool m_bFreeMode = { false };
};
END