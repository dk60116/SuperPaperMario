#include "Loader_Monster.h"
HRESULT CLoader_Monster::Loading_Resource(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
#pragma region Component


#pragma endregion

#pragma region Goomba

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER)
		, TEXT("Prototype_Component_Texture_GoombaPart_Body")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Monster/Goomba/Goomba_Body.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER)
		, TEXT("Prototype_Component_Texture_GoombaPart_Body_Hurt")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Monster/Goomba/Goomba_Body.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER)
		, TEXT("Prototype_Component_Texture_GoombaPart_Head_Hurt")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Monster/Goomba/Goomba_Head_Hurt.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER)
		, TEXT("Prototype_Component_Texture_GoombaPart_Head")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Monster/Goomba/Goomba_Head.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER)
		, TEXT("Prototype_Component_Texture_GoombaPart_Foot_Right")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Monster/Goomba/Goomba_Foot_Right.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER)
		, TEXT("Prototype_Component_Texture_GoombaPart_Foot_Left")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Monster/Goomba/Goomba_Foot_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER)
		, TEXT("Prototype_Component_Texture_GoombaPart_Foot_Hurt_Right")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Monster/Goomba/Goomba_Foot_Hurt_Right.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER)
		, TEXT("Prototype_Component_Texture_GoombaPart_Foot_Hurt_Left")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Monster/Goomba/Goomba_Foot_Hurt_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER)
		, TEXT("Prototype_Component_Texture_GoombaPart_Mouth_Hurt")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Monster/Goomba/Goomba_Mouth4.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER)
		, TEXT("Prototype_Component_Texture_GoombaPart_Mouth")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Monster/Goomba/Goomba_Mouth0.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER)
		, TEXT("Prototype_Component_Texture_GoombaPart_EyeBrush_Left")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Monster/Goomba/Goomba_EyeBrush_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER)
		, TEXT("Prototype_Component_Texture_GoombaPart_EyeBrush_Right")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Monster/Goomba/Goomba_EyeBrush_Right.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER)
		, TEXT("Prototype_Component_Texture_GoombaPart_EyeBrush_Hurt_Left")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Monster/Goomba/Goomba_EyeBrush_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER)
		, TEXT("Prototype_Component_Texture_GoombaPart_EyeBrush_Hurt_Right")
		, CTexture::Create(pGraphic_Device, TEXTURE::RECT
			, TEXT("../Resources/Textures/Monster/Goomba/Goomba_EyeBrush_Right.png"), 1))))
		return E_FAIL;
#pragma endregion

#pragma region Koopa

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_Component_Texture_KoopaPart_Shell"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Shell.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_Component_Texture_KoopaPart_Foot_Left"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Foot.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_Component_Texture_KoopaPart_Wing"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Wing.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_Component_Texture_KoopaPart_Body"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Body.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_Component_Texture_KoopaPart_Head"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Head.png"), 1))))
		return E_FAIL;
	
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_Component_Texture_KoopaPart_Chin"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Chin.png"), 1))))
		return E_FAIL;
	
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_Component_Texture_KoopaPart_Neck"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Neck.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_Component_Texture_KoopaPart_Foot_Right"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Foot.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_Component_Texture_KoopaPart_Arm_Left"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Arm_Left.png"), 1))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_Component_Texture_KoopaPart_Arm_Right"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Monster/Koopa/Koopa_Arm_Right.png"), 1))))
		return E_FAIL;

#pragma endregion

#pragma region GameObject

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_GameObject_Goomba"),
		CGoomba::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_GameObject_Koopa"),
		CKoopa::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_GameObject_KoopaShell"),
		CKoopaShell::Create(pGraphic_Device))))
		return E_FAIL;
#pragma endregion


#pragma region Effect
	//if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_Component_Texture_DamageEffect_Star"),
	//	CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/UI/Damage/DamageStar.png"), 1))))
	//	return E_FAIL;
	//	
	//if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(LEVEL::LEVEL_MONSTER), TEXT("Prototype_GameObject_DamageEffect_Star"),
	//	CDamagefont::Create(pGraphic_Device))))
	//	return E_FAIL;


#pragma endregion
	return S_OK;
}
