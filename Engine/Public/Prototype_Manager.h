#pragma once

// 프로토 타입 매니저에 사용하는 Component들의 헤더를 몰아둡니다.
#include "VIBuffer_Rect.h"
#include "VIBuffer_ColorRect.h"
#include "Transform.h"
#include "Texture.h"
#include "VIBuffer_Terrain.h"
#include "VIBuffer_Cube.h"
#include "Physics.h"
#include "ScreenToTexture.h"

/* 원형객체를 레벨별로 구분하여 보관한다. */
/* 복제하여 만들어진 사본객체를 리턴. */

BEGIN(Engine)
class CPrototype_Manager final : public CBase
{
private:
	explicit CPrototype_Manager();
	virtual ~CPrototype_Manager() = default;

public:
	HRESULT Initialize(_uint iNumLevels);
	HRESULT Add_Prototype(_uint iPrototpyeLevelIndex, const _wstring& strProtoTypeTag, class CBase* pBase);
	// 원형 프로토타입 탐색 후 복사 제공. GameObject, Component 지정.
	class CBase* Clone_Prototype(PROTOTYPE ePrototype, _uint iPrototypeLevelIndex, const _wstring& strProtoTypeTag, void* pArg);
	void Clear(_uint iPrototypeLevelIndex); // Prototype Level 정리

private:
	_uint m_iNumLevels = {};
	map<const _wstring, class CBase*>* m_mapProtoTypes = { nullptr };
	typedef map<const _wstring, class CBase*> PROTOTYPES;

private:
	// 탐색하고자 하는 ProtoType이 있는지 확인하기.
	class CBase* Find_Prototype(_uint iPrototypeLevelIndex, const _wstring& strProtoTypeTag);


public:
	static CPrototype_Manager* Create(_uint iNumLevels);
	virtual void Free() override;

};

END
