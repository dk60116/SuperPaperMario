#pragma once
#include "Engine_Defines.h"
BEGIN(Client)
enum class LEVEL { LEVEL_STATIC, LEVEL_LOADING, LEVEL_LOGO, LEVEL_GAMEPLAY, LEVEL_OBJECTEDIT, LEVEL_MAPEDIT, LEVEL_MONSTER, LEVEL_MAIN, LEVEL_MAIN2, LEVEL_MAIN3, LEVEL_END };

typedef struct tagBaseStructDesc
{
	LEVEL eLevel = { LEVEL::LEVEL_END };
}BASE_DESC;

typedef struct tagStaticTileDescTEMP_DESC : public BASE_DESC
{
	_float3 vScale = { 1.f, 1.f, 1.f };
	_float3 vRotate = { 0.f, 0.f, 0.f };
	_float3 vPos = { 0.f, 0.f, 0.f };
	_int iIndex = { 0 };
} STATIC_TILE_DESC;


typedef struct tagPlayerStructInfo
{
	_uint iMaxHp;
	_uint iHp;
	_uint iCoin;
	_uint iScore;
}PLAYER_DATA_INFO;

END
