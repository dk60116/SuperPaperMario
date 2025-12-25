#pragma once

BEGIN(Engine)
class CGameInstance;
END

BEGIN(Client)
class CMonsterSpawner : public CBase
{
private:
	explicit CMonsterSpawner();
	virtual ~CMonsterSpawner() = default;

public:
	HRESULT Spawn_Cleft			(const _float3& vStartPos, LEVEL eLevel, const _wstring& strLayerTag);
	HRESULT Spawn_Koopa			(const _float3& vStartPos, LEVEL eLevel, const _wstring& strLayerTag, _bool isWinged);
	HRESULT Spawn_Goomba		(const _float3& vStartPos, LEVEL eLevel, const _wstring& strLayerTag);
	HRESULT Spawn_KoopaShell	(const _float3& vStartPos, LEVEL eLevel, const _wstring& strLayerTag);

	_float3 Compute_Tile(_float3 vStartPos);

	void Save_filepath(const string& filepath, LEVEL eLevel);
private:
	CGameInstance* m_pGameInstance = { nullptr };
	LEVEL m_eLevel = { LEVEL::LEVEL_END };
	map<_uint,vector<STATIC_TILE_DESC>> m_Tiles;

public:
	virtual void Free() override;
	static CMonsterSpawner* Create();
};
END