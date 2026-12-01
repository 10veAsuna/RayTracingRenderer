#include "Sphere.h"

#include "SceneObject.h"

Sphere::Sphere(SceneObject* pSceneObject, const float radius)
    : Primitive(pSceneObject), mRadius(radius)
{
    
}


bool Sphere::Intersect(Ray ray, Intersection& isect) const
{
    //ray转到球体的局部空间
    Ray r = m_pSceneObject->GetWorldToObject()  * ray;
    
    float A = glm::dot(r.direction, r.direction);
    float B = 2.0f * glm::dot(r.direction, r.origin);
    float C = glm::dot(r.origin, r.origin) - mRadius * mRadius;
    float delta = B * B - 4.0f * A * C;
    if (delta < 0.0f)
        return false;
    float sqrtDelta = sqrt(delta);
    float t1 = (-B - sqrtDelta) / (2.0f * A);
    float t2 = (-B + sqrtDelta) / (2.0f * A);
    //t1 < t2
    if (t2 < r.mint)
        return false;
    if (t1 > r.maxt)
        return false;
    float t = t1;
    if (t < r.mint)
    {
        t = t2;
        if (t > r.maxt)
            return false;
    }
    
    Vector3f p = r.origin + t * r.direction; //交点位置（局部空间）
    Vector3f n = glm::normalize(p);
    
    float theta = std::acosf(n.z);
    float phi = std::atan2f(p.y, p.x);
    if (phi < 0.0f)
        phi += 2.0f * PI;
    isect.uv.x = phi * INV_PI * 0.5f;
    isect.uv.y = theta * INV_PI;
    
    isect.position = Vector3f(m_pSceneObject->GetObjectToWorld() * Vector4f(p , 1.0f)); //交点位置世界坐标   
    isect.normal = Vector3f(m_pSceneObject->GetObjectToWorld() * Vector4f(n , 0.0f));
    isect.shadingNormal = isect.normal;
    isect.t = t;
    
    Vector3f dpdu(-p.y, p.x, 0.0f);
    // Longitude is undefined at either pole; choose a valid limiting tangent.
    if (glm::dot(dpdu, dpdu) <= 1e-12f)
        dpdu = Vector3f(1.0f, 0.0f, 0.0f);
    isect.tangent = m_pSceneObject->GetObjectToWorld() * Vector4f(dpdu, 0.0f);
    isect.tangent = glm::normalize(isect.tangent);
    
    return true;
}

void Sphere::Sample(Vector3f& p, Vector3f& normal, float& pdf) const
{
    p = UniformRandomSphere();
    normal = p;
    p *= mRadius;
    //转到世界空间
    p = Vector3f(m_pSceneObject->GetObjectToWorld() * Vector4f(p, 1.0f));
    normal = glm::normalize(Vector3f(m_pSceneObject->GetObjectToWorld() * Vector4f(normal, 0.0f)));
    pdf = 1.0f / (4.0f * PI * mRadius * mRadius);
}

AABB Sphere::GetBounds() const
{
    const float radius = mRadius;
    Vector3f corners[8] = {
        {-radius, -radius, -radius}, {radius, -radius, -radius}, 
        {-radius, radius, -radius}, {radius, radius, -radius},
        {-radius, -radius, radius}, {radius, -radius, radius},
        {-radius, radius, radius}, {radius, radius, radius}
    };
    Matrix4x4 toWorld = m_pSceneObject->GetObjectToWorld();
    AABB bounds;
    for (const auto it : corners)
    {
        Vector3f w = Vector3f(toWorld * Vector4f(it, 1.0f));
        bounds.min = glm::min(bounds.min, w);
        bounds.max = glm::max(bounds.max, w);
    }
    return bounds;   
}

