#pragma once

#include "Component.h"
#include "Animation.h"

BEGIN(Client)

class CAnimator2D final : public CComponent
{
public:
	typedef struct tagAnimatorDesc
	{
		class CModularCreature* creature = nullptr;
		wstring name = L"";
	}ANIMATORDESC;

private:
	CAnimator2D(LPDIRECT3DDEVICE9 pGraphic_Device);
	CAnimator2D(const CAnimator2D& Prototype);
	virtual ~CAnimator2D() = default;

public:
	virtual HRESULT Initialize(void* pArg = nullptr) override;
	virtual HRESULT Initialize_Prototype() override;

	static CAnimator2D* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CComponent* Clone(void* pArg) override;
	virtual void Free() override;

public:
	void Add_Animation(const wstring key, CAnimation* anim);
	void ChangeAnimation(const wstring animation);
	void Play(const _bool loop = true);
	void Play_LinkedAnimation(vector<wstring> animationlist, const _float defaultDuration = 0.5f, const _bool loop = true);
	void Pause();
	void Stop();
	void Reset();
	void Update(_float _fTimeDelta);

public:
	wstring Get_PlayingAnimationName() const;
	bool Has_Animation(const wstring& name) const;

	void StopLink();

private:
	virtual HRESULT Ready_Components(ANIMATORDESC desc);

private:
	_bool m_bIsPlaying = false, m_bLoop = false, m_bLinkedMode = false, m_bLinkedLoop = false;
	_uint m_iLinkedIndex = 0;
	_float m_fPlayTime = 0.f;
	vector<_float> m_vPlayTim_Link = {};
	wstring m_strName = L"", m_strCrtAnmName = L"";
	class CModularCreature* m_pCreature = nullptr;
	CAnimation* m_pCrtAnimation = nullptr;
	vector<CAnimation*> m_vAnimation_Link = {};
	vector<wstring> m_vAnimationName_Link = {};
	map<wstring, class CAnimation*> m_mAnimationList = {};
	_float m_fDefaultLinkDuration = 0.2f;
};

END

