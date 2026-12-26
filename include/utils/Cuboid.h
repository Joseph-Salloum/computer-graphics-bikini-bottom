#pragma once

#include "Color.h"
#include "MathUtils.h"
#include "Helper.h"
#include "Gfx.h"
#include <vector>

class Cuboid
{
public:
    Vector3 center;
    float rotZ;
    const float width, height, depth;
    const Vector3 ns[6];

    Cuboid();

    Cuboid(float width, float height, float depth, Vector3 center);

    Cuboid(float diameter, Vector3 center);

    void translate(float dx, float dy, float dz);
    void rotateZ(float degrees);

    Vector3 getTopLeftFacingVer();
    Vector3 getTopRightFacingVer();
    Vector3 getMidLeftFacingVer(float ratio);
    Vector3 getMidRightFacingVer(float ratio);

    void draw() const;
    void draw(const Color &color) const;
    void draw(unsigned int woodTexture) const;
    // void draw(unsigned int woodTexture, float scale) const;
    void drawSkybox(unsigned int front, unsigned int back, unsigned int left, unsigned int right, unsigned int top, unsigned int bottom) const;
};