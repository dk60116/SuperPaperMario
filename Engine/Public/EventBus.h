#pragma once

BEGIN(Engine)
class CEventBus final : public CBase
{
	using callback = function<void(void*)>;
private:
	CEventBus();
	virtual ~CEventBus() = default;
public:
	HRESULT Initialize(_uint iMaxLevel);


public:
	// unordered_map을 쓰는 이유 : 일반 맵은 탐색 시간이 logN ? 이지만 unordered_map은 해쉬 맵이라 탐색 시간이 상수 시간임.
	// 탐색을 할 필요 없이 그냥 다뿌림?

public:
	void Subscribe	(_uint iLevelIndex,const _wstring& EventName, CBase* pObject, callback Callback);;
	void Publish	(_uint iLevelIndex,const _wstring& EventName, void* EventData = nullptr);;
	void UnSubscribe(_uint iLevelIndex, const _wstring& EventName, CBase* pObject);
	void Clear(_uint iCurrentLevelID);
private:
	unordered_map<_wstring, unordered_map<CBase*, vector<callback>>>* m_mapEvents;
	typedef unordered_map<_wstring, unordered_map<CBase*, vector<callback>>> BUS;

	_uint m_iNumLevels = {};
public:
	static CEventBus* Create(_uint iMaxLevel);
	virtual void Free()override;
};

END