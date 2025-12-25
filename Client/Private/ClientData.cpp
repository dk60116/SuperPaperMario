#include "ClientData.h"

CClientData::CClientData()

{
}


void CClientData::Free()
{
	__super::Free();

	if (m_pData && m_Deleter)
		m_Deleter(m_pData);

	m_pData = nullptr;
	m_Deleter = nullptr;

	__super::Free();
}
