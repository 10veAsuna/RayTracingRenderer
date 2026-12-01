#include "Octree.h"
static constexpr int MaxOctreeDepth = 15;

Octree::Octree(Scene* pScene)
{
    AABB sceneBounds = pScene->GetBounds();
    void* mem = MemoryPool::GetInstance().Allocate(sizeof(Node));
    mRootNode = new (mem) Node(sceneBounds);
    
    for (SceneObject* pSceneObject : pScene->GetSceneObjects())
    {
        for (Primitive* pPrimitive : pSceneObject->GetPrimitives())
        {
            AddPrimitiveToNode(mRootNode, pPrimitive, 0);
        }
    }
}

Octree::~Octree()
{
    ReleaseNodes(mRootNode);
}

Primitive* Octree::RayIntersect(Ray ray, Intersection& isect) const
{
    return RayNodeIntersect(mRootNode, ray, isect);
}

void Octree::ReleaseNodes(Node* pNode)
{
    for (int i = 0; i < 8; ++i)
    {
        if (pNode->children[i] != nullptr)
        {
            ReleaseNodes(pNode->children[i]);
        }
    }
   pNode->~Node();
}

Primitive* Octree::RayNodeIntersect(Node* pNode, Ray ray, Intersection& isect)
{
    if (!RayIntersectAABB(ray, pNode->aabb))
    {
        return nullptr;
    }
    Primitive* pResultPrimitive = nullptr;

    Primitive* pPrimitive = pNode->head;
    while (pPrimitive != nullptr)
    {
        Ray r = ray;
        if (pPrimitive->Intersect(r, isect))
        {
            pResultPrimitive = pPrimitive;
            ray.maxt = isect.t;
        }
        pPrimitive = pPrimitive->Next;
    }
    
    
    for (int i = 0; i < 8; ++i)
    {
        Node* pChildNode = pNode->children[i];
        if (pChildNode != nullptr)
        {
            Primitive* pPrimitive = RayNodeIntersect(pChildNode, ray, isect);
            if (pPrimitive != nullptr)
            {
                pResultPrimitive = pPrimitive;
                ray.maxt = isect.t;
            }

        }
    }
    
    return pResultPrimitive;
}

void Octree::AddPrimitiveToNode(Node* pNode, Primitive* pPrimitive, int depth)
{
    if (depth >= 10)
    {
        //pNode->primitives.push_back(pPrimitive);
        pPrimitive->Next = pNode->head;
        pNode->head = pPrimitive;
        return;
    }
    
    AABB primitiveBounds = pPrimitive->GetBounds();
    Vector3f nodeSize = pNode->aabb.max - pNode->aabb.min;
    Vector3f nodeCenter = (pNode->aabb.min + pNode->aabb.max) * 0.5f;
    int i = -1;
    if (primitiveBounds.max.x <= nodeCenter.x)
        i = 0;
    else if (primitiveBounds.min.x >= nodeCenter.x)
        i = 1;
    int j = -1;
    if (primitiveBounds.max.y <= nodeCenter.y)
        j = 0;
    else if (primitiveBounds.min.y >= nodeCenter.y)
        j = 1;
    int k = -1;
    if (primitiveBounds.max.z <= nodeCenter.z)
        k = 0;
    else if (primitiveBounds.min.z >= nodeCenter.z)
        k = 1;
    if (i == -1 || j == -1 || k == -1)
    {
        //pNode->primitives.push_back(pPrimitive);
        pPrimitive->Next = pNode->head;
        pNode->head = pPrimitive;
        return;
    }
    int childIndex = i | (j << 1) | (k << 2);
    if (pNode->children[childIndex] == nullptr)
    {
        AABB childAabb;
        childAabb.min = pNode->aabb.min + Vector3f(i, j, k) * nodeSize * 0.5f;
        childAabb.max = childAabb.min + nodeSize * 0.5f;
        void* mem = MemoryPool::GetInstance().Allocate(sizeof(Node));
        pNode->children[childIndex] = new (mem) Node(childAabb);
    }
    
    AddPrimitiveToNode(pNode->children[childIndex], pPrimitive, depth + 1);
}
