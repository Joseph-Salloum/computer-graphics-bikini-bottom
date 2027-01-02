#pragma once

#include "../objects/GameObject.h"

class Cuboid : public GameObject
{
public:
    Cuboid();
    Cuboid(float width, float height, float depth);
    Cuboid(float width, float height, float depth, Vector3 center);
    Cuboid(float diameter, Vector3 center);

    Cuboid(const Color& color);
    Cuboid(float width, float height, float depth, const Color& color);
    Cuboid(float diameter, const Color& color);
    Cuboid(float width, float height, float depth, Vector3 center, const Color& color);

    void passtexture(unsigned int texture);

    void update(double deltaTime) override;
    void renderModel() override;

    void translate(float dx, float dy, float dz);
    void rotateZ(float degrees);

    Vector3 getTopLeftFacingVer();
    Vector3 getTopRightFacingVer();
    Vector3 getMidLeftFacingVer(float ratio);
    Vector3 getMidRightFacingVer(float ratio);

    void drawSkybox(unsigned int front, unsigned int back, unsigned int left, unsigned int right, unsigned int top, unsigned int bottom) const;

    Vector3 center;
    float rotZ;
    const float width, height, depth;
    const Vector3 ns[6];

private:
    Color color{};
    bool hasColor = false;
    unsigned int texture = 0;
    bool hasTexture = false;
    void draw() const;
    void draw(const Color &color) const;
    void draw(unsigned int woodTexture) const;
};
