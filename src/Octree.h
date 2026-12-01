#pragma once
#include "Primitive.h"
#include "Ray.h"
#include "Scene.h"

class Octree
{
    struct Node
    {
        AABB aabb;
        //std::vector<Primitive*> primitives;
        Primitive* head = nullptr;
        
        
        Node* children[8] = { nullptr };
        Node(const AABB& aabb) : aabb(aabb) {}
    };
public:
    Octree(Scene* pScene);
    ~Octree();

    Primitive* RayIntersect(Ray ray, Intersection& isect) const;

private:
    static void AddPrimitiveToNode(Node* pNode, Primitive* pPrimitive, int depth);
    static void ReleaseNodes(Node* pNode);
    static Primitive* RayNodeIntersect(Node* pNode, Ray ray, Intersection& isect);
    Node* mRootNode = nullptr;
};
