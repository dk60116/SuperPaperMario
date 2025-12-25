#pragma once

#include "Base.h"

BEGIN(Engine)

class ENGINE_DLL CConsole final : public CBase
{
private:
	CConsole();
	virtual ~CConsole() = default;

public:
	static void Log(const char* format, ...);
    static void Log(const string format, ...);
    static void Log(const wstring format, ...);
    static void Log(const _int format, ...);
    static void Log(const _float format, ...);
    static void Log(const _bool format, ...);
    static void Log(const _float2 format, ...);
    static void Log(const _float3 format, ...);

    static void LogError(const char* format, ...);
    static void LogError(const string format, ...);
    static void LogError(const wstring format, ...);
    static void LogError(const int format, ...);
    static void LogError(const float format, ...);
    static void LogError(const _float2 format, ...);
    static void LogError(const _float3 format, ...);

public:
	HRESULT Initialize();

public:
	static CConsole* Create();
	virtual void Free();

public:
    static string WStringToString(const wstring& wstr);
};

END