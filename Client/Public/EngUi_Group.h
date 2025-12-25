#pragma once
#include "EndUi.h"
#include "UIObject.h"

class CEngUi_Group : public CUIObject
{
private:
	explicit CEngUi_Group(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CEngUi_Group(const CEngUi_Group& Prototype);
	virtual ~CEngUi_Group() = default;
public:
	virtual HRESULT Initialize(void* pArg); // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype(); // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta);
	virtual void Update(_float fTimeDelta);
	virtual void Late_Update(_float fTimeDelta);
	virtual HRESULT Render();

public:
	void Show();
private:
	HRESULT Ready_Components();
	HRESULT Initialize_Components();
private:
	CEndUi* m_pEndUi = { nullptr };
	CEndUi* m_pOfUi = { nullptr };
	CEndUi* m_pChapterUi = { nullptr };

	bool isDone = false;

public:
	static CEngUi_Group* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg);
	virtual void Free();
};

