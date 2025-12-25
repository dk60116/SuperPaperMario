#pragma once

#include "Level.h"

BEGIN(Engine)
class CGameInstance;
END

BEGIN(Client)

class CImgui_Manager;
class CLevel_Logo final : public CLevel
{
private:
	explicit CLevel_Logo(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual ~CLevel_Logo() = default;

public:
	virtual HRESULT Initialize() override;
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	HRESULT Ready_Layer_TitleShader(const _wstring& strLayerTag);
	HRESULT Ready_Layer_BackGround(const _wstring& strLayerTag);
	HRESULT Ready_Layer_LogoUi(const _wstring& strLayerTag);

	HRESULT Play_Sound();
private:
	LEVEL m_eLevel = {};
	LEVEL m_eNext_Level = LEVEL::LEVEL_END;
	_float m_fChange_time = 0.f;
public:
	static CLevel_Logo* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual void Free() override;
};
END

