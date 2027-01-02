#pragma once

#include "objects/GameObject.h"

class Shell : public GameObject
{
private:
    unsigned int shellTexture;

    const std::vector<Vector3> 
    outerPoints = {
        {3.90, 0.00, 0},
        {0.00, 7, 0},
        {1.26, 7.72, 0},
        {2.73, 9.54, 0},
        {4.17, 9.24, 0},
        {5.88, 10.20, 0},
        {7.77, 9.06, 0},
        {8.91, 9.15, 0},
        {9.99, 7.86, 0},
        {11.52, 7, 0},
        {7.65, 0.00, 0},
    };

    std::vector<std::pair<float, float>> textureCoords = {};
    const Vector3 upperBackPoint = {5.64, 4.95, -2};
    const Vector3 lowerBackPoint = {5.64, 2.64, -1.4};

    double xExtend = 11.52;
    double yExtend = 11;

    void calculatePoints();

    void renderFrontFace();
    void renderDepth();

public:
    Shell();

    void update(double deltaTime) override;
    void loadTextures();
    void passTextures(unsigned int texture);

protected:
    void renderModel() override;
};