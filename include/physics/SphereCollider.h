
#pragma once

#include "Collider.h"

class SphereCollider : public Collider
{
public:
    explicit SphereCollider(double radius, const Vector3& offset = Vector3::zero(), bool enabled = true);

    std::unique_ptr<Collider> clone() const override {
        return std::make_unique<SphereCollider>(*this);
    }

    ColliderWorldGeometry calculateWorldGeometry(const ColliderTransform& transform) const override;

private:
    double radius;
};
