#include <algorithm>
#include <cmath>
#include <stdexcept>

#include "physics/CapsuleCollider.h"
#include "utils/ColliderUtils.h"

CapsuleCollider::CapsuleCollider(
    double radius,
    double height,
    const Vector3& offset,
    bool enabled
)
    : Collider(offset, enabled),
      radius(radius),
      height(height)
{
    if (radius <= 0.0)
    {
        throw std::invalid_argument(
            "Capsule radius must be positive."
        );
    }

    if (height < 2.0 * radius)
    {
        throw std::invalid_argument(
            "Capsule height must be at least its diameter."
        );
    }
}

ColliderWorldGeometry CapsuleCollider::calculateWorldGeometry(
    const ColliderTransform& transform
) const
{
    CapsuleGeometry geometry{};

    Vector3 worldCenter =
        ColliderUtils::transformPoint(offset, transform);

    double scaleX = std::abs(transform.scale.x);
    double scaleY = std::abs(transform.scale.y);
    double scaleZ = std::abs(transform.scale.z);

    double maxScale = std::max({
        scaleX,
        scaleY,
        scaleZ
    });

    geometry.radius = radius * maxScale;

    double scaledHeight = height * scaleY;

    double segmentHalfLength = std::max(
        0.0,
        scaledHeight * 0.5 - geometry.radius
    );

    Vector3 localAxis{
        0.0,
        segmentHalfLength,
        0.0
    };

    Vector3 worldAxis = ColliderUtils::rotateVector(
        localAxis,
        transform.rotation
    );

    geometry.pointA = worldCenter - worldAxis;
    geometry.pointB = worldCenter + worldAxis;

    return geometry;
}
