#pragma once
#include "Engine_Defines.h"

struct AABB {
    _float3 min;
    _float3 max;
};

struct Ray {
    _float3 vOrigin;    // 레이 시작 위치 
    _float3 vDirection; // Ray 방향.
};

BEGIN(Engine)
class ENGINE_DLL CCollisionUtils
{
public:
#pragma region 충돌 판정 함수.
    static _bool Check_AABB_Overlap(const AABB& a, const AABB& b);
    static _bool Check_AABB_Overlap2D(const AABB& a, const AABB& b);
    static _bool Check_RayIntersectBox(const Ray& ray, const AABB& box, _float fMaxDistance);
    static _bool Check_RayIntersectBox2D(const Ray& ray, const AABB& box, _float fMaxDistance);
#pragma endregion

#pragma region Helper 함수
    static const _float3 Get_Min(const _float3& vScale, const _float3& vCenter)
    {
        return { vCenter.x - vScale.x
        , vCenter.y - vScale.y
        , vCenter.z - vScale.z };
    }
    static const _float3 Get_Max(const _float3& vScale, const _float3& vCenter)
    {
        return { vCenter.x + vScale.x
        , vCenter.y + vScale.y
        , vCenter.z + vScale.z };
    }
    static const _float3 Get_PushVector2D(const AABB& a, const AABB& b);
#pragma endregion

#pragma region 3D PhysX전용 헬퍼 함수
    static const _float3 Get_Controller_Collider_Box(PxController* pController);
#pragma endregion


    

};
END
