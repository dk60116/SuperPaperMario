#pragma once
#include "Engine_Defines.h"

BEGIN(Engine)
class ENGINE_DLL CBase abstract
{
protected:
	CBase();
	virtual ~CBase() = default;

public:
	// 참조 개수를 증가시키고 증가한 결과 값을 반환합니다.
	unsigned int AddRef();
	// 참조 개수를 감소시키거나 객체를 삭제하고 감소 이전의 참조 값을 리턴합니다.
	unsigned int Release();

protected:
	unsigned int m_iRefCnt = {};

	virtual void Free();
};

END
