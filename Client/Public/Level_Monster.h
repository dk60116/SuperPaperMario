#pragma once
#include "Level.h"

BEGIN(Engine)
class CGameInstance;
END

BEGIN(Client)
class CTile_Loader;

class CLevel_Monster final : public CLevel
{
private:
	explicit CLevel_Monster(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual ~CLevel_Monster() = default;

public:
	virtual HRESULT Initialize() override;
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Cleft(const _wstring& strLayerTag);
	HRESULT Ready_Tile_Loader(const string& filepath);
	HRESULT Ready_Layer_CameraParent(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Goomba(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Koopa(const _wstring& strLayerTag);
private:
	unique_ptr<CTile_Loader> m_pTile_Loader = { nullptr };
	LEVEL m_eLevel = {};
public:
	static CLevel_Monster* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual void Free() override;
};
END

