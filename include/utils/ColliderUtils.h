#pragma once

#include "MathUtils.h"
#include "physics/Collider.h"

namespace ColliderUtils {
    inline Vector3 rotateVector(const Vector3& vector, const Vector3& rotation) {
        const double rx = rotation.x * DEG2RAD;
        const double ry = rotation.y * DEG2RAD;
        const double rz = rotation.z * DEG2RAD;

        const double cosX = cos(rx);
        const double sinX = sin(rx);

        const double cosY = cos(ry);
        const double sinY = sin(ry);

        const double cosZ = cos(rz);
        const double sinZ = sin(rz);

        // Rotate around Z
        Vector3 result{
            vector.x * cosZ - vector.y * sinZ,
            vector.x * sinZ + vector.y * cosZ,
            vector.z
        };

        // Rotate around Y
        result = Vector3{
            result.x * cosY + result.z * sinY,
            result.y,
            -result.x * sinY + result.z * cosY
        };

        // Rotate around X
        result = Vector3{
            result.x,
            result.y * cosX - result.z * sinX,
            result.y * sinX + result.z * cosX
        };

        return result;
    }

    inline Vector3 transformPoint(const Vector3& localPoint, const ColliderTransform& transform) {
        Vector3 scaledPoint{
            localPoint.x * transform.scale.x,
            localPoint.y * transform.scale.y,
            localPoint.z * transform.scale.z
        };

        return transform.position +
               rotateVector(scaledPoint, transform.rotation);
    }
}