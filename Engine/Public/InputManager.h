#pragma once

#include "Base.h"

BEGIN(Engine)

enum class InputType { STAY, DOWN, UP };

struct WheelAxisOption
{
    float sensitivity = 1.f;
    float gravity = 5.f;
    float dead = 0.001f;
};

class ENGINE_DLL CInputManager final : public CBase
{
private:
	CInputManager();
	virtual ~CInputManager() = default;

public:
    _bool GetKey(_int iKey);
    _bool GetKeyDown(_int iKey);
    _bool GetKeyUp(_int iKey);
    _bool GetMouseButton(_int button);
    _bool GetMouseButtonDown(_int _button);
    _bool GetMouseButtonUp(_int _button);

    const _float2 GetMousePos(HWND hWnd);
    const _float GetAxis(const wstring axisName);
    const _float GetAxisRaw(const wstring axisName);

    void OnMouseWheel(WPARAM wParam);

public:
    void Reset();
    void Bind_Input();

private:
    map<int, bool> m_bKeyState = {};
    map<int, bool> m_bPrevKeyState = {};
    WheelAxisOption m_sWheelOption;
    _float m_fWheelAxis = { 0.f };
    _float m_fWheelRaw = { 0.f };

public:
    static CInputManager* Create();
    virtual void Free();
};

END

