#include "physics/CollisionManager.h"

#include <algorithm>
#include <cmath>
#include <variant>

#include "objects/GameObject.h"
#include "physics/PhysicsBody.h"

namespace
{
constexpr double COLLISION_EPSILON = 1e-9;
constexpr double MAX_MOVEMENT_STEP = 0.20;

Vector3 translated(const Vector3& value, const Vector3& delta)
{
    return value + delta;
}

CapsuleGeometry translated(const CapsuleGeometry& capsule, const Vector3& delta)
{
    return {
        translated(capsule.pointA, delta),
        translated(capsule.pointB, delta),
        capsule.radius
    };
}

Vector3 componentAbs(const Vector3& value)
{
    return {std::abs(value.x), std::abs(value.y), std::abs(value.z)};
}
}

void CollisionManager::registerCollider(GameObject* object)
{
    if (object != nullptr)
        objects.insert(object);
}

void CollisionManager::unRegisterCollider(GameObject* object)
{
    if (object != nullptr)
        objects.erase(object);
}

std::vector<Collision> CollisionManager::update()
{
    std::vector<Collision> collisions;
    std::vector<GameObject*> registeredObjects(objects.begin(), objects.end());

    for (std::size_t i = 0; i < registeredObjects.size(); ++i)
    {
        GameObject* objectA = registeredObjects[i];
        Collider* colliderA = objectA != nullptr ? objectA->getCollider() : nullptr;
        if (colliderA == nullptr || !colliderA->isEnabled())
            continue;

        const ColliderWorldGeometry geometryA =
            colliderA->calculateWorldGeometry(objectA->getColliderTransform());

        for (std::size_t j = i + 1; j < registeredObjects.size(); ++j)
        {
            GameObject* objectB = registeredObjects[j];
            Collider* colliderB = objectB != nullptr ? objectB->getCollider() : nullptr;
            if (colliderB == nullptr || !colliderB->isEnabled())
                continue;

            const ColliderWorldGeometry geometryB =
                colliderB->calculateWorldGeometry(objectB->getColliderTransform());

            Collision collision{};
            if (checkCollision(geometryA, geometryB, collision))
            {
                collision.pair = {colliderA, colliderB};
                collisions.push_back(collision);
            }
        }
    }

    return collisions;
}

bool CollisionManager::checkCollision(
    const ColliderWorldGeometry& geometryA,
    const ColliderWorldGeometry& geometryB,
    Collision& result)
{
    const auto* aabbA = std::get_if<AABBGeometry>(&geometryA);
    const auto* aabbB = std::get_if<AABBGeometry>(&geometryB);
    const auto* capsuleA = std::get_if<CapsuleGeometry>(&geometryA);
    const auto* capsuleB = std::get_if<CapsuleGeometry>(&geometryB);

    if (aabbA != nullptr && aabbB != nullptr)
        return checkAABBvsAABB(*aabbA, *aabbB, result);

    if (capsuleA != nullptr && aabbB != nullptr)
        return checkCapsuleVsAABB(*capsuleA, *aabbB, result);

    if (aabbA != nullptr && capsuleB != nullptr)
    {
        const bool colliding = checkCapsuleVsAABB(*capsuleB, *aabbA, result);
        result.normal = result.normal * -1.0;
        return colliding;
    }

    return false;
}

bool CollisionManager::checkAABBvsAABB(
    const AABBGeometry& geometryA,
    const AABBGeometry& geometryB,
    Collision& result)
{
    const Vector3 minA = geometryA.center - geometryA.halfExtents;
    const Vector3 maxA = geometryA.center + geometryA.halfExtents;
    const Vector3 minB = geometryB.center - geometryB.halfExtents;
    const Vector3 maxB = geometryB.center + geometryB.halfExtents;

    const double overlapX = std::min(maxA.x, maxB.x) - std::max(minA.x, minB.x);
    const double overlapY = std::min(maxA.y, maxB.y) - std::max(minA.y, minB.y);
    const double overlapZ = std::min(maxA.z, maxB.z) - std::max(minA.z, minB.z);

    // Merely touching faces are not considered penetration.
    if (overlapX <= COLLISION_EPSILON ||
        overlapY <= COLLISION_EPSILON ||
        overlapZ <= COLLISION_EPSILON)
        return false;

    result.penetrationDepth = overlapX;
    result.normal = {geometryA.center.x < geometryB.center.x ? -1.0 : 1.0, 0.0, 0.0};

    if (overlapY < result.penetrationDepth)
    {
        result.penetrationDepth = overlapY;
        result.normal = {0.0, geometryA.center.y < geometryB.center.y ? -1.0 : 1.0, 0.0};
    }

    if (overlapZ < result.penetrationDepth)
    {
        result.penetrationDepth = overlapZ;
        result.normal = {0.0, 0.0, geometryA.center.z < geometryB.center.z ? -1.0 : 1.0};
    }

    const Vector3 intersectionMin{
        std::max(minA.x, minB.x),
        std::max(minA.y, minB.y),
        std::max(minA.z, minB.z)};
    const Vector3 intersectionMax{
        std::min(maxA.x, maxB.x),
        std::min(maxA.y, maxB.y),
        std::min(maxA.z, maxB.z)};

    result.contactPoint = (intersectionMin + intersectionMax) * 0.5;
    return true;
}

bool CollisionManager::checkCapsuleVsAABB(
    const CapsuleGeometry& capsule,
    const AABBGeometry& box,
    Collision& result)
{
    // This player-collision implementation assumes a vertical capsule (its segment is parallel
    // to world Y), which is the shape used by the FirstPerson controller.
    const Vector3 boxMin = box.center - box.halfExtents;
    const Vector3 boxMax = box.center + box.halfExtents;

    const double segmentMinY = std::min(capsule.pointA.y, capsule.pointB.y);
    const double segmentMaxY = std::max(capsule.pointA.y, capsule.pointB.y);
    const double segmentCenterY = (segmentMinY + segmentMaxY) * 0.5;
    const double centerX = (capsule.pointA.x + capsule.pointB.x) * 0.5;
    const double centerZ = (capsule.pointA.z + capsule.pointB.z) * 0.5;

    const double closestX = std::clamp(centerX, boxMin.x, boxMax.x);
    const double closestZ = std::clamp(centerZ, boxMin.z, boxMax.z);

    double closestSegmentY;
    double closestBoxY;
    if (segmentMinY > boxMax.y)
    {
        closestSegmentY = segmentMinY;
        closestBoxY = boxMax.y;
    }
    else if (segmentMaxY < boxMin.y)
    {
        closestSegmentY = segmentMaxY;
        closestBoxY = boxMin.y;
    }
    else
    {
        closestSegmentY = std::clamp(segmentCenterY, boxMin.y, boxMax.y);
        closestBoxY = closestSegmentY;
    }

    const Vector3 difference{
        centerX - closestX,
        closestSegmentY - closestBoxY,
        centerZ - closestZ};

    const double distanceSquared = difference.dot(difference);
    const double radiusSquared = capsule.radius * capsule.radius;

    if (distanceSquared >= radiusSquared - COLLISION_EPSILON)
        return false;

    const double distance = std::sqrt(std::max(0.0, distanceSquared));
    if (distance > COLLISION_EPSILON)
    {
        result.normal = difference * (1.0 / distance);
        result.penetrationDepth = capsule.radius - distance;
        result.contactPoint = {closestX, closestBoxY, closestZ};
        return true;
    }

    // The capsule's center segment passes through the box. Choose the shortest escape direction.
    // This also handles a capsule spawned slightly inside an obstacle.
    const double distances[6] = {
        centerX - boxMin.x + capsule.radius,
        boxMax.x - centerX + capsule.radius,
        centerZ - boxMin.z + capsule.radius,
        boxMax.z - centerZ + capsule.radius,
        boxMax.y - segmentMinY + capsule.radius,
        segmentMaxY - boxMin.y + capsule.radius};

    const Vector3 normals[6] = {
        {-1.0, 0.0, 0.0},
        { 1.0, 0.0, 0.0},
        {0.0, 0.0, -1.0},
        {0.0, 0.0,  1.0},
        {0.0, 1.0, 0.0},
        {0.0,-1.0, 0.0}};

    std::size_t bestIndex = 0;
    for (std::size_t i = 1; i < 6; ++i)
    {
        if (distances[i] < distances[bestIndex])
            bestIndex = i;
    }

    result.normal = normals[bestIndex];
    result.penetrationDepth = distances[bestIndex];
    result.contactPoint = {closestX, closestBoxY, closestZ};
    return true;
}

bool CollisionManager::capsuleOverlapsEnvironment(const CapsuleGeometry& capsule)
{
    for (GameObject* object : objects)
    {
        if (object == nullptr)
            continue;

        Collider* collider = object->getCollider();
        if (collider == nullptr || !collider->isEnabled())
            continue;

        const ColliderWorldGeometry geometry =
            collider->calculateWorldGeometry(object->getColliderTransform());
        const auto* box = std::get_if<AABBGeometry>(&geometry);
        if (box == nullptr)
            continue;

        Collision ignored{};
        if (checkCapsuleVsAABB(capsule, *box, ignored))
            return true;
    }

    return false;
}

bool CollisionManager::isCapsuleGrounded(
    const CapsuleGeometry& capsule,
    double probeDistance)
{
    if (probeDistance <= 0.0)
        return false;

    const CapsuleGeometry probe = translated(
        capsule, Vector3{0.0, -probeDistance, 0.0});

    for (GameObject* object : objects)
    {
        if (object == nullptr || !object->isInTag("ground"))
            continue;

        Collider* collider = object->getCollider();
        if (collider == nullptr || !collider->isEnabled())
            continue;

        const ColliderWorldGeometry geometry =
            collider->calculateWorldGeometry(object->getColliderTransform());
        const auto* box = std::get_if<AABBGeometry>(&geometry);
        if (box == nullptr)
            continue;

        Collision ignored{};
        if (checkCapsuleVsAABB(probe, *box, ignored))
            return true;
    }

    return false;
}

Vector3 CollisionManager::resolveCapsuleMovement(
    const CapsuleGeometry& capsule,
    const Vector3& desiredDisplacement)
{
    CapsuleGeometry current = capsule;
    const Vector3 absolute = componentAbs(desiredDisplacement);
    const double largestComponent = std::max({absolute.x, absolute.y, absolute.z});

    if (largestComponent <= COLLISION_EPSILON)
        return Vector3::zero();

    const int steps = std::clamp(
        static_cast<int>(std::ceil(largestComponent / MAX_MOVEMENT_STEP)), 1, 512);

    const Vector3 step{
        desiredDisplacement.x / static_cast<double>(steps),
        desiredDisplacement.y / static_cast<double>(steps),
        desiredDisplacement.z / static_cast<double>(steps)};

    // Resolve each axis independently. If one axis is blocked, the other axes can still move,
    // producing basic wall sliding instead of stopping all diagonal movement.
    for (int i = 0; i < steps; ++i)
    {
        const Vector3 candidates[3] = {
            {0.0, step.y, 0.0},
            {step.x, 0.0, 0.0},
            {0.0, 0.0, step.z}};

        for (const Vector3& delta : candidates)
        {
            if (delta.x == 0.0 && delta.y == 0.0 && delta.z == 0.0)
                continue;

            const CapsuleGeometry candidate = translated(current, delta);
            if (!capsuleOverlapsEnvironment(candidate))
                current = candidate;
        }
    }

    const Vector3 initialCenter = (capsule.pointA + capsule.pointB) * 0.5;
    const Vector3 finalCenter = (current.pointA + current.pointB) * 0.5;
    return finalCenter - initialCenter;
}


Vector3 CollisionManager::resolveAABBMovement(
    GameObject* movingObject,
    const AABBGeometry& movingAABB,
    const Vector3& desiredDisplacement,
    Vector3& blockedAxes)
{
    blockedAxes = Vector3::zero();
    AABBGeometry current = movingAABB;

    const Vector3 absolute = componentAbs(desiredDisplacement);
    const double largestComponent = std::max({absolute.x, absolute.y, absolute.z});
    if (largestComponent <= COLLISION_EPSILON)
        return Vector3::zero();

    const int steps = std::clamp(
        static_cast<int>(std::ceil(largestComponent / MAX_MOVEMENT_STEP)), 1, 512);

    const Vector3 step = desiredDisplacement * (1.0 / static_cast<double>(steps));

    // Resolve vertical movement first, then horizontal axes. A blocked axis does not prevent
    // movement along the remaining axes, which provides basic sliding along obstacles.
    for (int i = 0; i < steps; ++i)
    {
        const Vector3 candidates[3] = {
            {0.0, step.y, 0.0},
            {step.x, 0.0, 0.0},
            {0.0, 0.0, step.z}};

        for (const Vector3& delta : candidates)
        {
            if (delta.x == 0.0 && delta.y == 0.0 && delta.z == 0.0)
                continue;

            AABBGeometry candidate = current;
            candidate.center = candidate.center + delta;
            bool blocked = false;

            for (GameObject* environmentObject : objects)
            {
                if (environmentObject == nullptr || environmentObject == movingObject)
                    continue;

                Collider* environmentCollider = environmentObject->getCollider();
                if (environmentCollider == nullptr || !environmentCollider->isEnabled())
                    continue;

                // Dynamic-vs-dynamic response is deliberately deferred. Static and kinematic
                // colliders are treated as solid environment geometry in this milestone.
                const PhysicsBody* environmentBody = environmentObject->getPhysicsBody();
                if (environmentBody != nullptr &&
                    environmentBody->getType() == PhysicsBodyType::Dynamic)
                    continue;

                const ColliderWorldGeometry environmentGeometry =
                    environmentCollider->calculateWorldGeometry(
                        environmentObject->getColliderTransform());
                const auto* environmentAABB =
                    std::get_if<AABBGeometry>(&environmentGeometry);
                if (environmentAABB == nullptr)
                    continue;

                Collision collision{};
                if (checkAABBvsAABB(candidate, *environmentAABB, collision))
                {
                    blocked = true;
                    break;
                }
            }

            if (blocked)
            {
                if (delta.x != 0.0) blockedAxes.x = 1.0;
                if (delta.y != 0.0) blockedAxes.y = 1.0;
                if (delta.z != 0.0) blockedAxes.z = 1.0;
            }
            else
            {
                current.center = candidate.center;
            }
        }
    }

    return current.center - movingAABB.center;
}
