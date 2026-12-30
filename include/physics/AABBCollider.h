
#pragma once

#include "Collider.h"

class AABBCollider : public Collider
{
public:
    explicit AABBCollider(const Vector3& halfExtents, const Vector3& offset = Vector3::zero(), bool enabled = true);

    ColliderWorldGeometry calculateWorldGeometry(const ColliderTransform& transform) const override;

private:
    Vector3 halfExtents;
};
