#pragma once

#include <set>
#include <vector>
#include <utility>
#include "ColliderWorldGeometry.h"
#include "objects/GameObject.h"

struct Collision {
    std::pair<Collider*, Collider*> pair;
};

class CollisionManager {
public:
    static void registerCollider(GameObject* collider);
    static void unRegisterCollider(GameObject* collider);

    static std::vector<Collision> update();
private:
    inline static std::set<GameObject*> objects;
    
    static bool checkCollision(const ColliderWorldGeometry& geometryA, const ColliderWorldGeometry& geometryB);
    static bool checkAABBvsAABB(const AABBGeometry& geometryA, const AABBGeometry& geometryB);
};