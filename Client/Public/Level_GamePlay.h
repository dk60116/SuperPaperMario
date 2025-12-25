#pragma once
#include "Level.h"

BEGIN(Engine)
class CGameInstance;
END

BEGIN(Client)
class CLevel_GamePlay final : public CLevel
{
private:
	explicit CLevel_GamePlay(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual ~CLevel_GamePlay() = default;

public:
	virtual HRESULT Initialize() override;
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	HRESULT Ready_Layer_Terrain(const _wstring& strLayerTag);
	HRESULT Ready_Layer_NormalBlock(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT Ready_Layer_OChunk(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Mario(const _wstring& strLayerTag);
	HRESULT Ready_Layer_CameraParent(const _wstring& strLayerTag);
	LEVEL m_eLevel = {};
private:
	
	
public:
	static CLevel_GamePlay* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual void Free() override;
};
END

