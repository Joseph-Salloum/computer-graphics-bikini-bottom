#pragma once

#include <utility>
#include "physics/Collider.h"
#include "utils/MathUtils.h"

// The normal points from the second collider toward the first collider.
// penetrationDepth is the minimum translation distance needed to separate them.
struct Collision
{
    std::pair<Collider*, Collider*> pair;
    Vector3 normal{0.0, 0.0, 0.0};
    double penetrationDepth{0.0};
    Vector3 contactPoint{0.0, 0.0, 0.0};
};
