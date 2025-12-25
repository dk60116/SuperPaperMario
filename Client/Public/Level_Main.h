#include "Level.h"

BEGIN(Engine)
class CGameInstance;
END

BEGIN(Client)
class CTile_Loader;

class CLevel_Main final : public CLevel
{
private:
	explicit CLevel_Main(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual ~CLevel_Main() = default;

public:
	virtual HRESULT Initialize() override;
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	HRESULT Ready_Layer_TitleEffect(const _wstring& strLayerTag);
	HRESULT Ready_Layer_JumpPlatform(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Elevator(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Map(const string& filepath);
	HRESULT Ready_Layer_Player(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Monster(const _wstring& strLayerTag);
	HRESULT Ready_Layer_UI(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Object(const _wstring& strLayerTag);
	HRESULT Ready_Layer_CameraParent(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Monster_Late(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Door(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Door2(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Door3(const _wstring& strLayerTag);
	
	HRESULT Ready_Sky_Box(const _wstring& strLayerTag);
	HRESULT Ready_BackGround(const _wstring& strLayerTag, const float& _scroll_factor, const int& _texture_id, _float _fScale, _float _fHeight_offset);
	HRESULT Ready_Layer_Fade(const _wstring& strLayerTag);
	HRESULT Ready_Effects(const _wstring& strEffectName);
	HRESULT Play_Sound();
private:
	unique_ptr<CTile_Loader> m_pTile_Loader = { nullptr };
	LEVEL m_eLevel = {};
	class CMonsterSpawner* m_pMonsterSpawner = { nullptr };
	class CGameObject* m_pMario = { nullptr };
	_bool m_isSpawn = false;
public:
	static CLevel_Main* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual void Free() override;
};
END

