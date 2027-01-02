#pragma once

#include <set>
#include <vector>

#include "physics/Collision.h"
#include "physics/ColliderWorldGeometry.h"

class GameObject;

class CollisionManager
{
public:
    static void registerCollider(GameObject* object);
    static void unRegisterCollider(GameObject* object);

    // Detects collisions between registered GameObjects. Each unordered pair is tested once.
    static std::vector<Collision> update();

    // Resolves horizontal/vertical displacement for a vertical player capsule against
    // registered AABB environment colliders. The returned value is the allowed displacement.
    static Vector3 resolveCapsuleMovement(
        const CapsuleGeometry& capsule,
        const Vector3& desiredDisplacement);

    // Returns true when a small downward probe overlaps a registered collider tagged "ground".
    static bool isCapsuleGrounded(
        const CapsuleGeometry& capsule,
        double probeDistance = 0.05);

    // Resolves an AABB body's displacement against registered static/kinematic AABB colliders.
    // blockedAxes contains 1.0 for axes whose movement was blocked, otherwise 0.0.
    static Vector3 resolveAABBMovement(
        GameObject* movingObject,
        const AABBGeometry& movingAABB,
        const Vector3& desiredDisplacement,
        Vector3& blockedAxes);

private:
    inline static std::set<GameObject*> objects;

    static bool checkCollision(
        const ColliderWorldGeometry& geometryA,
        const ColliderWorldGeometry& geometryB,
        Collision& result);

    static bool checkAABBvsAABB(
        const AABBGeometry& geometryA,
        const AABBGeometry& geometryB,
        Collision& result);

    static bool checkCapsuleVsAABB(
        const CapsuleGeometry& capsule,
        const AABBGeometry& box,
        Collision& result);

    static bool capsuleOverlapsEnvironment(const CapsuleGeometry& capsule);
};
