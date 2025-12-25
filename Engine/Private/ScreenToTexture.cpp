#include "ScreenToTexture.h"

CScreenToTexture::CScreenToTexture(LPDIRECT3DDEVICE9 pGraphic_Device)
	:CComponent{ pGraphic_Device }
{
}

CScreenToTexture::CScreenToTexture(const CScreenToTexture& Prototype)
	:CComponent(Prototype)
{
}

HRESULT CScreenToTexture::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CScreenToTexture::Initialize(void* pArg)
{
    SCREENTOTEXTURE_DESC desc = *static_cast<SCREENTOTEXTURE_DESC*>(pArg);

    m_hWnd = desc.hWnd;

	return S_OK;
}

IDirect3DTexture9* CScreenToTexture::ScreenCapture(const _uint posX, const _uint posY, const _uint sizeX, _uint sizeY)
{
    if (sizeX == 0 || sizeY == 0 || m_pGraphic_Device == nullptr)
        return nullptr;

    // 현재 0번 컬러 RenderTarget(BackBuffer) 획득
    IDirect3DSurface9* pBackBuffer = nullptr;
    if (FAILED(m_pGraphic_Device->GetRenderTarget(0, &pBackBuffer)))
        return nullptr;

    D3DSURFACE_DESC bbDesc;
    pBackBuffer->GetDesc(&bbDesc);          // 포맷·MSAA 정보 확인용

    // 백버퍼와 동일 포맷의 렌더타겟 텍스처 생성
    IDirect3DTexture9* pCopyTex = nullptr;
    if (FAILED(m_pGraphic_Device->CreateTexture(
        sizeX, sizeY,                     
        1,                                // MipLevels
        D3DUSAGE_RENDERTARGET,            // GPU RT
        bbDesc.Format,                    // 백버퍼와 같은 포맷
        D3DPOOL_DEFAULT,
        &pCopyTex, nullptr)))
    {
        pBackBuffer->Release();
        return nullptr;
    }

    IDirect3DSurface9* pDstSurf = nullptr;
    pCopyTex->GetSurfaceLevel(0, &pDstSurf);

    // GPU StretchRect : BackBuffer → 텍스처
    RECT src = { static_cast<LONG>(posX),
                 static_cast<LONG>(posY),
                 static_cast<LONG>(posX + sizeX),
                 static_cast<LONG>(posY + sizeY) };

    HRESULT hr = m_pGraphic_Device->StretchRect(
        pBackBuffer, &src,
        pDstSurf, nullptr, 
        D3DTEXF_NONE);

    if (FAILED(hr))
    {
        IDirect3DSurface9* pResolve = nullptr;
        if (SUCCEEDED(m_pGraphic_Device->CreateOffscreenPlainSurface(
            bbDesc.Width, bbDesc.Height,
            bbDesc.Format,
            D3DPOOL_DEFAULT,
            &pResolve, nullptr)))
        {
            if (SUCCEEDED(m_pGraphic_Device->StretchRect
            (
                pBackBuffer, nullptr, 
                pResolve, nullptr,
                D3DTEXF_NONE)))
            {
                m_pGraphic_Device->StretchRect
                (
                    pResolve, &src,
                    pDstSurf, nullptr,
                    D3DTEXF_NONE
                );
            }
            pResolve->Release();
        }
    }

    // 레퍼런스 정리 후 결과 반환
    pDstSurf->Release();
    pBackBuffer->Release();

    return pCopyTex;
}

CScreenToTexture* CScreenToTexture::Create(LPDIRECT3DDEVICE9 pGraphic_Device)
{
	CScreenToTexture* pInstance = new CScreenToTexture(pGraphic_Device);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		Safe_Release(pInstance);
		MSG_BOX(TEXT("Create Failed : CScreenToTexture"));
	}

	return pInstance;
}

CComponent* CScreenToTexture::Clone(void* pArg)
{
	CScreenToTexture* pInstance = new CScreenToTexture(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX(TEXT("Failed to Cloned : CScreenToTexture"));
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CScreenToTexture::Free()
{
	__super::Free();
}
