#pragma once

#include "MathUtils.h"
#include "vector"
#include "Gfx.h"

class Helper
{
public:
    static void drawCircleFacing(Vector3 pivot, float radius, int face);
    static void drawCircleFanFacing(Vector3 pivot, float radius, float height);
    static void fillFace(const std::vector<Vector3> &points);
    static void fillFace(const std::vector<Vector3> &points, const std::vector<std::pair<float, float>> &textureCoords, unsigned int texture);
};