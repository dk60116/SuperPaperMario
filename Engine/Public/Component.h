#pragma once
#include "Base.h"


BEGIN(Engine)
class ENGINE_DLL CComponent abstract : public CBase
{
protected:
	explicit CComponent(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CComponent(const CComponent& Prototype);
	virtual ~CComponent() = default;

public:
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.

protected:
	class CGameInstance* m_pGameInstance = { nullptr };
	LPDIRECT3DDEVICE9 m_pGraphic_Device = { nullptr };

public:
	virtual CComponent* Clone(void* pArg) PURE;
	virtual void Free() override;
};

END
