#include "Loader_MapEdit.h"

HRESULT CLoader_MapEdit::Add_Prototype_BackGround(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_Component_Texture_BackGround"),
		CTexture::Create(pGraphic_Device, TEXTURE::RECT, TEXT("../Resources/Textures/Tile/BackGround%d.png"), 3))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level), TEXT("Prototype_GameObject_ParallaxBackGround"),
		CBackground_Parallax::Create(pGraphic_Device))))
		return E_FAIL;
	return S_OK;
}

HRESULT CLoader_MapEdit::Add_Prototype_Block(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
	/* Question Block 내부 아이템 */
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

	/* Question Block 내부 아이템 */
	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_Coin")
		, CCoin::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_Mushroom")
		, CMushroom::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_QusetionBlock")
		, CQuestionBlock::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_NormalBlock")
		, CNormalBlock::Create(pGraphic_Device))))
		return E_FAIL;

	if (FAILED(pGameInstance->Add_Prototype(ENUM_CLASS(m_eCur_Level)
		, TEXT("Prototype_GameObject_BrokenBlock")
		, CBrokenBlock::Create(pGraphic_Device))))
		return E_FAIL;
	return S_OK;
}

HRESULT CLoader_MapEdit::Add_Prototype_Cube(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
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


HRESULT CLoader_MapEdit::Loading_Resource(LPDIRECT3DDEVICE9 pGraphic_Device, CGameInstance* pGameInstance)
{
	Add_Prototype_BackGround(pGraphic_Device, pGameInstance);
	Add_Prototype_Block(pGraphic_Device, pGameInstance);
	Add_Prototype_Cube(pGraphic_Device, pGameInstance);

	return S_OK;
}

