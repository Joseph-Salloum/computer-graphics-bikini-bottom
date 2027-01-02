
#pragma once

#include "Collider.h"

class CapsuleCollider : public Collider
{
public:
    CapsuleCollider(double radius, double height, const Vector3& offset = Vector3::zero(), bool enabled = true);

    std::unique_ptr<Collider> clone() const override {
        return std::make_unique<CapsuleCollider>(*this);
    }

    ColliderWorldGeometry calculateWorldGeometry(const ColliderTransform& transform) const override;

private:
    double radius;
    double height;
};
