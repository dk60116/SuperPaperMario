#include "InputManager.h"

CInputManager::CInputManager()
{
}


CInputManager* CInputManager::Create()
{
	return new CInputManager();
}

_bool CInputManager::GetKey(_int iKey)
{
	return m_bKeyState[iKey];
}

_bool CInputManager::GetKeyDown(_int iKey)
{
	return m_bKeyState[iKey] && !m_bPrevKeyState[iKey];
}

_bool CInputManager::GetKeyUp(_int iKey)
{
	return !m_bKeyState[iKey] && m_bPrevKeyState[iKey];
}

_bool CInputManager::GetMouseButton(_int button)
{
    if (button == 0)
        button = MOUSE_L;
    else if (button == 1)
        button = MOUSE_R;
    else if (button == 2)
        button = MOUSE_WHILL;
    else
        return false;

    return m_bKeyState[button];
}

_bool CInputManager::GetMouseButtonDown(_int button)
{
    if (button == 0)
        button = MOUSE_L;
    else if (button == 1)
        button = MOUSE_R;
    else if (button == 2)
        button = MOUSE_WHILL;
    else
        return false;

    return m_bKeyState[button] && !m_bPrevKeyState[button];
}

_bool CInputManager::GetMouseButtonUp(_int button)
{
    if (button == 0)
        button = MOUSE_L;
    else if (button == 1)
        button = MOUSE_R;
    else if (button == 3)
        button = MOUSE_WHILL;
    else
        return false;

    return !m_bKeyState[button] && m_bPrevKeyState[button];
}

const _float2 CInputManager::GetMousePos(HWND hWnd)
{
    POINT ptMouse;
    GetCursorPos(&ptMouse);
    ScreenToClient(hWnd, &ptMouse);

    return _float2(static_cast<_float>(ptMouse.x), static_cast<_float>(ptMouse.y));
}

void CInputManager::Bind_Input()
{
    //float dt = ;

    for (auto& key : m_bKeyState)
        m_bPrevKeyState[key.first] = key.second;

    for (auto& key : m_bKeyState)
    {
        bool newState = (GetAsyncKeyState(key.first) & 0x8000) != 0;
        key.second = newState;
    }

    if (abs(m_fWheelRaw) > 0.f)
    {
        m_fWheelAxis += m_fWheelRaw * m_sWheelOption.sensitivity;
        m_fWheelRaw = 0.f;
    }

    //if (m_fWheelAxis > 0.f)
        //m_fWheelAxis = max(0.f, m_fWheelAxis - m_sWheelOption.gravity * dt);
    //else if (m_fWheelAxis < 0.f)
       // m_fWheelAxis = min(0.f, m_fWheelAxis + m_sWheelOption.gravity * dt);

    if (abs(m_fWheelAxis) < m_sWheelOption.dead)
        m_fWheelAxis = 0.f;

    //m_fWheelAxis = clamp(m_fWheelAxis, -1.f, 1.f);
}

void CInputManager::Free()
{
}
