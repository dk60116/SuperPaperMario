#pragma once
#include "Base.h"

/* 
* 클라개발자가 정의한 여러 레벨클래스들의 부모가 되는 클래스
* 각 Level 마다 관리되는 자원이 존재한다.
* Engine에서 상속해서 Client에서 재정의합니다. => Engine에서는 객체화되지 않습니다.
*/

BEGIN(Engine)
class ENGINE_DLL CLevel abstract : public CBase
{
protected:
	explicit CLevel(LPDIRECT3DDEVICE9 pGraphicDev);
	virtual ~CLevel() = default;

public:
	virtual HRESULT Initialize();
	virtual void Update(_float fTimeDelta);
	virtual HRESULT Render();

protected:
	LPDIRECT3DDEVICE9 m_pGraphic_Device = { nullptr };
	class CGameInstance* m_pGameInstance = { nullptr };
	_uint m_iLevel = {};

public:
	virtual void Free();

};


END
