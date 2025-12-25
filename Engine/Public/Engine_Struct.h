#ifndef Engine_Struct_h__
#define Engine_Struct_h__

namespace Engine
{
	typedef struct tagEngineDesc
	{
		HWND			hWnd;
		WINMODE			eWinMode;
		unsigned int	iWinSizeX, iWinSizeY;
		unsigned int	iNumLevels;
	}ENGINE_DESC;

	typedef struct tagVertexPosTex
	{
		D3DXVECTOR3		vPosition;
		D3DXVECTOR2		vTexcoord;
	}VTXPOSTEX;

	typedef struct tagVertexNormalTex
	{
		D3DXVECTOR3		vPosition;
		D3DXVECTOR2		vTexcoord;
		D3DXVECTOR2		vCorner;
		unsigned int  iBlockIndex; // 조각 인덱스
	}VTXNORTEX;

	typedef struct tagVertexColTex
	{
		D3DXVECTOR3		vPosition;
		D3DCOLOR		dwColor;
		D3DXVECTOR2		vTexcoord;
	}VTXPOSCOLTEX;

	typedef struct tagVertexPosCubeTex
	{
		D3DXVECTOR3		vPosition;
		D3DXVECTOR3		vTexcoord;
	}VTXPOSCUBETEX;

	typedef struct tagVertex
	{
		D3DXVECTOR4 vPosition; // 4D 벡터로 위치를 표현
		D3DCOLOR vColor;    // RGBA 색상
	}VTXPOS4COLTEX;
}

inline D3DXVECTOR3 operator*(const D3DXVECTOR3& lhs, const D3DXVECTOR3& rhs)
{
	return D3DXVECTOR3(lhs.x * rhs.x, lhs.y * rhs.y, lhs.z * rhs.z);
}

inline D3DXVECTOR3 ToFloat3(const PxExtendedVec3& vec)
{
	return D3DXVECTOR3(static_cast<FLOAT>(vec.x), static_cast<FLOAT>(vec.y), static_cast<FLOAT>(vec.z));
}

inline D3DXVECTOR3 ToFloat3(const PxVec3& vec)
{
	return D3DXVECTOR3(static_cast<FLOAT>(vec.x), static_cast<FLOAT>(vec.y), static_cast<FLOAT>(vec.z));
}

inline PxExtendedVec3 ToPxExVec3(const D3DXVECTOR3& vec)
{
	return PxExtendedVec3(vec.x, vec.y, vec.z);
}

inline PxVec3 ToPxVec3(const D3DXVECTOR3& vec)
{
	return PxVec3(vec.x, vec.y, vec.z);
}

#endif // Engine_Struct_h__
