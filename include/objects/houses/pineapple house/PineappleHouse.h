#pragma once

#include "objects/GameObject.h"
#include "../../shared/Chimney.h"
#include "../../shared/Door.h"
#include "../../shared/Window.h"
#include "objects/interior/Interior.h"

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
    void renderDoor();
    void renderWindow();

private:
    int numOfPointsPerSide;
    int numOfAngles;
    unsigned int pineappleTexture = 0;
    unsigned int leafTexture = 0;
    Chimney chemny = Chimney(0.2,0.3,0.5,1);
    Door door = Door(1.7,5,0.5,2.6);
    RoundGlassWindow window = RoundGlassWindow(1.5);
    Interior interior{door};

    std::vector<Vector3> sidePoints;

    static constexpr double X_MIN = 2;
    static constexpr double X_MAX = 21.278973;

    double interpolation(double x) const;

    void calculateSidePoints();

    Vector3 rotatePoint(const Vector3& point, double angle) const;
};