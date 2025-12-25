#include "Map_Tool.h"
//#include "GameInstance.h"
//#include "Tile_Loader.h"
//#include "Imgui_Manager.h"
//#include "ImGuiFileDialog.h"
//#include "ImGuiFileDialogConfig.h"
//#include "Layer.h"
//#include "GameObject.h"
//#include "Static_Cube.h"
//#include "Dest_Cube.h"
//#include "Engine_Enum.h"
//#include "Camera.h"

//#include <memory>


CMap_Tool::CMap_Tool(LPDIRECT3DDEVICE9 pGraphic_Device)
	: m_pGraphic_Device{ pGraphic_Device }
	, m_pGameInstance{ CGameInstance::GetInstance() }
{
	Safe_AddRef(m_pGraphic_Device);
	Safe_AddRef(m_pGameInstance);
}

CMap_Tool::~CMap_Tool()
{
	Free();
}

HRESULT CMap_Tool::Initialize()
{
	if (FAILED(Ready_ImGui(g_hWnd, m_pGraphic_Device)))
		return E_FAIL;

	if (FAILED(Ready_Tile_Loader()))
		return E_FAIL;

	if (FAILED(Ready_Camera_Pointer()))
		return E_FAIL;

	return S_OK;
}


HRESULT CMap_Tool::Render()
{
	return S_OK;
}

HRESULT CMap_Tool::Ready_ImGui(HWND hWnd, LPDIRECT3DDEVICE9 pOut)
{
	m_pImgui_Manage = CImgui_Manager::GetInstance(pOut);
	if (auto manager = m_pImgui_Manage.lock())
	{
		return S_OK;
	}
	MSG_BOX(TEXT("Failed to Created : CImgui_Manager"));
	return E_FAIL;
}


HRESULT CMap_Tool::Ready_Tile_Loader()
{
	m_pTile_Loader = CTile_Loader::Create();
	if (m_pTile_Loader == nullptr)
	{
		MSG_BOX(TEXT("Failed to Created : CTile_Loader"));
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CMap_Tool::Ready_Camera_Pointer()
{
	CLayer* layer = m_pGameInstance->Get_Layer(ENUM_CLASS(LEVEL::LEVEL_MAPEDIT), TEXT("Layer_Camera"));
	CCamera* camera = dynamic_cast<CCamera*>(layer->Get_GameObjects().front());
	m_pCamera = camera;
	m_pCamera->AddRef();
	return S_OK;
}



HRESULT CMap_Tool::Add_Layer_Static_Object(const _wstring& strLayerTag)
{
	STATIC_TILE_DESC staticTileDesc{};
	staticTileDesc.iIndex = m_iTile_id;
	staticTileDesc.vScale = m_Scales;
	staticTileDesc.vRotate = { m_Rotates.x, m_Rotates.y, m_Rotates.z };
	staticTileDesc.vPos = m_Translates;
	staticTileDesc.eLevel = LEVEL::LEVEL_MAPEDIT;

	struct LayerPrototypeMap {
		const wchar_t* layerTag;
		const wchar_t* prototypeTag;
	};

	static const LayerPrototypeMap layerMap[] = {
		{ TEXT("Layer_Tile"),      TEXT("Prototype_GameObject_Static_Tile") },
		{ TEXT("Layer_Cube"),      TEXT("Prototype_GameObject_Static_Cube") },
		{ TEXT("Layer_Dest"),      TEXT("Prototype_GameObject_Dest_Cube") },
		{ TEXT("Layer_Collider"),  TEXT("Prototype_GameObject_Collider_Cube") },
		{ TEXT("Layer_QuestionBlock"), TEXT("Prototype_GameObject_QusetionBlock") },
		{ TEXT("Layer_NormalBlock"),   TEXT("Prototype_GameObject_NormalBlock") },
		{ TEXT("Layer_BrokenBlock"),   TEXT("Prototype_GameObject_BrokenBlock") }
	};

	for (const auto& entry : layerMap) {
		if (strLayerTag == entry.layerTag) {
			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer(
				ENUM_CLASS(staticTileDesc.eLevel), strLayerTag,
				ENUM_CLASS(LEVEL::LEVEL_MAPEDIT), entry.prototypeTag, reinterpret_cast<void*>(&staticTileDesc))))
			{
				MSG_BOX(TEXT("Invalid Create Block"));
				return E_FAIL;
			}
			return S_OK;
		}
	}

	MSG_BOX(TEXT("Invalid Layer Tag"));
	return E_FAIL;
}

HRESULT CMap_Tool::Del_Layer_Last_Static_Object(const _wstring& strLayerTag)
{

	CLayer* layer = nullptr;
	layer = m_pGameInstance->Get_Layer(ENUM_CLASS(LEVEL::LEVEL_MAPEDIT), strLayerTag);

	list<CGameObject*>& tileList = layer->Get_GameObjects();
	if (auto it = tileList.back())
	{
		Safe_Release(it);
	}
	tileList.pop_back();

	return S_OK;
}

void CMap_Tool::Imgui_Render()
{
	struct LevelButton {
		const char* label;
		const _wstring vibuffer_type;
	};

	const LevelButton tab[] = {
	{ "Texture", TEXT("Layer_Tile")},
	{ "Map Cube", TEXT("Layer_Cube")},
	{ "Dest Cube", TEXT("Layer_Dest") },
	{ "Collider Cube", TEXT("Layer_Collider")},
	{"QusetionBlock", TEXT("Layer_QuestionBlock") },
	{"NormalBlock", TEXT("Layer_NormalBlock") },
	{"Broken block", TEXT("Layer_BrokenBlock") }
	};

	ImGui::Begin("Test Window", nullptr, ImGuiWindowFlags_MenuBar);

	if (ImGui::BeginTabBar("tab"))
	{
		for (auto& el : tab)
		{
			if (ImGui::BeginTabItem(el.label))
			{
				ImGui_MenuBar_Render();

				ImGui_TileId_Render();
				Transform_Render("Scale", m_Scales);
				Transform_Render("Rotate", m_Rotates);
				Transform_Render("transform", m_Translates);

				ImGui::InputFloat("## Interval", &m_Interval);
				ImGui::SameLine();
				ImGui::Text("Interval");
				if (ImGui::Button("Create") || (m_bCreateMode && ((m_pGameInstance->Get_Input()->GetKey(C) && tick > 10))))
				{
					Add_Layer_Static_Object(el.vibuffer_type);
					tick = 0;
				}
				ImGui::SameLine();
				if (ImGui::Button("Revert") || (m_bCreateMode && ((m_pGameInstance->Get_Input()->GetKey(R) && tick > 10)))) {
					Del_Layer_Last_Static_Object(el.vibuffer_type);
					tick = 0;
				}
				if (ImGui::Checkbox("creaft", &m_bCreateMode)) {
					if (m_bCreateMode)
						m_bRemoveeMode = false;
				}
				if (ImGui::Checkbox("remove", &m_bRemoveeMode)) {
					if (m_bRemoveeMode)
						m_bCreateMode = false;
				}
				Crafting(el.vibuffer_type);
				ImGui::EndTabItem();
			}
		}
		if (ImGui::BeginTabItem("Camera"))
		{
			ImGui::Text("Camera Position");
			m_vCamera_cur_pos = m_pCamera->Get_Transform()->Get_State(STATE::POSITION);
			ImGui::Text("Camera x,y,z : %f,%f,%f", m_vCamera_cur_pos.x, m_vCamera_cur_pos.y, m_vCamera_cur_pos.z);
			// ImGui::PushItemWidth(45);
			ImGui::InputFloat3("Camera Position", &m_vCamera_target_pos.x);
			/*ImGui::SameLine();
			ImGui::InputFloat3("Camera Position y", &m_vCamera_target_pos.y);
			ImGui::SameLine();
			ImGui::InputFloat3("Camera Position z", &m_vCamera_target_pos.z);*/
			if (ImGui::Button("move")) {
				m_pCamera->Get_Transform()->Set_Position(m_vCamera_target_pos);
			}
			ImGui::EndTabItem();
		}
		ImGui::EndTabBar();
	}


	ImGui::End();
}

void CMap_Tool::ImGui_MenuBar_Render()
{
	if (ImGui::BeginMenuBar())
	{
		if (ImGui::BeginMenu("File"))
		{
			if (ImGui::MenuItem("open"))
			{
				IGFD::FileDialogConfig config;
				config.path = "../SaveFile/";
				config.flags = ImGuiFileDialogFlags_ReadOnlyFileNameField;

				// 파일 다이얼로그 열기
				// ImGuiFileDialog::Instance()->OpenDialog("ChooseFileDlgKey", "Choose File", config);
				ImGuiFileDialog::Instance()->OpenDialog("ChooseFileDlgKey", "Choose File", ".bin", config);
			}
			if (ImGui::MenuItem("save"))
			{
				IGFD::FileDialogConfig config;
				config.path = "../SaveFile/";
				config.flags = ImGuiFileDialogFlags_ConfirmOverwrite;

				ImGuiFileDialog::Instance()->OpenDialog("SaveFileDlgKey", "Choose File", ".bin", config);

			}
			ImGui::EndMenu();
		}
		ImGui::EndMenuBar();
	}

	// 읽기용 로직
	if (ImGuiFileDialog::Instance()->Display("ChooseFileDlgKey")) {
		if (ImGuiFileDialog::Instance()->IsOk()) {
			std::string load_path = ImGuiFileDialog::Instance()->GetFilePathName();
			// ImGui::Text("Selected file: %s", filePath.c_str());
			m_pTile_Loader->Load_Tile(load_path, LEVEL::LEVEL_MAPEDIT);
		}
		ImGuiFileDialog::Instance()->Close();
	}

	// 저장용 로직
	if (ImGuiFileDialog::Instance()->Display("SaveFileDlgKey"))
	{
		if (ImGuiFileDialog::Instance()->IsOk())
		{
			std::string save_path = ImGuiFileDialog::Instance()->GetFilePathName();
			// ImGui::Text("Saving to: %s", savePath.c_str());
			m_pTile_Loader->Save_Tile(save_path);
			// TODO: 파일 저장 처리
			// 예: std::ofstream ofs(savePath); ofs << "data";
		}
		ImGuiFileDialog::Instance()->Close();
	}
}

void CMap_Tool::ImGui_TileId_Render()
{
	ImGui::Text("Tile Id");
	ImGui::SameLine();
	ImGui::InputInt("Tile Id", &m_iTile_id);
}


void CMap_Tool::Transform_Render(const string& name, _float3& Transform)
{
	ImGui::PushItemWidth(45);
	for (size_t i = 0; i < 3; i++)
	{
		std::string inputLabel = "##" + name + "_Input_" + to_string(i);
		std::string btnDecLabel = "<##" + name + "_Dec_" + to_string(i);
		std::string btnIncLabel = ">##" + name + "_Inc_" + to_string(i);

		ImGui::InputFloat(inputLabel.c_str(), &Transform[i]);
		ImGui::SameLine();
		if (ImGui::Button(btnDecLabel.c_str()))
		{
			Transform[i] -= m_Interval;
		}
		ImGui::SameLine();
		if (ImGui::Button(btnIncLabel.c_str()))
		{
			Transform[i] += m_Interval;
		}
		ImGui::SameLine();
	}
	ImGui::Text("name");
}

void CMap_Tool::Crafting(const _wstring& strLayerTag)
{
	tick++;
	if (m_pGameInstance->Get_Input()->GetKeyDown(MOUSE_R) && (m_bCreateMode || m_bRemoveeMode) || (m_pGameInstance->Get_Input()->GetKey(T) && tick > 3))
	{
		tick = 0;
		PxVec3 dir;
		CLayer* layer = m_pGameInstance->Get_Layer(ENUM_CLASS(LEVEL::LEVEL_MAPEDIT), strLayerTag);
		list<CGameObject*>& tileList = layer->Get_GameObjects();
		if (CGameObject* object = m_pGameInstance->isPicked(CGameObject::OBJECTTYPE::OBJECT_MAP, dir)) {
			if (m_bCreateMode)
			{
				CBaseCube* pTile = dynamic_cast<CBaseCube*>(object);
				if (pTile == nullptr)
				{
					MSG_BOX(TEXT("블록만 클릭 부탁"));
					return;
				}
				m_Translates = pTile->Get_Transform()->Get_State(STATE::POSITION);
				m_Translates += _float3(dir.x, dir.y, dir.z) * m_Interval;
				Add_Layer_Static_Object(strLayerTag);
			}
			// 이것도 원레 따로 뺴야하는디 귀찮네 
			else if (m_bRemoveeMode)
			{
				CBaseCube* pTile = dynamic_cast<CBaseCube*>(object);
				if (pTile == nullptr)
				{
					MSG_BOX(TEXT("블록만 클릭 부탁"));
					return;
				}
				tileList.remove(object);
				Safe_Release(object);
			}
		}
	}
}

unique_ptr<CMap_Tool> CMap_Tool::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	unique_ptr<CMap_Tool> pInstance = unique_ptr<CMap_Tool>(new CMap_Tool(pGraphic_Device));
	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX(TEXT("Failed to Created : CMap_Tool"));
		return nullptr;
	}
	return pInstance;
}

void CMap_Tool::Free()
{
	Safe_Release(m_pCamera);
	Safe_Release(m_pGraphic_Device);
	Safe_Release(m_pGameInstance);
}

