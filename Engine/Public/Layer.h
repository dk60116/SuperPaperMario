#pragma once
#include "Base.h"

BEGIN(Engine)

class ENGINE_DLL CLayer final : public CBase
{
private:
	explicit CLayer();
	virtual ~CLayer() = default;

public:
	class CComponent* Find_Component(const _wstring& strComponentTag, _uint iIndex);

public:
	HRESULT Add_GameObject(class CGameObject* pGameObject)
	{
		m_GameObjects.push_back(pGameObject);
		return S_OK;
	}

public:
	void Priority_Update(_float fTimeDelta);
	void Update(_float fTimeDelta);
	void Late_Update(_float fTimeDelta);

public:
	list<class CGameObject*>& Get_GameObjects() { return m_GameObjects; }

private:
	list<class CGameObject*> m_GameObjects;

public:
	static CLayer* Create();
	virtual void Free() override;
};

END