#pragma once
//#include "Client_Defines.h"
#include "GameObject.h"

BEGIN(Engine)
class CVIBuffer_Rect;
class CTransform;
class CTexture;
class CGameInstance;
END


BEGIN(Client)
class CBackground_Parallax final : public Engine::CGameObject
{
public:
	typedef struct tagParallaxBackgroundDesc : public tagBaseStructDesc
	{
		float parallaxFactor;
		int textureId; // 배경 텍스처 ID
		float fScale = { 1.f }; // 배경 스케일
		float fHeight_offset = { 0.f };
	}ParallaxBackgroundDesc;
protected:
	explicit CBackground_Parallax(LPDIRECT3DDEVICE9 pGraphic_Device);
	explicit CBackground_Parallax(const CBackground_Parallax& Prototype);
	virtual ~CBackground_Parallax() = default;

public:
	virtual HRESULT Initialize(void* pArg) override; // 일반 객체 초기화.
	virtual HRESULT Initialize_Prototype() override; // 원본 객체 초기화
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	/* 멤버 변수를 직접 들고 있을 때 */
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CTransform* m_pTransformCom = { nullptr };
	CTransform* m_pTransformCom1 = { nullptr };
	CTransform* m_pTransformCom2 = { nullptr };
	CTexture* m_pTextureCom = { nullptr };

private:
	HRESULT Ready_Components(void* pArg);

	///* 밥먹고 와서 구현해볼거  아래에 회전 공식도 넣어야 할 듯 
	//예를 들어서 카메라가 반시계로 회전하면 배경이 오른쪽으로 이동하도록 
	// float cameraX = ...; // 플레이어 또는 카메라 위치
	_float m_fParallax_factor = { 0.f }; // 0.0~1.0 사이 값
	int m_iTextureId = { 0 }; // 배경 텍스처 ID
	_float4x4					m_ViewMatrix{}, m_ProjMatrix{};
	_float m_fScale = { 1.f };
	_float m_fHeight_offset = { 0.f }; // 배경 높이 오프셋
	float base_pos = { 0.f }; // 배경 위치를 계산하기 위한 기준값
	// float backgroundX = cameraX * parallaxFactor;

	// 각 레이어별로 parallaxFactor를 다르게 해서 그려줍니다
	// DrawSprite(backgroundTexture, backgroundX, y);


public:
	static CBackground_Parallax* Create(LPDIRECT3DDEVICE9 pGraphic_Device);
	virtual CGameObject* Clone(void* pArg = nullptr) override;
	virtual void Free() override;

};
END