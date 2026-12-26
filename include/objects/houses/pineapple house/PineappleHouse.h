
#pragma once

#include "objects/GameObject.h"
#include "../custom elements/Chimney.h"

class PineappleHouse : public GameObject
{
public:
    PineappleHouse(
        int numOfPointsPerSide = 50,
        int numOfAngles = 60
    );

    void loadTextures();
    void update(double deltaTime) override;

protected:
    void renderModel() override;
    void renderBody();
    void renderLeaves();
    void renderLeaf(double leafRotation, double leafScale, double xmax, double yscale, double zmax);
    void renderChimney();
    void renderLeaf(double leafRotation, double leafScale);

private:
    int numOfPointsPerSide;
    int numOfAngles;
    unsigned int pineappleTexture = 0;
    unsigned int leafTexture = 0;
    Chimney ch = Chimney(0.2,0.3,0.5,1);

    std::vector<Vector3> sidePoints;

    static constexpr double X_MIN = 0.1;
    static constexpr double X_MAX = 19.278973;

    double interpolation(double x) const;

    void calculateSidePoints();

    Vector3 rotatePoint(const Vector3& point, double angle) const;
};