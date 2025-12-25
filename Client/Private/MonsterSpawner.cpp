#include "MonsterSpawner.h"
#include"GameInstance.h"

CMonsterSpawner::CMonsterSpawner()
	: m_pGameInstance{CGameInstance::GetInstance()}
{
	Safe_AddRef(m_pGameInstance);
}

HRESULT CMonsterSpawner::Spawn_Cleft(const _float3& vStartPos, LEVEL eLevel, const _wstring& strLayerTag)
{
	CCleft::CLEFT_DESC eCleftDesc{};
	eCleftDesc.eLevel = eLevel;
	eCleftDesc.vStartPos = Compute_Tile(vStartPos);
	if (FAILED(CGameInstance::GetInstance()->Add_GameObject_ToLayer(ENUM_CLASS(eLevel), strLayerTag,
		ENUM_CLASS(eLevel), TEXT("Prototype_GameObject_Cleft"), &eCleftDesc)))
		return E_FAIL;

    return S_OK;
}

HRESULT CMonsterSpawner::Spawn_Koopa(const _float3 &vStartPos, LEVEL eLevel, const _wstring& strLayerTag, _bool isWinged)
{
	CKoopa::KOOPA_DESC eKoopaDesc{};
	eKoopaDesc.eLevel = eLevel;
	eKoopaDesc.vStartPos = Compute_Tile(vStartPos);
	eKoopaDesc.isWinged = isWinged;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(eLevel), strLayerTag,
		ENUM_CLASS(eLevel), TEXT("Prototype_GameObject_Koopa"), &eKoopaDesc)))
		return E_FAIL;
	return S_OK;
}

HRESULT CMonsterSpawner::Spawn_Goomba(const _float3& vStartPos, LEVEL eLevel, const _wstring& strLayerTag)
{
	CGoomba::GOOMBA_DESC eGoombaDesc{};

	eGoombaDesc.eLevel = eLevel;
	eGoombaDesc.vStartPos = Compute_Tile(vStartPos);

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(eLevel), strLayerTag,
		ENUM_CLASS(eLevel), TEXT("Prototype_GameObject_Goomba"), &eGoombaDesc)))
		return E_FAIL;

    return S_OK;
}

HRESULT CMonsterSpawner::Spawn_KoopaShell(const _float3& vStartPos, LEVEL eLevel, const _wstring& strLayerTag)
{
	CKoopaShell::KOOPASHELL_DESC eShell{};
	eShell.eLevel = eLevel;
	eShell.iLevel = ENUM_CLASS(eLevel);
	eShell.vStartPos = Compute_Tile(vStartPos);
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(ENUM_CLASS(eLevel), strLayerTag,
		ENUM_CLASS(eLevel), TEXT("Prototype_GameObject_KoopaShell"), &eShell)))
		return E_FAIL;

    return S_OK;
}

_float3  CMonsterSpawner::Compute_Tile(_float3 vStartPos)
{
	
	_float Max = FLT_MAX;
	_float3 ReturnPos = {};
	
	for (auto& Tile : m_Tiles[vStartPos.z])
	{
		if (Tile.vPos.y < -2.f)
			continue;
		_float fDist = fabsf(Tile.vPos.x - vStartPos.x);
		if (fDist <= Max)
		{
			Max = fDist;
			if (ReturnPos.y > Tile.vPos.y)
				Tile.vPos.y = ReturnPos.y;

			if (Tile.vPos.y - vStartPos.y > 6.f)
				Tile.vPos.y = vStartPos.y;
			ReturnPos = Tile.vPos;
		}
	}
	ReturnPos.y += 0.5f;
	ReturnPos.x += m_pGameInstance->Rand(-0.3f, 0.4f);
	return ReturnPos;
}

void CMonsterSpawner::Save_filepath(const string& filepath, LEVEL eLevel)
{
	ifstream ifs(filepath, std::ios::binary);
	if (!ifs.is_open())
		return;
	/*{L"Layer_Tile", typeid(CStatic_Tile)},
	{ L"Layer_Dest", typeid(CDest_Cube) },
	{ L"Layer_Cube", typeid(CStatic_Cube) },
	{ L"Layer_Collider", typeid(CCollider_Cube) },
	{ L"Layer_QuestionBlock", typeid(CQuestionBlock) },
	{ L"Layer_NormalBlock", typeid(CNormalBlock) },
	{ L"Layer_BrokenBlock", typeid(CBrokenBlock) }*/
	for (int i = 0; i < 7; ++i)
	{

		size_t count = 0;
		ifs.read(reinterpret_cast<char*>(&count), sizeof(size_t));

		for (size_t j = 0; j < count; ++j)
		{
			STATIC_TILE_DESC tile;
			ifs.read(reinterpret_cast<char*>(&tile), sizeof(STATIC_TILE_DESC));
			STATIC_TILE_DESC staticTileDesc{};

			if (i == 1 || i == 3)
				continue;

			staticTileDesc.iIndex = tile.iIndex;
			staticTileDesc.vScale = tile.vScale;
			staticTileDesc.vRotate = tile.vRotate;
			staticTileDesc.vPos = tile.vPos;
			staticTileDesc.eLevel = eLevel;

			m_Tiles[tile.vPos.z].push_back(staticTileDesc);

		}
	}

	for (auto& iter : m_Tiles)
	{
		iter.second.shrink_to_fit();
	}

	ifs.close();
}

void CMonsterSpawner::Free()
{
	__super::Free();
	Safe_Release(m_pGameInstance);
}

CMonsterSpawner* CMonsterSpawner::Create()
{
	return new CMonsterSpawner;
}
