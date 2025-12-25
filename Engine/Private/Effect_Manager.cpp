#include "Effect_Manager.h"
#include "Layer.h"
#include "GameInstance.h"
#include "GameObject.h"

CEffect_Manager::CEffect_Manager()
	: m_pGameInstance{ CGameInstance::GetInstance() }
{
	Safe_AddRef(m_pGameInstance);
}

HRESULT CEffect_Manager::Initialize()
{
	return S_OK;
}

HRESULT CEffect_Manager::Add_EffectObject(const _wstring& EffectName, _uint iPrototypeLevelIndex, const _wstring& strPrototypeTag, void* pArg)
{
	CEffectObject* pEffectObject = dynamic_cast<CEffectObject*>(
		m_pGameInstance->Clone_Prototype(
			PROTOTYPE::EFFECT, iPrototypeLevelIndex, strPrototypeTag, pArg
		));

	if (nullptr == pEffectObject)
		return E_FAIL;
	
	EFFECT_INFO info{ pEffectObject,false };

	auto iter = m_pEffects.find(EffectName);

	if (iter == m_pEffects.end())
	{
		auto& EffectVector = m_pEffects[EffectName];
		EffectVector.push_back(info);
		m_pEffects.emplace(EffectName, EffectVector);
	}
	else
	{
		iter->second.emplace_back(info);
	}

	return S_OK;
}

void CEffect_Manager::PlayEffects(const _wstring& EffectName, const _float3 vPos)
{
	auto iter = m_pEffects.find(EffectName);
	if (iter == m_pEffects.end())
	{
#ifdef _DEBUG
		MSG_BOX(TEXT("없는 이펙트 이름입니다"));
#endif
		return;
	}
	
	for (auto& Effects : iter->second)
	{
		if (!Effects.isUsing)
		{
			Effects.isUsing = true;
			Effects.vPos = vPos;
			m_ActiveEffects.push_back(&Effects);
			Effects.pEffect->Reset_Effects(vPos);
			return;
		}
	}
	//이펙트가 부족할 경우
	
	CEffectObject* pTemp = dynamic_cast<CEffectObject*>(m_pGameInstance->Clone_Prototype(
		PROTOTYPE::EFFECT, 0, TEXT("Prototype_EffectObject_") + EffectName));
	if (pTemp == nullptr)
		return;

	EFFECT_INFO pInfo{ pTemp,true,vPos };
	iter->second.push_back(pInfo);
	m_ActiveEffects.push_back(&iter->second.back());
	pTemp->Reset_Effects(vPos);
	return;
}

void CEffect_Manager::Update(_float fTimeDelta)
{
	//맵 컨테이너 중 활성화만 리스트로 옮기고 리스트 애들만 실행
	for (auto iter = m_ActiveEffects.begin(); iter != m_ActiveEffects.end();) 
	{
		//위치를 새로 조정
		if ((*iter)->pEffect)
		{

			(*iter)->pEffect->Priority_Update(fTimeDelta);
			(*iter)->pEffect->Update(fTimeDelta);
			(*iter)->pEffect->Late_Update(fTimeDelta);
			if ((*iter)->pEffect->Get_Dead())
			{
				(*iter)->isUsing = false;
				iter = m_ActiveEffects.erase(iter);
			}
			else
				iter++;
		}
		else
			iter++;
	}
}

void CEffect_Manager::Remove_ActiveEffects(const _wstring& EffectName)
{
	//쓸 일 없을듯
	for (auto iter = m_ActiveEffects.begin(); iter != m_ActiveEffects.end();)
	{
		(*iter)->isUsing = false;
		(*iter)->pEffect->Set_Dead();
		iter = m_ActiveEffects.erase(iter);
	}
	m_ActiveEffects.clear();
}

CEffect_Manager* CEffect_Manager::Create()
{
	CEffect_Manager* pInstance = new CEffect_Manager();
	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX(TEXT("Failed to Create : CEffect_Manager"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CEffect_Manager::Free()
{
	__super::Free();

	for (auto iter = m_ActiveEffects.begin(); iter != m_ActiveEffects.end();)
	{
		(*iter)->isUsing = false;
		(*iter)->pEffect->Set_Dead();
		iter = m_ActiveEffects.erase(iter);
	}
	m_ActiveEffects.clear();

	for (auto& Pair : m_pEffects)
	{
		for (auto& Vec : Pair.second)
		{
			Safe_Release(Vec.pEffect);
		}
		Pair.second.clear();
	}
	m_pEffects.clear();

	Safe_Release(m_pGameInstance);

}
