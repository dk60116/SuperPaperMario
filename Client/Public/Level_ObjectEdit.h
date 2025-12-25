#pragma once

#include "Level.h"

BEGIN(Engine)
class CGameInstance;
END

BEGIN(Client)
class CLevel_ObjectEdit final : public CLevel
{
private:
	explicit CLevel_ObjectEdit(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual ~CLevel_ObjectEdit() = default;

public:
	virtual HRESULT Initialize() override;
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	
private:
	HRESULT Ready_Layer_Elevator(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Door(const _wstring& strLayerTag);
	HRESULT Ready_Layer_JumpPlatform(const _wstring& strLayerTag);
	HRESULT Ready_Layer_QuestionBlock(const _wstring& strLayerTag);
	HRESULT Ready_Layer_NormalBlock(const _wstring& strLayerTag);
	HRESULT Ready_Layer_BrokenBlock(const _wstring& strLayerTag);
	HRESULT Ready_Layer_BrokenBlock_Effects(const _wstring& strEffectName);

	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT Ready_Layer_CameraParent(const _wstring& strLayerTag);
	HRESULT Ready_Layer_PlayerUI(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Mario(const _wstring& strLayerTag);
	HRESULT Test(const _wstring& strLayerTag);

private:
	LEVEL m_eLevel = {LEVEL::LEVEL_OBJECTEDIT};
public:
	static CLevel_ObjectEdit* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual void Free() override;
};
END

