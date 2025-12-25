#include "Loader_ObjectEdit.h"

HRESULT CLoader_ObjectEdit::Loading_Resource(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
	Add_Prototype_Component(pGraphic_Device, pGameInstance);
	Add_Prototype_GameObject(pGraphic_Device, pGameInstance);

	Add_Prototype_Platform(pGraphic_Device, pGameInstance);
	Add_Prototype_Block(pGraphic_Device, pGameInstance);

	return S_OK;
}

HRESULT CLoader_ObjectEdit::Add_Prototype_Block(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_Mushroom")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Objects/Item/Mushroom%d.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_Coin")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Objects/Item/Coin%d.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_QuestionBlock")
		, CTexture::Create(pGraphic_Device, TEXTURE::CUBE
			, TEXT("../Resources/Textures/Objects/Block/QuestionBlock%d.dds"), 2))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_NormalBlock")
		, CTexture::Create(pGraphic_Device, TEXTURE::CUBE
			, TEXT("../Resources/Textures/Objects/Block/NormalBlock%d.dds"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_BrokenBlock_Effect")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Objects/Block/BrokenBlockEffect%d.png"), 1))))
		return E_FAIL;


	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_BrokenBlock")
		, CTexture::Create(pGraphic_Device, TEXTURE::CUBE
			, TEXT("../Resources/Textures/Objects/Block/BrokenBlock%d.dds"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_QusetionBlock")
		, CQuestionBlock::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_Coin")
		, CCoin::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_Mushroom")
		, CMushroom::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_NormalBlock")
		, CNormalBlock::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_BrokenBlock")
		, CBrokenBlock::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_BrokenBlockEffect")
		, CBlockBrokenEffect::Create(pGraphic_Device))))
		return E_FAIL;

	return S_OK;
}

HRESULT CLoader_ObjectEdit::Add_Prototype_Platform(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_JumpPlatform")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Objects/Platform/JumpPlatform%d.dds"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_JumpPlatform")
		, CJumpPlatform::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_Elevator")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Objects/Trigger/Elevator/Elevator%d.png"), 2))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_ElevatorGroup")
		, CElevatorGroup::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_ElevatorSpot")
		, CElevatorSpot::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_Elevator")
		, CElevator::Create(pGraphic_Device))))
		return E_FAIL;



	return S_OK;
}


HRESULT CLoader_ObjectEdit::Add_Prototype_Component(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
	

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_Door")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Objects/Trigger/Door/Door%d.png"), 3))))
		return E_FAIL;

	

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_PlayerHP")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Player/PlayerHP.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_PlayerScore")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Player/PlayerScore.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_PlayerCoin")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Player/PlayerCoin.png"), 1))))
		return E_FAIL;
	return S_OK;

#pragma region 우혁 임시 추가

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_KoopaPart_Shell"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Shell.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_KoopaPart_Foot_Left"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Foot.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_KoopaPart_Wing"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Wing.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_KoopaPart_Body"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Body.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_KoopaPart_Head"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Head.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_KoopaPart_Chin"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Chin.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_KoopaPart_Neck"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Neck.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_KoopaPart_Foot_Right"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Foot.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_KoopaPart_Arm_Left"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Arm_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_KoopaPart_Arm_Right"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Arm_Right.png"), 1))))
		return E_FAIL;

#pragma endregion
}

HRESULT CLoader_ObjectEdit::Add_Prototype_GameObject(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{


	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_Door")
		, CDoor::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_LeftDoor")
		, CLeftDoor::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_RightDoor")
		, CRightDoor::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_BlackDoor")
		, CBlackDoor::Create(pGraphic_Device))))
		return E_FAIL;

	/* UI */
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_PlayerUIGroup")
		, CPlayerUIGroup::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_PlayerHPUI")
		, CPlayerHPUI::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_PlayerScoreUI")
		, CPlayerScoreUI::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_PlayerCoinUI")
		, CPlayerCoinUI::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_PlayerHPFontUI"),
		CPlayerHPFont::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_PlayerScoreFontUI"),
		CPlayerScoreFont::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_PlayerCoinFontUI"),
		CPlayerCoinFont::Create(pGraphic_Device))))
		return E_FAIL;

	/* Prototype_GameObject_Mario*/
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_GameObject_Mario"),
		CMario::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_GameObject_Koopa"),
		CKoopa::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_GameObject_KoopaShell"),
		CKoopaShell::Create(pGraphic_Device))))
		return E_FAIL;

	return S_OK;
}

