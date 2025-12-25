#pragma once


BEGIN(Engine)
class CGameInstance;
END

BEGIN(Client)

class CImgui_Manager
{
private:
	CImgui_Manager(LPDIRECT3DDEVICE9 pGraphic_Device);
public:
	~CImgui_Manager();
public:
	void Render_Begin();
	void Render();
	void Change_Level();
	void Render_End();
private:
	CGameInstance* m_pGameInstance = { nullptr };
	LPDIRECT3DDEVICE9 m_pGraphic_Device = { nullptr };
public:
	HRESULT Initialize(HWND hWnd, LPDIRECT3DDEVICE9 pOut);
	static shared_ptr<CImgui_Manager> Create(LPDIRECT3DDEVICE9 pOut);


	// Singleton
public:
	static shared_ptr<CImgui_Manager> GetInstance(LPDIRECT3DDEVICE9 pOut);
private:
	static shared_ptr<CImgui_Manager> m_pInstance;
};

END