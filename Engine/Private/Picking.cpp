#include "Picking.h"

CPicking::CPicking(LPDIRECT3DDEVICE9 pGraphic_Device)
	: m_pGraphic_Device{ pGraphic_Device }
{
	Safe_AddRef(m_pGraphic_Device);
}

HRESULT CPicking::Initialize(HWND hWnd)
{
	m_hWnd = hWnd;
	m_pGraphic_Device->GetViewport(&view_port_);
	D3DXMatrixIdentity(&mat_identity);
	return S_OK;
}

void CPicking::Update()
{
	// Screen Point (0 ~ 1920), (0 ~ 1080)
	GetCursorPos(&pt_mouse_);
	ScreenToClient(m_hWnd, &pt_mouse_);

	// Viewport Information
	m_pGraphic_Device->GetViewport(&view_port_);

	// projection, View, World Matrix
	m_pGraphic_Device->GetTransform(D3DTS_PROJECTION, &mat_proj_);
	m_pGraphic_Device->GetTransform(D3DTS_VIEW, &mat_view_);
	m_pGraphic_Device->GetTransform(D3DTS_WORLD, &mat_world_);

	// near, far Point
	near_point_ = { float(pt_mouse_.x), float(pt_mouse_.y), 0 };
	far_point_ = { float(pt_mouse_.x), float(pt_mouse_.y), 1 };


	// near, far Point in World Space
	D3DXVec3Unproject(&near_point_, &near_point_, &view_port_, &mat_proj_, &mat_view_, &mat_identity);
	D3DXVec3Unproject(&far_point_, &far_point_, &view_port_, &mat_proj_, &mat_view_, &mat_identity);

	// World Ray Position, Direction
	ray_origin_ = near_point_;
	ray_dir_ = far_point_ - near_point_;

	D3DXVec3Normalize(&ray_dir_, &ray_dir_);
}

_bool CPicking::isPicked(const _float3& boxMin, const _float3& boxMax, _uint& face)
{
	return false;
}

CPicking* CPicking::Create(LPDIRECT3DDEVICE9 pGraphic_Device, HWND hWnd)
{
	CPicking* pInstance = new CPicking(pGraphic_Device);

	if (FAILED(pInstance->Initialize(hWnd)))
	{
		MSG_BOX(TEXT("Failed to Created : CPicking"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CPicking::Free()
{
	__super::Free();

	Safe_Release(m_pGraphic_Device);
}
