#pragma once
#include "Base.h"
#include "ClientData.h"

BEGIN(Client)
class CClientInstance final : public CBase
{
	DECLARE_SINGLETON(CClientInstance)

private:
	explicit CClientInstance();
	virtual ~CClientInstance() = default;


public:
	template<typename T>
	T* Get_Data(const _wstring& strDataTag)
	{
		auto iter = m_PlayerData.find(strDataTag);
		if (iter != m_PlayerData.end())
			return iter->second->template Get_Data<T>();

		return nullptr;
	}

	HRESULT Add_data(const _wstring& strDataTag, class CClientData* pData);
	HRESULT Confirm_Data(const _wstring& strDataTag, class CClientData* pData);

private:
	unordered_map <_wstring, class CClientData*> m_PlayerData = {};
	CGameInstance* m_pGameInstance = { nullptr };

public:
	virtual void Free() override;
};
END

