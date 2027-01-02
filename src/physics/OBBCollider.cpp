
#include "physics/OBBCollider.h"
#include "utils/ColliderUtils.h"

#include <stdexcept>

OBBCollider::OBBCollider(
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
            "OBB half-extents cannot be negative."
        );
    }
}

ColliderWorldGeometry OBBCollider::calculateWorldGeometry(
    const ColliderTransform& transform
) const
{
    OBBGeometry geometry{};

    geometry.center =
        ColliderUtils::transformPoint(offset, transform);

    geometry.halfExtents = {
        halfExtents.x * std::abs(transform.scale.x),
        halfExtents.y * std::abs(transform.scale.y),
        halfExtents.z * std::abs(transform.scale.z)
    };

    geometry.axisX = ColliderUtils::rotateVector(
        {1.0, 0.0, 0.0},
        transform.rotation
    ).normalized();

    geometry.axisY = ColliderUtils::rotateVector(
        {0.0, 1.0, 0.0},
        transform.rotation
    ).normalized();

    geometry.axisZ = ColliderUtils::rotateVector(
        {0.0, 0.0, 1.0},
        transform.rotation
    ).normalized();

    return geometry;
}
