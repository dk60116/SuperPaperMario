#include "Loader_Main3.h"
#include"Effect_Star.h"
#include "Effect_Monster_Dead.h"
#include "OChunk.h"
#include"Effect_Monster_Dead.h"
#include "EndUi.h"
#include "EngUi_Group.h"

HRESULT CLoader_Main3::Loading_Resource(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
	// Add Component
	if (FAILED(Add_Prototype_Component(pGraphic_Device, pGameInstance)))
	{
		MSG_BOX(TEXT("Failed to Add_Prototype_Component in CLoader_Main3"));
		return E_FAIL;
	}

	// Add GameObject
	if (FAILED(Add_Prototype_GameObject(pGraphic_Device, pGameInstance)))
	{
		MSG_BOX(TEXT("Failed to Add_Prototype_GameObject in CLoader_Main3"));
		return E_FAIL;
	}

	//Add_Prototype_Ochunk(pGraphic_Device, pGameInstance);

	// 그냥 컴포넌트 따로 , 오브젝트 따로 넣어두지 말고 최소 단위끼리 묶어 놓죠 
	Add_Prototype_Block(pGraphic_Device, pGameInstance);
	Add_Prototype_Cube(pGraphic_Device, pGameInstance);
	Add_Prototype_Effect(pGraphic_Device, pGameInstance);
	Add_Prototype_Platform(pGraphic_Device, pGameInstance);
	Add_Prototype_Final(pGraphic_Device, pGameInstance);

	return S_OK;
}

HRESULT CLoader_Main3::Add_Prototype_Component(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_BackGround"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Tile/BackGround%d.png"), 4))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_Sky"),
		CTexture::Create(pGraphic_Device, TEXTURE::CUBE, TEXT("../Resources/Textures/Tile/Sky/SkyBox%d.dds"), 1))))
		return E_FAIL;


#pragma region OChunk Texture
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_Body")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Body.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_Pelvis")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Pelvis.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_Belly")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Belly.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_Head")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Head.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_Tooth")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Tooth.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_Jaw")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Jaw.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_Arm_Left")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/FirstArm.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_Arm_Right")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/FirstArm.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_Hand_Left")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Hand_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_Hand_Right")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Hand_Right.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_Foot_Left")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Foot_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_Foot_Right")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Foot_Right.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_EyeBrew_Left")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/EyeBrew_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_EyeBrew_Right")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/EyeBrew_Right.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_EyeBrew_Left_Stun")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/SubParts/EyeBrew_Left_Stun.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_OChunkPart_EyeBrew_Right_Stun")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/SubParts/EyeBrew_Right_Stun.png"), 1))))
		return E_FAIL;
#pragma endregion

#pragma region Koopa_Troopa

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_KoopaPart_Shell"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Shell.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_KoopaPart_Foot_Left"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Foot.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_KoopaPart_Wing_Left"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Wing.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_KoopaPart_Wing_Right"),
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

#pragma region UI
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
#pragma endregion


	return S_OK;
}

HRESULT CLoader_Main3::Add_Prototype_GameObject(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
	/*
	* UI
	*/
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

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_GameObject_Mario"),
		CMario::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_GameObject_ParallaxBackGround"),
		CBackground_Parallax::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_GameObject_Sky"),
		CSky::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_GameObject_Koopa"),
		CKoopa::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_GameObject_KoopaShell"),
		CKoopaShell::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_GameObject_OChunk"),
		COChunk::Create(pGraphic_Device))))
		return E_FAIL;

	return S_OK;
}

//HRESULT CLoader_Main3::Add_Prototype_Ochunk(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
//{
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_Body")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Body.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_Pelvis")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Pelvis.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_Belly")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Belly.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_Head")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Head.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_Tooth")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Tooth.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_Jaw")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Jaw.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_Arm_Left")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/Parts/FirstArm.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_Arm_Right")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/Parts/FirstArm.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_Hand_Left")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Hand_Left.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_Hand_Right")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Hand_Right.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_Foot_Left")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Foot_Left.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_Foot_Right")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Foot_Right.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_EyeBrew_Left")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/Parts/EyeBrew_Left.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_EyeBrew_Right")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/Parts/EyeBrew_Right.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_EyeBrew_Left_Stun")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/SubParts/EyeBrew_Left_Stun.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_Component_Texture_OChunkPart_EyeBrew_Right_Stun")
//		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
//			, TEXT("../Resources/Textures/Boss/OChunk/SubParts/EyeBrew_Right_Stun.png"), 1))))
//		return E_FAIL;
//
//	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
//		, TEXT("Prototype_GameObject_OChunk")
//		, COChunk::Create(pGraphic_Device))))
//		return E_FAIL;
//
//	return S_OK;
//}

HRESULT CLoader_Main3::Add_Prototype_Block(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
	/* Question 블록 내부 아이템 */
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
		, TEXT("Prototype_Component_Texture_BrokenBlock")
		, CTexture::Create(pGraphic_Device, TEXTURE::CUBE
			, TEXT("../Resources/Textures/Objects/Block/BrokenBlock%d.dds"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_QusetionBlock")
		, CQuestionBlock::Create(pGraphic_Device))))
		return E_FAIL;

	/* Question 블록 내부 아이템 */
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


	// 여긴 문이여 
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_Door")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Objects/Trigger/Door/Door%d.png"), 3))))
		return E_FAIL;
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

	// 여긴 스킬 UI여

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_Skill")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Skill/skill%d.png"), 11))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_Skill_bar")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Skill/skill_bar.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_Skill_Ui")
		, CSkill_Ui::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_Skill_Bar_Ui")
		, CSkill_Bar_Ui::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_Skill_Group")
		, CSkill_Group::Create(pGraphic_Device))))
		return E_FAIL;

	return S_OK;
}

HRESULT CLoader_Main3::Add_Prototype_Cube(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_QuestionBlockBase")
		, CTexture::Create(pGraphic_Device, TEXTURE::CUBE
			, TEXT("../Resources/Textures/Tile/cube%d.dds"), 5))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_Tile"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Tile/Tile%d.png"), 18))))
		return E_FAIL;
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_SandCube")
		, CTexture::Create(pGraphic_Device, TEXTURE::CUBE
			, TEXT("../Resources/Textures/Tile/Sand/sand%d.dds"), 31))))
		return E_FAIL;
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_GameObject_Static_Tile"),
		CStatic_Tile::Create(pGraphic_Device))))
		return E_FAIL;


	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_Static_Cube")
		, CStatic_Cube::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_Collider_Cube")
		, CCollider_Cube::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_Dest_Cube")
		, CDest_Cube::Create(pGraphic_Device))))
		return E_FAIL;
	return S_OK;
}

HRESULT CLoader_Main3::Add_Prototype_Platform(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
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

HRESULT CLoader_Main3::Add_Prototype_Effect(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{


	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_BrokenBlock_Effect")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Objects/Block/BrokenBlockEffect%d.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_BrokenBlockEffect")
		, CBlockBrokenEffect::Create(pGraphic_Device))))
		return E_FAIL;

	return S_OK;
}

HRESULT CLoader_Main3::Add_Prototype_Final(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_End")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/End.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_Of")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Of.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_Component_Texture_Chapter")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/UI/Chapter.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_End_Ui")
		, CEndUi::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_End_Ui_Group")
		, CEngUi_Group::Create(pGraphic_Device))))
		return E_FAIL;

	return S_OK;
}



