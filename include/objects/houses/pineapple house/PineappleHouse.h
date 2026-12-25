
#pragma once

#include "objects/GameObject.h"

class PineappleHouse : public GameObject
{
public:
    PineappleHouse(
        int numOfPointsPerSide = 50,
        int numOfAngles = 60
    );

    void update(double deltaTime) override;
    void loadTextures();

protected:
    void renderModel() override;

private:
    int numOfPointsPerSide;
    int numOfAngles;
    unsigned int texture = 0;

    std::vector<Vector3> sidePoints;

    double interpolation(double x) const;
    void calculateSidePoints();
    Vector3 rotatePoint(const Vector3& Vector3, double angle) const;
};
