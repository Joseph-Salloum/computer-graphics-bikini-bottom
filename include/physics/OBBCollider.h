
#pragma once

#include "Collider.h"

class OBBCollider : public Collider
{
public:
    explicit OBBCollider(const Vector3& halfExtents, const Vector3& offset = Vector3::zero(), bool enabled = true);

    std::unique_ptr<Collider> clone() const override {
        return std::make_unique<OBBCollider>(*this);
    }

    ColliderWorldGeometry calculateWorldGeometry(const ColliderTransform& transform) const override;

private:
    Vector3 halfExtents;
};
