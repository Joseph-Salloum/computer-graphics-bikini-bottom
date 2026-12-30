#include "physics/CollisionManager.h"

void CollisionManager::registerCollider(GameObject* object) {
    if (object == nullptr)
        return;

    objects.insert(object);
}

void CollisionManager::unRegisterCollider(GameObject* object) {
    if (object == nullptr)
        return;

    objects.erase(object);
}

std::vector<Collision> CollisionManager::update() {
    std::vector<Collision> collisions;

    for (auto it = objects.begin(); it != objects.end(); it++) {
        if ((*it)->getCollider() == nullptr)
            continue;

        if (!(*it)->getCollider()->isEnabled())
            continue;

        for (auto it2 = it; it2 != objects.end(); ) {
            it2++;
            
            if (it2 == objects.end())
                break;

            if ((*it2)->getCollider() == nullptr)
                continue;
            
            if (!(*it2)->getCollider()->isEnabled())
                continue;

            if (checkCollision((*it)->getCollider()->calculateWorldGeometry((*it)->getColliderTransform()), (*it2)->getCollider()->calculateWorldGeometry((*it2)->getColliderTransform()))) {
                collisions.push_back({{(*it)->getCollider(), (*it2)->getCollider()}});
            }
        }        
    }

    return collisions;
}

bool CollisionManager::checkCollision(const ColliderWorldGeometry& geometryA, const ColliderWorldGeometry& geometryB) {
    if (std::holds_alternative<AABBGeometry>(geometryA) && std::holds_alternative<AABBGeometry>(geometryB)) {
        return CollisionManager::checkAABBvsAABB(std::get<AABBGeometry>(geometryA), std::get<AABBGeometry>(geometryB));
    }

    return false;
}

bool CollisionManager::checkAABBvsAABB(const AABBGeometry& geometryA, const AABBGeometry& geometryB) {
    Vector3 minA = geometryA.center - geometryA.halfExtents;
    Vector3 maxA = geometryA.center + geometryA.halfExtents;

    Vector3 minB = geometryB.center - geometryB.halfExtents;
    Vector3 maxB = geometryB.center + geometryB.halfExtents;

    return (
            minA.x <= maxB.x && minB.x <= maxA.x
        &&  minA.y <= maxB.y && minB.y <= maxA.y
        &&  minA.z <= maxB.z && minB.z <= maxA.z
    );
}