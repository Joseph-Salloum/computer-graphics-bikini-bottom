
#pragma once

#include <variant>
#include "utils/MathUtils.h"

struct AABBGeometry
{
    Vector3 center;
    Vector3 halfExtents;
};

struct OBBGeometry
{
    Vector3 center;
    Vector3 halfExtents;

    Vector3 axisX;
    Vector3 axisY;
    Vector3 axisZ;
};

struct SphereGeometry
{
    Vector3 center;
    double radius;
};

struct CapsuleGeometry
{
    Vector3 pointA;
    Vector3 pointB;
    double radius;
};

using ColliderWorldGeometry = std::variant<
    AABBGeometry,
    OBBGeometry,
    SphereGeometry,
    CapsuleGeometry
>;
