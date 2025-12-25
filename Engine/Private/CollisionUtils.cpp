#include "CollisionUtils.h"


_bool CCollisionUtils::Check_AABB_Overlap(const AABB& a, const AABB& b)
{
	// 각 축별로 겹치지 않으면 false
	if (a.max.x < b.min.x || a.min.x > b.max.x) return false;
	if (a.max.y < b.min.y || a.min.y > b.max.y) return false;
	if (a.max.z < b.min.z || a.min.z > b.max.z) return false;
	// 모든 축이 겹치면 true
	return true;
	}

_bool CCollisionUtils::Check_AABB_Overlap2D(const AABB& a, const AABB& b)
{
	if (a.max.x < b.min.x || a.min.x > b.max.x) return false;
	if (a.max.y < b.min.y || a.min.y > b.max.y) return false;
	return true;
}

// 해당 콜라이더에 닿았는지 체크.
_bool CCollisionUtils::Check_RayIntersectBox(const Ray& ray, const AABB& box, _float fMaxDistance)
{
    const _float EPSILON = 1e-6f;

    _float tmin = -FLT_MAX;
    _float tmax = FLT_MAX;

    // X축 검사
    if (fabsf(ray.vDirection.x) > EPSILON)
    {
        _float t1 = (box.min.x - ray.vOrigin.x) / ray.vDirection.x;
        _float t2 = (box.max.x - ray.vOrigin.x) / ray.vDirection.x;

        if (t1 > t2) std::swap(t1, t2);

        tmin = fmaxf(tmin, t1);
        tmax = fminf(tmax, t2);
    }
    else if (ray.vOrigin.x < box.min.x || ray.vOrigin.x > box.max.x)
        return false;

    // Y축 검사
    if (fabsf(ray.vDirection.y) > EPSILON)
    {
        _float t3 = (box.min.y - ray.vOrigin.y) / ray.vDirection.y;
        _float t4 = (box.max.y - ray.vOrigin.y) / ray.vDirection.y;

        if (t3 > t4) std::swap(t3, t4);

        tmin = fmaxf(tmin, t3);
        tmax = fminf(tmax, t4);
    }
    else if (ray.vOrigin.y < box.min.y || ray.vOrigin.y > box.max.y)
        return false;

    // Z축 검사
    if (fabsf(ray.vDirection.z) > EPSILON)
    {
        _float t5 = (box.min.z - ray.vOrigin.z) / ray.vDirection.z;
        _float t6 = (box.max.z - ray.vOrigin.z) / ray.vDirection.z;

        if (t5 > t6) std::swap(t5, t6);

        tmin = fmaxf(tmin, t5);
        tmax = fminf(tmax, t6);
    }
    else if (ray.vOrigin.z < box.min.z || ray.vOrigin.z > box.max.z)
        return false;

    if (tmax < 0.0f || tmin > tmax)
        return false;

    _float fDistance = (tmin < 0.0f) ? tmax : tmin;
    return fDistance <= fMaxDistance;
}

// x,y축만 검사
_bool CCollisionUtils::Check_RayIntersectBox2D(const Ray& ray, const AABB& box, _float fMaxDistance)
{
    const _float EPSILON = 1e-6f;

    _float tmin = -FLT_MAX;
    _float tmax = FLT_MAX;

    // X축 검사
    if (fabsf(ray.vDirection.x) > EPSILON)
    {
        _float t1 = (box.min.x - ray.vOrigin.x) / ray.vDirection.x;
        _float t2 = (box.max.x - ray.vOrigin.x) / ray.vDirection.x;

        if (t1 > t2) std::swap(t1, t2);

        tmin = fmaxf(tmin, t1);
        tmax = fminf(tmax, t2);
    }
    else if (ray.vOrigin.x < box.min.x || ray.vOrigin.x > box.max.x)
        return false;

    // Y축 검사
    if (fabsf(ray.vDirection.y) > EPSILON)
    {
        _float t3 = (box.min.y - ray.vOrigin.y) / ray.vDirection.y;
        _float t4 = (box.max.y - ray.vOrigin.y) / ray.vDirection.y;

        if (t3 > t4) std::swap(t3, t4);

        tmin = fmaxf(tmin, t3);
        tmax = fminf(tmax, t4);
    }
    else if (ray.vOrigin.y < box.min.y || ray.vOrigin.y > box.max.y)
        return false;

    if (tmax < 0.0f || tmin > tmax)
        return false;

    _float fDistance = (tmin < 0.0f) ? tmax : tmin;
    return fDistance <= fMaxDistance;
}

// a가 이동해야하는 방향.
const _float3 CCollisionUtils::Get_PushVector2D(const AABB& a, const AABB& b)
{
	_float3 aCenter = (a.min + a.max) * 0.5f;
	_float3 bCenter = (b.min + b.max) * 0.5f;
	_float3 aHalf = (a.max - a.min) * 0.5f;
	_float3 bHalf = (b.max - b.min) * 0.5f;

	_float3 delta = bCenter - aCenter;
	_float3 overlap = (aHalf + bHalf) - _float3(std::abs(delta.x), std::abs(delta.y), 0.f);

	if (overlap.x <= 0.f || overlap.y <= 0.f)
		return _float3(0.f, 0.f, 0.f);

	if (overlap.x < overlap.y)
		return _float3((delta.x < 0.f ? -1.f : 1.f) * overlap.x, 0.f, 0.f);
	else
		return _float3(0.f, (delta.y < 0.f ? -1.f : 1.f) * overlap.y, 0.f);
}

const _float3 CCollisionUtils::Get_Controller_Collider_Box(PxController* pController)
{
    PxBoxController* pBoxController = static_cast<PxBoxController*>(pController);
    if (pBoxController)
        return { pBoxController->getHalfSideExtent(),  pBoxController->getHalfHeight(), pBoxController->getHalfForwardExtent() };

    return { 0.f, 0.f, 0.f };
}




