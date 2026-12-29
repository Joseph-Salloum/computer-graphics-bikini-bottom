#pragma once

#include "objects/GameObject.h"
#include <vector>

class Chimney : public GameObject
{
public:
    Chimney(
        double radius1,
        double radius2,
        double radius3,
        double radius4
    );

    void loadTextures();
    void update(double deltaTime) override;

protected:
    void renderModel() override;

private:
    static constexpr int NUM_POINTS = 20;
    static constexpr double PI = 3.14159265358979323846;

    double radiuses[4];

    unsigned int chimneyTexture = 0;

    std::vector<std::vector<Vector3>> circles;

    void calculateCircles();
    void createCircle(
        const Vector3& center,
        double radius,
        const Vector3& axis1,
        const Vector3& axis2
    );
};