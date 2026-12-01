#pragma once
#include "Common.h"

struct Ray
{
    Vector3f origin;
    Vector3f direction;
    
    float mint = 0.0f;
    float maxt = FLT_MAX;
};

inline Ray operator*(const Matrix4x4& m, const Ray& ray)
{
    Ray result;
    result.origin =Vector3f(m * Vector4f(ray.origin, 1.0f));
    result.direction =Vector3f(m * Vector4f(ray.direction, 0.0f));
    result.mint = ray.mint;
    result.maxt = ray.maxt;
    return result;
}

struct Intersection
{
    Vector3f position;
    Vector3f normal;
    Vector3f shadingNormal;
    Vector3f tangent;
    Vector2f uv;
    float t;
};

struct AABB
{
    Vector3f min = Vector3f(FLT_MAX);
    Vector3f max = Vector3f(-FLT_MAX);
};

//slab method
inline bool RayIntersectAABB(const Ray& ray, const AABB& aabb)
{
    float mint = ray.mint;
    float maxt = ray.maxt;
    for (int i = 0; i < 3; ++i)
    {
        if (fabs(ray.direction[i]) < 1e-6f)
            continue;
        float t0 = (aabb.min[i] - ray.origin[i]) / ray.direction[i];
        float t1 = (aabb.max[i] - ray.origin[i]) / ray.direction[i];
        if (t0 > t1)
            std::swap(t0, t1);
        mint = glm::max(mint, t0);
        maxt = glm::min(maxt, t1);
        if (mint > maxt)
            return false;
    }
    return true;
}
