#include "Graphic_Device.h"

CGraphic_Device::CGraphic_Device()
{
}

HRESULT CGraphic_Device::Ready_GraphicDevice(HWND hWnd, WINMODE eMode, const int iSizeX, const int iSizeY, LPDIRECT3DDEVICE9* ppOut)
{
    // 1. SDK 초기화
    m_pSDK = Direct3DCreate9(D3D_SDK_VERSION);
    if (nullptr == m_pSDK)
        return E_FAIL;

    D3DCAPS9 DeviceCaps;
    ZeroMemory(&DeviceCaps, sizeof(D3DCAPS9));

    // 2. GraphicDevice 정보 가져오기.
    if (FAILED(m_pSDK->GetDeviceCaps(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, &DeviceCaps)))
        return E_FAIL;

    // 3. Vertex Processing 여부 확인.
    _ulong dwFlag = 0;

    if (DeviceCaps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT)
        dwFlag |= D3DCREATE_HARDWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED;
    else
        dwFlag |= D3DCREATE_SOFTWARE_VERTEXPROCESSING | D3DCREATE_MULTITHREADED;

    D3DPRESENT_PARAMETERS d3dpp;
    ZeroMemory(&d3dpp, sizeof(d3dpp));

    Set_Parameters(d3dpp, hWnd, eMode, iSizeX, iSizeY);

    if (FAILED(m_pSDK->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hWnd, dwFlag, &d3dpp, &m_pGraphicDev)))
        return E_FAIL;

    // Sprite 추가.
    if (FAILED(D3DXCreateSprite(m_pGraphicDev, &m_pSprite)))
    {
        return E_FAIL;
    }

    // 4. 같은 Graphic Device 참조를 위한 이중 포인터 사용.
    // ppOut에 할당된 GraphicDevice 객체 포인터를 넣어주기 위해 이중 포인터로 가져온다.
    *ppOut = m_pGraphicDev;

    // 참조자가 증가해야합니다. <= 같은 주소에 대해 참조하는 포인터가 하나 증가했으므로
    Safe_AddRef(m_pGraphicDev);

    return S_OK;
}

void CGraphic_Device::Render_Begin(D3DXCOLOR Color)
{
    if (nullptr == m_pGraphicDev)
        return;

    m_pGraphicDev->Clear(0
        , NULL
        , D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL
        , Color
        , 1.f
        , 0);
    m_pGraphicDev->BeginScene();

    return;
}

void CGraphic_Device::Render_End(HWND hWnd)
{
    if (nullptr == m_pGraphicDev)
        return;

    m_pGraphicDev->EndScene();
    m_pGraphicDev->Present(nullptr, nullptr, hWnd, nullptr);

    return;
}

void CGraphic_Device::Set_Parameters(D3DPRESENT_PARAMETERS& d3dpp, HWND hWnd, WINMODE eMode, const int iSizeX, const int iSizeY)
{
    d3dpp.BackBufferWidth = iSizeX;
    d3dpp.BackBufferHeight = iSizeY;
    d3dpp.BackBufferFormat = D3DFMT_A8R8G8B8;
    d3dpp.BackBufferCount = 1;

    d3dpp.MultiSampleType = D3DMULTISAMPLE_NONE;
    d3dpp.MultiSampleQuality = 0;

    // D3DSWAPEFFECT_DISCARD : 스왑 체인을 이용한 방식
    // D3DSWAPEFFECT_FLIP    : 버퍼를 하나만 두어 앞, 뒷면을 번갈아가며 화면을 갱신하는 방식
    // D3DSWAPEFFECT_COPY    : 더블 버퍼링과 유사한 방식

    d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;

    d3dpp.hDeviceWindow = hWnd;

    d3dpp.Windowed = static_cast<BOOL>(eMode);

    d3dpp.EnableAutoDepthStencil = TRUE;
    d3dpp.AutoDepthStencilFormat = D3DFMT_D24S8;

    // 전체화면 모드일 때 설정
    d3dpp.FullScreen_RefreshRateInHz = D3DPRESENT_RATE_DEFAULT;
    d3dpp.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;
}

CGraphic_Device* CGraphic_Device::Create(HWND hWnd, WINMODE eWinMode, const int iSizeX, const int iSizeY, LPDIRECT3DDEVICE9* ppOut)
{
    CGraphic_Device* pInstance = new CGraphic_Device;
    if (FAILED(pInstance->Ready_GraphicDevice(hWnd, eWinMode, iSizeX, iSizeY, ppOut)))
    {
        MSG_BOX(TEXT("Failed Create Graphic Device"));
        Safe_Release(pInstance);
    }

    return pInstance;
}

void CGraphic_Device::Free()
{
    Safe_Release(m_pSprite);
    Safe_Release(m_pGraphicDev);
    Safe_Release(m_pSDK);
}
