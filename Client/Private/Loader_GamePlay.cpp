#include "Loader_GamePlay.h"
#include "OChunk.h"

HRESULT CLoader_GamePlay::Loading_Resource(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_NormalBlock")
		, CTexture::Create(pGraphic_Device, TEXTURE::CUBE
			, TEXT("../Resources/Textures/Objects/Block/NormalBlock%d.dds"), 1))))
		return E_FAIL;

#pragma region OChunk Texture
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_Body")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Body.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_Pelvis")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Pelvis.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_Belly")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Belly.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_Head")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Head.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_Tooth")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Tooth.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_Jaw")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Jaw.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_Arm_Left")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/FirstArm.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_Arm_Right")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/FirstArm.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_Hand_Left")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Hand_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_Hand_Right")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Hand_Right.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_Foot_Left")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Foot_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_Foot_Right")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/Foot_Right.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_EyeBrew_Left")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/EyeBrew_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_EyeBrew_Right")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/Parts/EyeBrew_Right.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_EyeBrew_Left_Stun")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/SubParts/EyeBrew_Left_Stun.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_Component_Texture_OChunkPart_EyeBrew_Right_Stun")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Boss/OChunk/SubParts/EyeBrew_Right_Stun.png"), 1))))
		return E_FAIL;
#pragma endregion

#pragma region GameObject
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_GameObject_NormalBlock")
		, CNormalBlock::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_GAMEPLAY)
		, TEXT("Prototype_GameObject_OChunk")
		, COChunk::Create(pGraphic_Device))))
		return E_FAIL;
#pragma endregion

	return S_OK;
}


