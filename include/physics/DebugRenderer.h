#pragma once

#include "physics/Collider.h"

class DebugRenderer
{
public:
    // Draws the collider's current world-space geometry using legacy OpenGL lines.
    // The caller must have an active OpenGL context and the appropriate view matrix set.
    static void renderCollider(
        const Collider& collider,
        const ColliderTransform& transform,
        float red = 0.1f,
        float green = 1.0f,
        float blue = 0.2f);
};
