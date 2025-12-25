#include "Base.h"

CBase::CBase()
{
}

unsigned int CBase::AddRef()
{
    return ++m_iRefCnt;
}

unsigned int CBase::Release()
{
    if (0 == m_iRefCnt)
    {
        Free();

        delete this; // 현재 객체 삭제
        return 0;
    }
    else
    {
        return m_iRefCnt--; // 감소 이전 RefCnt 반환 후 감소.
    }
}

void CBase::Free()
{
}
