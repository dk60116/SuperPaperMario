#pragma once
#include "GameObject.h"
////#include "Client_Defines.h"
//#include "Engine_Defines.h"

BEGIN(Engine)
class CGameInstance;

END

BEGIN(Client)
class CImgui_Manager;
class CTile_Loader;

class CMap_Tool
{
private:
	explicit CMap_Tool(LPDIRECT3DDEVICE9 pGraphic_Device);
public:
	virtual ~CMap_Tool();

public:
	virtual HRESULT Initialize();
	// virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render();

public:
	HRESULT Ready_ImGui(HWND hWnd, LPDIRECT3DDEVICE9 pOut);
	HRESULT Ready_Tile_Loader();
	HRESULT Ready_Camera_Pointer();

public:
	HRESULT Add_Layer_Static_Object(const _wstring& strLayerTag);
	HRESULT Del_Layer_Last_Static_Object(const _wstring& strLayerTag);
private:
	weak_ptr<CImgui_Manager> m_pImgui_Manage;
	unique_ptr<CTile_Loader> m_pTile_Loader;
public:
	void Imgui_Render();
	void Crafting(const _wstring& strLayerTag);
private:
	void ImGui_MenuBar_Render();
	void ImGui_TileId_Render();

	int tick = 0;

	void Transform_Render(const string& name, _float3& Transform);
private:
	class CCamera* m_pCamera = { nullptr };

private:
	int m_iTile_id = {};
	_float3 m_Scales = { 1.f,1.f,1.f };
	_float3 m_Rotates = { 0.f,0.f, 0.f };
	_float3 m_Translates = { 0.f,0.f,0.f };
	_float m_Interval = 1.f;
	bool m_bCreateMode = { false };
	bool m_bRemoveeMode = { false };

private:
	// 카메라 Transform 
	_float3 m_vCamera_cur_pos = {};
	_float3 m_vCamera_target_pos = { 0.f,0.f,-5.f };
private:
	CGameInstance* m_pGameInstance = { nullptr };
	LPDIRECT3DDEVICE9 m_pGraphic_Device = { nullptr };


public:
	static unique_ptr<CMap_Tool> Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual void Free();
};
END

