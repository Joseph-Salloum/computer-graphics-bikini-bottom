#pragma once

#include "objects/rocket station/custom elements/LaunchTower.h"

class LaunchTowerArm : public LaunchTower
{
private:
    static constexpr double ARM_HEIGHT = 0.8;
    static constexpr int STRAIGHT_SECTIONS = 3;
    static constexpr int BENT_SECTIONS = 2;

    static constexpr double BEND_ANGLES[BENT_SECTIONS] = {35.0, 75.0};
    static constexpr double BEND_LENGTHS[BENT_SECTIONS] = {0.68, 0.62};
    static constexpr double STRAIGHT_EXTRA = 0.315;

    double distance;
    double gripRadius;
    int side;

    std::vector<Vector3> nodes;

    void calculateNodes();
    void calculateArm();

public:
    LaunchTowerArm(double distance, double gripRadius, int side);
};