#pragma once

#include "Level.h"
#include "Map_Tool.h"
BEGIN(Engine)
class CGameInstance;

END

BEGIN(Client)
class CImgui_Manager;
class CTile_Loader;

class CLevel_MapEdit final : public CLevel
{
private:
	explicit CLevel_MapEdit(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual ~CLevel_MapEdit() = default;

public:
	virtual HRESULT Initialize() override;
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

public:

	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT Ready_Map_Tool(LPDIRECT3DDEVICE9 pGraphic_Device);
	HRESULT Ready_BackGround(const _wstring& strLayerTag, const float& _scroll_factor, const int& _texture_id);
	HRESULT Ready_TestPlayer(const _wstring& strLayerTag);
private:
	unique_ptr<CMap_Tool> m_pMap_Tool;
	unique_ptr<CTile_Loader> m_pTile_Loader;
	LEVEL m_eLevel = {};
public:
	static CLevel_MapEdit* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual void Free() override;
};
END
