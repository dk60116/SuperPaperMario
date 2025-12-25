#pragma once

#include "Base.h"
#include"EffectObject.h"
/* 사본 게임오브젝트를 생성하여 보관한다. */
/* 보관 : 레벨별로, 사용자의 정의에 따라 그룹지어서 */

BEGIN(Engine)
class CEffect_Manager final : public CBase
{
public:

	typedef struct EffectInfo
	{
		CEffectObject* pEffect;
		_bool isUsing = false;
		_float3 vPos = _float3(0.f, 0.f, 0.f);
	}EFFECT_INFO;
private:
	explicit CEffect_Manager();
	virtual ~CEffect_Manager() = default;

public:
	HRESULT Initialize();
	void Update(_float fTimeDelta);

public:
	// Update
	// 사전 업데이트
	HRESULT Add_EffectObject(const _wstring& EffectName, _uint iPrototypeLevelIndex,
		const _wstring& strPrototypeTag, void* pArg);
	void PlayEffects(const _wstring& EffectName,const _float3 vPos);
	void Remove_ActiveEffects(const _wstring& EffectName);

private:
	class CGameInstance* m_pGameInstance = { nullptr };
	_uint m_iNumLevels = {};
	unordered_map<_wstring, list<EFFECT_INFO>> m_pEffects = {};
	list<EFFECT_INFO*> m_ActiveEffects;

public:
	static CEffect_Manager* Create();
	virtual void Free() override;
};

END