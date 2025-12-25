#pragma once

#include "Base.h"

BEGIN(Engine)
class CTexture;
END

BEGIN(Client)

class CAnimation final : public CBase
{
public:
	typedef struct tagAnimationDesc
	{
		_float startDuration = 1.f;
		_float endDuration = 0.25f;
		_float interval = 0.f;
		map<_int, _float> duration = {};
		map<_int, _float> returnTime = {};
		map<_int, _float2> startPos = {};
		map<_int, _float2> endPos = {};
		map<_int, _float> startRotZ = {};
		map<_int, _float> endRotZ = {};
		map<_int, class CTexture*> texture = {};
		_float3 vOffset = _float3(0.f, 0.f, 0.f);
	} ANIMATIONDESC;

private:
	CAnimation();
	virtual ~CAnimation() = default;

public:
	void Free();

public:
	_float Get_FullTime();

public:
	static CAnimation* Create();
	HRESULT InitAnimation(const wstring name, class CModularCreature* pModule, tagAnimationDesc options);
	void Update(_float fTimeDelta);

public:
	void Play();
	void Stop();

private:
	void ReturnTransform(_float fTimeDelta);

private:
	wstring m_strName = L"";
	class CModularCreature* m_pModuleCreature = nullptr;
	tagAnimationDesc m_sOptions;
	map<_int, CTexture*> m_mTextureList;

private:
	_bool m_bIsPlaying = false;
	_bool m_bStarting = false;
	_bool m_bIsReturning = false;

	_float m_fElapsed = 0.f;
	_float m_fDuration = 0.f;

public:
	static void EditAnimationDescription(ANIMATIONDESC& target, _int part, _float duration, _float2 startPos, _float2 endPos, _float startRot = 0.f, _float endRot = 0.f);
};

END
