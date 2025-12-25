#include "EngUi_Group.h"

CEngUi_Group::CEngUi_Group(LPDIRECT3DDEVICE9 pGraphic_Device)
	: CUIObject{ pGraphic_Device }
{
}

CEngUi_Group::CEngUi_Group(const CEngUi_Group& Prototype)
	: CUIObject(Prototype)
{
}

HRESULT CEngUi_Group::Initialize(void* pArg)
{
	m_iLevel = ENUM_CLASS(LEVEL::LEVEL_MAIN3);
	if (FAILED(Ready_Components()))
		return E_FAIL;
	if (FAILED(Initialize_Components()))
		return E_FAIL;
	m_pGameInstance->Subscribe(ENUM_CLASS(LEVEL::LEVEL_MAIN3), TEXT("Show_End"), this, [this](void*) {
		this->Show();
		});
	return S_OK;
}

HRESULT CEngUi_Group::Initialize_Prototype()
{
	return S_OK;
}

void CEngUi_Group::Priority_Update(_float fTimeDelta)
{
}

void CEngUi_Group::Update(_float fTimeDelta)
{
	// Update logic for the UI group can be added here.
	// For now, we will just call the base class update.
	if (!isDone)
		return;

	if (m_pEndUi)
		m_pEndUi->Update(fTimeDelta);

}

void CEngUi_Group::Late_Update(_float fTimeDelta)
{
	if (!isDone)
		return;

	if (m_pEndUi)
		m_pEndUi->Late_Update(fTimeDelta);
}

HRESULT CEngUi_Group::Render()
{
	return S_OK;
}

void CEngUi_Group::Show()
{
	isDone = true;
	m_pGameInstance->Publish(ENUM_CLASS(LEVEL::LEVEL_STATIC), TEXT("Set_Dark"));
}

HRESULT CEngUi_Group::Ready_Components()
{
	CEndUi::tagEndUiDesc eEndUiDesc;
	eEndUiDesc.eLevel = LEVEL::LEVEL_MAIN3;
	eEndUiDesc.start_pos = _float2(640, -500);
	eEndUiDesc.end_pos = _float2(640, 360);
	eEndUiDesc.size = _float2(700, 700);
	eEndUiDesc.flight_time = 1.f; // 1초 동안 비행
	eEndUiDesc.strTextureTag = TEXT("Prototype_Component_Texture_End");
	CBase* pClone{ nullptr };
	pClone = m_pGameInstance
		->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(LEVEL::LEVEL_MAIN3)
			, TEXT("Prototype_GameObject_End_Ui"), &eEndUiDesc);
	if (nullptr == pClone)
		return E_FAIL;
	m_pEndUi = dynamic_cast<CEndUi*>(pClone);



	//eEndUiDesc.eLevel = LEVEL::LEVEL_LOGO;
	//eEndUiDesc.start_pos = _float2(640, 360);
	//eEndUiDesc.end_pos = _float2(640, 360);
	//eEndUiDesc.size = _float2(1300, 1300);
	//eEndUiDesc.flight_time = 1.f; // 1초 동안 비행 
	//eEndUiDesc.strTextureTag = TEXT("Prototype_Component_Texture_Of");
	//pClone = { nullptr };
	//pClone = m_pGameInstance
	//	->Clone_Prototype(PROTOTYPE::GAMEOBJECT, ENUM_CLASS(LEVEL::LEVEL_MAIN3)
	//		, TEXT("Prototype_GameObject_End_Ui"), &eEndUiDesc);
	//if (nullptr == pClone)
	//	return E_FAIL;
	//m_pOfUi = dynamic_cast<CEndUi*>(pClone);


	return S_OK;
}

HRESULT CEngUi_Group::Initialize_Components()
{
	return S_OK;
}

CEngUi_Group* CEngUi_Group::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CEngUi_Group* pInstance = new CEngUi_Group(pGraphic_Device);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX(TEXT("Failed to Created : CEngUi_Group"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

CGameObject* CEngUi_Group::Clone(void* pArg)
{
	CEngUi_Group* pInstance = new CEngUi_Group(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CEngUi_Group"));
		Safe_Release(pInstance);
	}
	return pInstance;
}

void CEngUi_Group::Free()
{
	__super::Free();
	Safe_Release(m_pEndUi);
}
