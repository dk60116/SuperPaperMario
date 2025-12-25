#include "Renderer.h"
#include "GameObject.h"

CRenderer::CRenderer(LPDIRECT3DDEVICE9 pGraphic_Device)
	: m_pGraphic_Device{ pGraphic_Device }
{
	Safe_AddRef(m_pGraphic_Device);
}

HRESULT CRenderer::Add_RenderGroup(RENDERGROUP eRenderGroup, CGameObject* pGameObject)
{
	m_RenderObjects[ENUM_CLASS(eRenderGroup)].push_back(pGameObject);
	Safe_AddRef(pGameObject); // 게임 오브젝트 주소에 대한 참조 포인터 증가.

	return S_OK;
}

HRESULT CRenderer::Draw()
{
	if (FAILED(Render_Priority()))
		return E_FAIL;
	if (FAILED(Render_BackGround()))
		return E_FAIL;
	if (FAILED(Render_NonBlend()))
		return E_FAIL;
	if (FAILED(Render_Blend()))
		return E_FAIL;
	if (FAILED(Render_LateBlend()))
		return E_FAIL;
	if (FAILED(Render_RealLateBlend()))
		return E_FAIL;
	if (FAILED(Render_UI()))
		return E_FAIL;
	if (FAILED(Render_Fade()))
		return E_FAIL;
	if (FAILED(Render_Title()))
		return E_FAIL;

	return S_OK;
}

HRESULT CRenderer::Render_Priority()
{
	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_PRIORITY)])
	{
		if (FAILED(pRenderObject->Render()))
			return E_FAIL;
		Safe_Release(pRenderObject); // 그리고 난 뒤 지웁니다.
	}

	m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_PRIORITY)].clear();

	return S_OK;
}

HRESULT CRenderer::Render_BackGround()
{
	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_BACKGROUND)])
	{
		if (FAILED(pRenderObject->Render()))
			return E_FAIL;
		Safe_Release(pRenderObject); // 그리고 난 뒤 지웁니다.
	}

	m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_BACKGROUND)].clear();
	return S_OK;
}

HRESULT CRenderer::Render_NonBlend()
{
	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_NONBLEND)])
	{
		if (FAILED(pRenderObject->Render()))
			return E_FAIL;
		Safe_Release(pRenderObject); // 그리고 난 뒤 지웁니다.		
	}

	m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_NONBLEND)].clear();
	return S_OK;
}

HRESULT CRenderer::Render_Blend()
{
	m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_BLEND)].sort([](CGameObject* pSour, CGameObject* pDest)->_bool {
		return pSour->Get_CamDistance() > pDest->Get_CamDistance();
		});

	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_BLEND)])
	{
		if (pRenderObject->Get_CamDistance() < 30.f)
			if (FAILED(pRenderObject->Render()))
				return E_FAIL;
		Safe_Release(pRenderObject); // 그리고 난 뒤 지웁니다.
	}

	m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_BLEND)].clear();
	return S_OK;
}

HRESULT CRenderer::Render_LateBlend()
{
	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_LATEBLEND)])
	{
		if (pRenderObject->Get_CamDistance() < 50.f)
			if (FAILED(pRenderObject->Render()))
				return E_FAIL;
		Safe_Release(pRenderObject); // 그리고 난 뒤 지웁니다.		
	}

	m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_LATEBLEND)].clear();
	return S_OK;
}

HRESULT CRenderer::Render_RealLateBlend()
{
	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_REALLATEBLEND)])
	{
		if (pRenderObject->Get_CamDistance() < 50.f)
			if (FAILED(pRenderObject->Render()))
				return E_FAIL;
		Safe_Release(pRenderObject); // 그리고 난 뒤 지웁니다.		
	}

	m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_REALLATEBLEND)].clear();
	return S_OK;
}

HRESULT CRenderer::Render_UI()
{
	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_UI)])
	{
		if (FAILED(pRenderObject->Render()))
			return E_FAIL;
		Safe_Release(pRenderObject); // 그리고 난 뒤 지웁니다.
	}
	m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_UI)].clear();
	return S_OK;
}

HRESULT CRenderer::Render_Fade()
{
	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_FADE)])
	{
		if (FAILED(pRenderObject->Render()))
			return E_FAIL;
		Safe_Release(pRenderObject); // 그리고 난 뒤 지웁니다.
	}
	m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_FADE)].clear();
	return S_OK;
}

HRESULT CRenderer::Render_Title()
{
	for (auto& pRenderObject : m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_TITLE)])
	{
		if (FAILED(pRenderObject->Render()))
			return E_FAIL;
		Safe_Release(pRenderObject); // 그리고 난 뒤 지웁니다.
	}
	m_RenderObjects[ENUM_CLASS(RENDERGROUP::RG_TITLE)].clear();

	return S_OK;
}

CRenderer* CRenderer::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	return new CRenderer(pGraphic_Device);
}

void CRenderer::Free()
{
	__super::Free();
	for (size_t i = 0; i < ENUM_CLASS(RENDERGROUP::RG_END); i++)
	{
		for (auto& pRenderObject : m_RenderObjects[i])
			Safe_Release(pRenderObject);

		m_RenderObjects[i].clear();
	}


	Safe_Release(m_pGraphic_Device);
}
