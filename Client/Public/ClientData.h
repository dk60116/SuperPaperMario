#pragma once
#include "Base.h"

BEGIN(Client)
class CClientData final : public CBase
{
private:
	explicit CClientData();
	virtual ~CClientData() = default;


public:
	template<typename T>
	static CClientData* Create(T* pData)
	{
		if (!pData)
			return nullptr;

		CClientData* pInstance = new CClientData();
		pInstance->m_pData = static_cast<void*>(pData);
		pInstance->m_Deleter = [](void* ptr) { delete static_cast<T*>(ptr); };

		return pInstance;
	}

	template<typename T>
	T* Get_Data()
	{
		return static_cast<T*>(m_pData);
	}

	virtual void Free() override;


private:
	void* m_pData = { nullptr };
	std::function<void(void*)> m_Deleter = nullptr;

};
END

