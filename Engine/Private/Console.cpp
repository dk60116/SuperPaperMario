#include "Console.h"

CConsole::CConsole()
{
}

HRESULT CConsole::Initialize()
{
    AllocConsole();

    FILE* fp;
    freopen_s(&fp, "CONOUT$", "w", stdout);
    freopen_s(&fp, "CONOUT$", "w", stderr);
    freopen_s(&fp, "CONIN$", "r", stdin);

    cout << "Game Started\n";

	return S_OK;
}

CConsole* CConsole::Create()
{
    CConsole* pInstance = new CConsole();
    
#ifdef _DEBUG

    if (FAILED(pInstance->Initialize()))
    {
        MSG_BOX(TEXT("Failed to Created : CConsole"));
        Safe_Release(pInstance);
    }

#endif

    return pInstance;
}

void CConsole::Free()
{
}

void CConsole::Log(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
    printf("\n");
    fflush(stdout);
}

void CConsole::Log(const string format, ...)
{
    va_list args;
    va_start(args, format);

    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), format.c_str(), args);

    va_end(args);

    printf("%s\n", buffer);
    fflush(stdout);
}

void CConsole::Log(const wstring format, ...)
{
    Log(WStringToString(format));
}

void CConsole::Log(const _int format, ...)
{
    Log(to_string(format));
}

void CConsole::Log(const _float format, ...)
{
    Log(to_string(format));
}

void CConsole::Log(const _bool format, ...)
{
    Log(format ? "True" : "False");
}

void CConsole::Log(const _float2 format, ...)
{
    Log("float2(" + to_string(format.x) + ", " + to_string(format.y) + ')');
}

void CConsole::Log(const _float3 format, ...)
{
    Log("float3(" + to_string(format.x) + ", " + to_string(format.y) + ", " + to_string(format.z) + ')');
}

void CConsole::LogError(const char* format, ...)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO consoleInfo;
    GetConsoleScreenBufferInfo(hConsole, &consoleInfo);
    WORD saved_attributes = consoleInfo.wAttributes;

    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);

    va_list args;
    va_start(args, format);
    vprintf(format, args);
    va_end(args);

    printf("\n");
    fflush(stdout);

    SetConsoleTextAttribute(hConsole, saved_attributes);
}

void CConsole::LogError(const string format, ...)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO consoleInfo;
    GetConsoleScreenBufferInfo(hConsole, &consoleInfo);
    WORD saved_attributes = consoleInfo.wAttributes;

    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);

    va_list args;
    va_start(args, format);

    char buffer[256];
    vsnprintf(buffer, sizeof(buffer), format.c_str(), args);

    va_end(args);

    printf("%s\n", buffer);
    fflush(stdout);

    SetConsoleTextAttribute(hConsole, saved_attributes);
}

void CConsole::LogError(const wstring format, ...)
{
    LogError(WStringToString(format));
}

void CConsole::LogError(const int format, ...)
{
    LogError(to_string(format));
}

void CConsole::LogError(const float format, ...)
{
    LogError(to_string(format));
}

void CConsole::LogError(const _float2 format, ...)
{
    LogError("float2(" + to_string(format.x) + ", " + to_string(format.y) + ')');
}

void CConsole::LogError(const _float3 format, ...)
{
    LogError("float3(" + to_string(format.x) + ", " + to_string(format.y) + ", " + to_string(format.z) + ')');
}

string CConsole::WStringToString(const wstring& wstr)
{
    if (wstr.empty()) return string();

    int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), NULL, 0, NULL, NULL);
    string str(size_needed, 0);
    WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &str[0], size_needed, NULL, NULL);
    return str;
}
