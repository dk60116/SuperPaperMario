#pragma once

#include "Base.h"

BEGIN(Engine)

class CPicking final : public CBase
{
private:
	CPicking(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual ~CPicking() = default;

public:
	HRESULT Initialize(HWND hWnd);
	void Update();
	_bool isPicked(const _float3& boxMin, const _float3& boxMax, _uint& face);

private:
	LPDIRECT3DDEVICE9				m_pGraphic_Device = { nullptr };
	HWND							m_hWnd = {};
public:
	const _float3& Get_RayOrigin() const { return ray_origin_; }
	const _float3& Get_RayDir() const { return ray_dir_; }

private:
	POINT pt_mouse_{};
	D3DVIEWPORT9 view_port_{};
	_float4x4 mat_proj_{}, mat_view_{}, mat_world_{};
	_float3 far_point_{}, near_point_{};
	_float3 ray_origin_{}, ray_dir_{};
	D3DXMATRIX mat_identity;
public:
	static CPicking* Create(LPDIRECT3DDEVICE9 pGraphic_Device, HWND hWnd);
	virtual void Free() override;
};

END