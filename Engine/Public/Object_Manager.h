#pragma once

#include "Base.h"

/* 사본 게임오브젝트를 생성하여 보관한다. */
/* 보관 : 레벨별로, 사용자의 정의에 따라 그룹지어서 */

BEGIN(Engine)
class CObject_Manager final : public CBase
{
private:
	explicit CObject_Manager();
	virtual ~CObject_Manager() = default;

public:
	HRESULT Initialize(_uint iNumLevels);
	HRESULT Add_GameObject_ToLayer(_uint iLayerLevelIndex, const _wstring& strLayerTag
		, _uint iPrototypeLevelIndex, const _wstring& strPrototypeTag, void* pArg);

public:
	// Update
	// 사전 업데이트
	void Priority_Update(_float fTimeDelta);
	void Update(_float fTimeDelta);
	void Late_Update(_float fTimeDelta);
	void Clear(_uint iLevelIndex);
public:
	class CLayer* Get_Layer(_uint iLevelIndex, const _wstring& strLayerTag);
	class CComponent* Find_Component(_uint iLevelIndex, const _wstring& strLayerTag, const _wstring& strComponentTag, _uint iIndex);
	class CGameObject* Get_GameObject(_uint iLevelIndex, const _wstring& strLayerTag, _uint iIndex);
private:
	class CGameInstance* m_pGameInstance = { nullptr };
	_uint m_iNumLevels = {};
	map<const _wstring, class CLayer*>* m_pLayers = {};
	typedef map<const _wstring, class CLayer*> LAYERTYPE;

private:
	class CLayer* Find_Layer(_uint iLevelIndex, const _wstring& strLayerTag);

public:
	static CObject_Manager* Create(_uint iNumLevels);
	virtual void Free() override;
};

END