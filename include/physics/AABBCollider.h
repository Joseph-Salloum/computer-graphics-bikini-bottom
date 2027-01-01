
#pragma once

#include "Collider.h"

class AABBCollider : public Collider
{
public:
    explicit AABBCollider(const Vector3& halfExtents, const Vector3& offset = Vector3::zero(), bool enabled = true);

    std::unique_ptr<Collider> clone() const override {
        return std::make_unique<AABBCollider>(*this);
    }

    ColliderWorldGeometry calculateWorldGeometry(const ColliderTransform& transform) const override;

private:
    Vector3 halfExtents;
};
