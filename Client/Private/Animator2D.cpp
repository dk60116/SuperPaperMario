#include "Animator2D.h"

CAnimator2D::CAnimator2D(LPDIRECT3DDEVICE9 pGraphic_Device)
	:CComponent{ pGraphic_Device }
{
}

CAnimator2D::CAnimator2D(const CAnimator2D& Prototype)
	:CComponent(Prototype)
{
}

HRESULT CAnimator2D::Initialize(void* pArg)
{
	ANIMATORDESC* pAnimatorDesc = static_cast<ANIMATORDESC*>(pArg);

	if (FAILED(Ready_Components(*pAnimatorDesc)))
		return E_FAIL;

	return S_OK;
}

HRESULT CAnimator2D::Initialize_Prototype()
{
	return S_OK;
}

CAnimator2D* CAnimator2D::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CAnimator2D* pInstance = new CAnimator2D(pGraphic_Device);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Create Failed : CAnimator2D"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

CComponent* CAnimator2D::Clone(void* pArg)
{
	CAnimator2D* pInstance = new CAnimator2D(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CAnimator2D"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CAnimator2D::Free()
{
	__super::Free();

	for (auto& pair : m_mAnimationList)
	{
		pair.second->Free();
		Safe_Release(pair.second);
	}
}

HRESULT CAnimator2D::Ready_Components(ANIMATORDESC desc)
{
	m_pCreature = desc.creature;
	m_strName = desc.name;
	m_mAnimationList = {};

	return S_OK;
}

void CAnimator2D::Add_Animation(const wstring key, CAnimation* anim)
{
	m_mAnimationList.emplace(key, anim);

	if (m_mAnimationList.size() <= 1)
		m_pCrtAnimation = anim;
}

void CAnimator2D::ChangeAnimation(const wstring animation)
{
	if (m_strCrtAnmName != animation)
		Stop();

	m_strCrtAnmName = animation;

	m_pCrtAnimation = m_mAnimationList[animation];
}

void CAnimator2D::Play(const _bool _loop)
{
	m_bLoop = _loop;
	m_pCrtAnimation->Play();
	m_bIsPlaying = true;
}

void CAnimator2D::Play_LinkedAnimation(vector<wstring> animationlist, const _float defaultDuration, const _bool loop)
{
	Stop();

	m_vAnimationName_Link = animationlist;
	m_vAnimation_Link.clear();

	// 2) 이름 → 포인터 변환
	for (const auto& key : animationlist)
	{
		auto it = m_mAnimationList.find(key);
		if (it != m_mAnimationList.end() && it->second)
			m_vAnimation_Link.emplace_back(it->second);
	}

	if (m_vAnimation_Link.empty())
		return;

	// 3) 모드·인덱스 설정
	m_bLinkedMode = true;
	m_bLinkedLoop = loop;
	m_iLinkedIndex = 0;

	// 4) 첫 애니메이션부터 재생
	m_pCrtAnimation = m_vAnimation_Link[0];
	m_strCrtAnmName = m_vAnimationName_Link[0];
	m_pCrtAnimation->Play();

	m_bIsPlaying = true;
	m_fPlayTime = 0.f;

	m_fDefaultLinkDuration = defaultDuration;
}

void CAnimator2D::Pause()
{
}

void CAnimator2D::Stop()
{
	m_bIsPlaying = false;
	m_fPlayTime = 0.f;
	m_pCrtAnimation->Stop();
}

void CAnimator2D::Reset()
{
}

void CAnimator2D::Update(_float _fTimeDelta)
{
	if (!m_pCrtAnimation || !m_bIsPlaying)
		return;

	m_fPlayTime += _fTimeDelta;
	m_pCrtAnimation->Update(_fTimeDelta);

	// ───── 일반 단일 재생 모드 ─────
	if (!m_bLinkedMode)
	{
		if (m_fPlayTime >= m_pCrtAnimation->Get_FullTime())
		{
			m_fPlayTime = 0.f;
			if (m_bLoop)
				m_pCrtAnimation->Play();   // 다시 시작
			else
				m_bIsPlaying = false;
		}
		return;
	}

	_float fullTime = m_pCrtAnimation->Get_FullTime();

	if (fullTime > m_fDefaultLinkDuration)
		fullTime = m_fDefaultLinkDuration;

	// ───── Linked 재생 모드 ─────
	if (m_fPlayTime >= fullTime)
	{
		m_fPlayTime = 0.f;
		++m_iLinkedIndex;

		if (m_iLinkedIndex >= m_vAnimation_Link.size())   // 리스트 끝
		{
			if (m_bLinkedLoop)
			{
				m_iLinkedIndex = 0;                   // 다시 처음부터
			}
			else
			{
				m_bIsPlaying = false;
				m_bLinkedMode = false;
				return;
			}
		}

		// 다음 애니메이션으로 전환
		m_pCrtAnimation = m_vAnimation_Link[m_iLinkedIndex];
		m_strCrtAnmName = m_vAnimationName_Link[m_iLinkedIndex];
		m_pCrtAnimation->Play();
	}
}

wstring CAnimator2D::Get_PlayingAnimationName() const
{
	return m_strCrtAnmName;
}

bool CAnimator2D::Has_Animation(const wstring& name) const
{
	return m_mAnimationList.find(name) != m_mAnimationList.end();
}

void CAnimator2D::StopLink()
{
	m_bLinkedMode = false;
	m_bLinkedLoop = false;
}
