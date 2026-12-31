#pragma once

#include "objects/GameObject.h"
#include <vector>

class Cylinder : public GameObject
{
public:
    Cylinder(double radius = 1.0, double height = 1.0, int numPoints = 24);

    void loadTextures();
    void passtexture(unsigned int aroundTexture, unsigned int faceTexture);
    void update(double deltaTime) override;

protected:
    void renderModel() override;

private:
    static constexpr double PI = 3.14159265358979323846;

    double radius;
    double height;
    int numPoints;

    unsigned int aroundTexture = 0;
    unsigned int faceTexture = 0;

    std::vector<Vector3> topRing;
    std::vector<Vector3> bottomRing;

    void calculateRings();
    void renderSide();
    void renderFace(bool top);
};
