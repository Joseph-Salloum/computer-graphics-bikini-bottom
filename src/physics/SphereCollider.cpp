
#include "physics/SphereCollider.h"
#include "utils/ColliderUtils.h"

#include <stdexcept>

SphereCollider::SphereCollider(
    double radius,
    const Vector3& offset,
    bool enabled
)
    : Collider(offset, enabled),
      radius(radius)
{
    if (radius <= 0.0)
    {
        throw std::invalid_argument(
            "Sphere radius must be positive."
        );
    }
}

ColliderWorldGeometry SphereCollider::calculateWorldGeometry(
    const ColliderTransform& transform
) const
{
    SphereGeometry geometry{};

    geometry.center =
        ColliderUtils::transformPoint(offset, transform);

    double maxScale = std::max({
        std::abs(transform.scale.x),
        std::abs(transform.scale.y),
        std::abs(transform.scale.z)
    });

    geometry.radius = radius * maxScale;

    return geometry;
}
