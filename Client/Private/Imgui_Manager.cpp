
//#include "Engine_Defines.h"


shared_ptr<CImgui_Manager> CImgui_Manager::m_pInstance = nullptr;

CImgui_Manager::CImgui_Manager(LPDIRECT3DDEVICE9 pGraphic_Device)
	: m_pGraphic_Device{ pGraphic_Device }
	, m_pGameInstance{ CGameInstance::GetInstance() }
{
	Safe_AddRef(m_pGraphic_Device);
	Safe_AddRef(m_pGameInstance);


	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls



}

CImgui_Manager::~CImgui_Manager()
{

	ImGui_ImplDX9_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();



	Safe_Release(m_pGraphic_Device);
	Safe_Release(m_pGameInstance);
}

void CImgui_Manager::Render_Begin()
{
	ImGui_ImplDX9_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
}

void CImgui_Manager::Render()
{
	Render_Begin();

	ImGui::SetNextWindowSize(ImVec2(400, 300), ImGuiCond_Always);
	// 창 제목, X버튼 상태 받는 bool(nullptr이면 X버튼 없음), ImGuiWindowFlags_를 이용해 옵션 삽입 가능
	ImGui::Begin("Test Window", nullptr, ImGuiWindowFlags_MenuBar);


	// Menu Bar
	if (ImGui::BeginMenuBar())
	{
		if (ImGui::BeginMenu("File"))
		{
			ImGui::MenuItem("open");
			ImGui::MenuItem("save");
			ImGui::EndMenu();
		}
		ImGui::EndMenuBar();
	}

	// Slider
	static float sliderValue = 0.0f;
	ImGui::SliderFloat("Slider", &sliderValue, 0.0f, 1.0f);

	// Button
	if (ImGui::Button("Test Me")) {
		// 버튼이 클릭되었을 때 실행될 코드
		MessageBoxA(nullptr, "Button clicked!", "Info", MB_OK);

	}
	// text
	ImGuiIO& io = ImGui::GetIO();
	ImGui::Text("FPS: %.1f", io.Framerate);
	ImGui::Text("Delta_Time: %.5f", ImGui::GetIO().DeltaTime);
	ImGui::End();

	Render_End();
}

void CImgui_Manager::Change_Level()
{
	ImGui::Begin("Select Map");

	struct LevelButton {
		const char* label;
		LEVEL level;
	};

	const LevelButton levelButtons[] = {
	{ "Game Play", LEVEL::LEVEL_GAMEPLAY },
	{ "Map Editor", LEVEL::LEVEL_MAPEDIT },
	{ "Monster", LEVEL::LEVEL_MONSTER },
	{ "Object Editor", LEVEL::LEVEL_OBJECTEDIT },
	{"Main", LEVEL::LEVEL_MAIN },
	};

	LEVEL nextLevel = LEVEL::LEVEL_END;
	ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
	for (const auto& btn : levelButtons) {
		if (ImGui::Button(btn.label)) {
			nextLevel = btn.level;
		}
	}

	ImGui::End();

	if (nextLevel != LEVEL::LEVEL_END)
	{
		if (FAILED(m_pGameInstance->Open_Level(static_cast<_uint>(LEVEL::LEVEL_LOADING),
			CLevel_Loading::Create(m_pGraphic_Device, nextLevel))))
			return;
	}
}

void CImgui_Manager::Render_End()
{
	ImGui::EndFrame();
	ImGui::Render();
	ImGui_ImplDX9_RenderDrawData(ImGui::GetDrawData());
}

HRESULT CImgui_Manager::Initialize(HWND hWnd, LPDIRECT3DDEVICE9 pOut)
{


	if (!ImGui_ImplWin32_Init(hWnd))
		MessageBoxA(nullptr, "ImGui Win32 Init Failed", "Error", MB_OK);

	if (!ImGui_ImplDX9_Init(pOut))
		MessageBoxA(nullptr, "ImGui DX9 Init Failed", "Error", MB_OK);

	ImGui::StyleColorsDark();
	ImFont* font = ImGui::GetIO().Fonts->AddFontDefault();
	ImGui::GetIO().FontDefault = font;


	return S_OK;
}

shared_ptr<CImgui_Manager> CImgui_Manager::Create(LPDIRECT3DDEVICE9 pOut)
{
	shared_ptr<CImgui_Manager> pInstance = shared_ptr<CImgui_Manager>(new CImgui_Manager(pOut));
	if (FAILED(pInstance->Initialize(g_hWnd, pOut)))
	{
		MSG_BOX(TEXT("Failed to Created : CImgui_Manager"));
		return nullptr;
	}
	return pInstance;
}

shared_ptr<CImgui_Manager> CImgui_Manager::GetInstance(LPDIRECT3DDEVICE9 pOut)
{
	if (nullptr != m_pInstance)
	{
		return m_pInstance;
	}
	m_pInstance = Create(pOut);
	return m_pInstance;
}
