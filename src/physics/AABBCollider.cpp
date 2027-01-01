
#include "physics/AABBCollider.h"
#include "utils/ColliderUtils.h"

#include <stdexcept>

AABBCollider::AABBCollider(
    const Vector3& halfExtents,
    const Vector3& offset,
    bool enabled
)
    : Collider(offset, enabled),
      halfExtents(halfExtents)
{
    if (halfExtents.x < 0.0 ||
        halfExtents.y < 0.0 ||
        halfExtents.z < 0.0)
    {
        throw std::invalid_argument(
            "AABB half-extents cannot be negative."
        );
    }
}

ColliderWorldGeometry AABBCollider::calculateWorldGeometry(
    const ColliderTransform& transform
) const
{
    AABBGeometry geometry{};

    geometry.center =
        ColliderUtils::transformPoint(offset, transform);

    Vector3 scaledHalfExtents{
        halfExtents.x * std::abs(transform.scale.x),
        halfExtents.y * std::abs(transform.scale.y),
        halfExtents.z * std::abs(transform.scale.z)
    };

    Vector3 axisX = ColliderUtils::rotateVector(
        {1.0, 0.0, 0.0},
        transform.rotation
    );

    Vector3 axisY = ColliderUtils::rotateVector(
        {0.0, 1.0, 0.0},
        transform.rotation
    );

    Vector3 axisZ = ColliderUtils::rotateVector(
        {0.0, 0.0, 1.0},
        transform.rotation
    );

    geometry.halfExtents = {
        std::abs(axisX.x) * scaledHalfExtents.x +
        std::abs(axisY.x) * scaledHalfExtents.y +
        std::abs(axisZ.x) * scaledHalfExtents.z,

        std::abs(axisX.y) * scaledHalfExtents.x +
        std::abs(axisY.y) * scaledHalfExtents.y +
        std::abs(axisZ.y) * scaledHalfExtents.z,

        std::abs(axisX.z) * scaledHalfExtents.x +
        std::abs(axisY.z) * scaledHalfExtents.y +
        std::abs(axisZ.z) * scaledHalfExtents.z
    };

    return geometry;
}
