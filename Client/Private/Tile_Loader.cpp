#include "Tile_Loader.h"

CTile_Loader::CTile_Loader()
	:m_pGameInstance{ CGameInstance::GetInstance() }
{
	Safe_AddRef(m_pGameInstance);
}

CTile_Loader::~CTile_Loader()
{
	Safe_Release(m_pGameInstance);
}

void CTile_Loader::Save_Tile(string filePath)
{
	std::ofstream ofs(filePath, std::ios::binary);
	if (!ofs.is_open())
		return;

	struct LayerInfo {
		const wchar_t* layerName;
		const std::type_info& typeInfo;
	};

	// 각 레이어 정보와 타입
	const LayerInfo layers[] = {
		{L"Layer_Tile", typeid(CStatic_Tile)},
		{L"Layer_Dest", typeid(CDest_Cube)},
		{L"Layer_Cube", typeid(CStatic_Cube)},
		{L"Layer_Collider", typeid(CCollider_Cube)},
		{L"Layer_QuestionBlock", typeid(CQuestionBlock)},
		{L"Layer_NormalBlock", typeid(CNormalBlock)},
		{L"Layer_BrokenBlock", typeid(CBrokenBlock)}
	};

	for (int i = 0; i < 7; ++i)
	{
		CLayer* pLayer = dynamic_cast<CLayer*>(m_pGameInstance
			->Get_Layer(ENUM_CLASS(LEVEL::LEVEL_MAPEDIT), layers[i].layerName));
		if (pLayer == nullptr)
		{
			MSG_BOX(TEXT("Failed to Get Layer"));
			return;
		}
		const list<CGameObject*>& tileList = pLayer->Get_GameObjects();
		size_t count = tileList.size();
		ofs.write(reinterpret_cast<const char*>(&count), sizeof(size_t));

		for (const auto& tile : tileList)
		{
			STATIC_TILE_DESC tile_desc{};
			if (i == 0)
			{
				CStatic_Tile* pTile = dynamic_cast<CStatic_Tile*>(tile);
				tile_desc.iIndex = pTile->Get_Index();
				tile_desc.vPos = pTile->Get_Transform()->Get_State(STATE::POSITION);
				tile_desc.vRotate = pTile->Get_Transform()->Get_State(STATE::ANGLE);
				tile_desc.vScale = pTile->Get_Transform()->Get_State(STATE::SCALE);
			}
			else if (i == 1) // Dest_Cube만 예외
			{
				CDest_Cube* pTile = dynamic_cast<CDest_Cube*>(tile);
				if (pTile == nullptr)
				{
					MSG_BOX(TEXT("Failed to Cast Tile"));
					continue;
				}
				tile_desc.iIndex = pTile->Get_Index();
				tile_desc.vPos = pTile->Get_Transform()->Get_State(STATE::POSITION);
				tile_desc.vRotate = pTile->Get_Transform()->Get_State(STATE::ANGLE);
				tile_desc.vScale = pTile->Get_Transform()->Get_State(STATE::SCALE);
			}
			else
			{
				CBaseCube* pTile = dynamic_cast<CBaseCube*>(tile);

				if (pTile == nullptr)
				{
					MSG_BOX(TEXT("Failed to Cast Tile"));
					continue;
				}
				tile_desc.iIndex = pTile->Get_Index();
				tile_desc.vPos = pTile->Get_Transform()->Get_State(STATE::POSITION);
				tile_desc.vRotate = pTile->Get_Transform()->Get_State(STATE::ANGLE);
				tile_desc.vScale = pTile->Get_Transform()->Get_State(STATE::SCALE);
			}
			ofs.write(reinterpret_cast<const char*>(&tile_desc), sizeof(STATIC_TILE_DESC));
		}
	}
	ofs.close();
}

void CTile_Loader::Load_Tile(string filePath, LEVEL level)
{
	std::ifstream ifs(filePath, std::ios::binary);
	if (!ifs.is_open())
		return;

	struct LayerInfo {
		const wchar_t* layerName;
		const wchar_t* prototypeName;
	};

	const LayerInfo layers[] = {
		{L"Layer_Tile", L"Prototype_GameObject_Static_Tile"},
		{L"Layer_Dest", L"Prototype_GameObject_Dest_Cube"},
		{L"Layer_Cube", L"Prototype_GameObject_Static_Cube"},
		{L"Layer_Collider", L"Prototype_GameObject_Collider_Cube"},
		{L"Layer_QuestionBlock", L"Prototype_GameObject_QusetionBlock"},
		{L"Layer_NormalBlock", L"Prototype_GameObject_NormalBlock"},
		{L"Layer_BrokenBlock", L"Prototype_GameObject_BrokenBlock"}
	};

	for (int i = 0; i < 7; ++i)
	{
		size_t count = 0;
		ifs.read(reinterpret_cast<char*>(&count), sizeof(size_t));
		for (size_t j = 0; j < count; ++j)
		{
			STATIC_TILE_DESC tile;
			ifs.read(reinterpret_cast<char*>(&tile), sizeof(STATIC_TILE_DESC));
			STATIC_TILE_DESC staticTileDesc{};
			staticTileDesc.iIndex = tile.iIndex;
			staticTileDesc.vScale = tile.vScale;
			staticTileDesc.vRotate = tile.vRotate;
			staticTileDesc.vPos = tile.vPos;
			staticTileDesc.eLevel = level;
			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(
				ENUM_CLASS(level),
				layers[i].layerName,
				ENUM_CLASS(level),
				layers[i].prototypeName,
				reinterpret_cast<void*>(&staticTileDesc))))
			{
				MSG_BOX(TEXT("Failed to Add GameObject to Layer"));
				return;
			}
		}
	}
	ifs.close();
}


HRESULT CTile_Loader::Initialize()
{
	return S_OK;
}

unique_ptr<CTile_Loader> CTile_Loader::Create()
{
	unique_ptr<CTile_Loader> pInstance = unique_ptr<CTile_Loader>(new CTile_Loader());
	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX(TEXT("Failed to Created : CTile_Loader"));
		return nullptr;
	}
	return move(pInstance);
}
