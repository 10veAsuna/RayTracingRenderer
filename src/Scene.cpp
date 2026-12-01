#include "Scene.h"

#include "Octree.h"

SceneObject* Scene::Intersect(Ray ray, Intersection& isect) const
{
    SceneObject* pHitObject = nullptr;


    if (mOctree)
    {
        Primitive* pHitPrimitive = mOctree->RayIntersect(ray, isect);
        if (pHitPrimitive)
            pHitObject = pHitPrimitive->GetSceneObjcet();
    }
    else
    {
        for (SceneObject* pSceneObject : mSceneObjects)
        {
            if (pSceneObject->Intersect(ray, isect))
            {
                ray.maxt = isect.t;
                pHitObject = pSceneObject;
            }
        }
    }
    return pHitObject;
}

SceneObject* Scene::CreateSceneObject(const Vector3f& position, const Vector3f& euler, float scale)
{
    SceneObject* pSceneObject = new SceneObject(position, euler, scale);
    mSceneObjects.push_back(pSceneObject);
    return pSceneObject;
}

Scene::~Scene()
{
    if (mOctree)
        delete mOctree;
    
    for (SceneObject* pSceneObject : mSceneObjects)
    {
        delete pSceneObject;
    }
    for (Light* light : mLights)
    {
        delete light;
    }
    
    for (auto& pair : mMaterials)
    {
        delete pair.second;
    }
}

AABB Scene::GetBounds() const
{
    AABB bounds;
    for (const auto& sceneObject : mSceneObjects)
    {
        AABB objectBounds = sceneObject->GetBounds();
        bounds.min = glm::min(bounds.min, objectBounds.min);
        bounds.max = glm::max(bounds.max, objectBounds.max);
    }
    return bounds;
}

void Scene::BuildOctree()
{
    mOctree = new Octree(this);
}


