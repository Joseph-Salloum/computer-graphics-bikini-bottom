#pragma once

#include <vector>
#include <utility>
#include "../../helpers/Point.h"

class PineappleHouse
{
public:
    PineappleHouse(
        const Point& centerOfBase,
        float orientation = 0.0f,
        int numOfPointsPerSide = 10,
        int numOfAngles = 10,
        unsigned int texture = 0
    );

    void loadTextures();
    void render() const;

private:
    Point centerOfBase;
    float orientation;

    int numOfPointsPerSide;
    int numOfAngles;

    unsigned int texture;

    std::vector<Point> sidePoints;

    float interpolation(float x) const;

    void calculateSidePoints();

    Point rotatePoint(const Point& point, float angle) const;
};