#pragma once

#include <memory>
#include "utils/MathUtils.h"
#include "ColliderWorldGeometry.h"

struct ColliderTransform {
    Vector3 position;
    Vector3 rotation;
    Vector3 scale;
};

class Collider {
public:
    explicit Collider(const Vector3& offset = Vector3::zero(), bool enabled = true);

    virtual ~Collider() = default;

    void setOffset(const Vector3& offset) {
        this->offset = offset;
    }

    void setEnabled(bool enabled) {
        this->enabled = enabled;
    }

    const Vector3& getOffset() const {
        return offset;
    }

    bool isEnabled() const {
        return enabled;
    }

    virtual std::unique_ptr<Collider> clone() const = 0;

    virtual ColliderWorldGeometry calculateWorldGeometry(const ColliderTransform& transform) const = 0;

protected:
    Vector3 offset;
    bool enabled;
};