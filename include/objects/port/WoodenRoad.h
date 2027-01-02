#pragma once

#include <vector>

#include "objects/GameObject.h"
#include "utils/Cuboid.h"
#include "objects/shared/Cylinder.h"

class WoodenRoad : public GameObject
{
private:
    static constexpr double WIDTH = 2.5;
    static constexpr double MAIN_LENGTH = 30.0;
    static constexpr double THICKNESS = 0.3;
    static constexpr double DECK_Y = 1.2;

    static constexpr int SUB_COUNT = 3;
    static constexpr double SUB_XS[SUB_COUNT] = {-12.0, -2.0, 11.0};
    static constexpr double SUB_LENGTHS[SUB_COUNT] = {5.0, 9.0, 6.5};

    static constexpr double PILLAR_RADIUS = 0.25;
    static constexpr double PILLAR_HEIGHT = 2.1;
    static constexpr int PILLAR_POINTS = 8;
    static constexpr int PILLAR_COUNT = 22;
    static constexpr double PILLAR_POSITIONS[PILLAR_COUNT][2] = {
        {-15.0, -1.5}, {-9.0, -1.5}, {-3.0, -1.5}, {3.0, -1.5}, {9.0, -1.5}, {15.0, -1.5},
        {-15.0, 1.5}, {-7.0, 1.5}, {4.0, 1.5}, {15.0, 1.5},
        {-13.5, 3.75}, {-10.5, 3.75}, {-13.5, 6.25}, {-10.5, 6.25},
        {-3.5, 5.75}, {-0.5, 5.75}, {-3.5, 10.25}, {-0.5, 10.25},
        {9.5, 4.5}, {12.5, 4.5}, {9.5, 7.75}, {12.5, 7.75}
    };

    static constexpr float WOOD_COLOR[3] = {0.62f, 0.42f, 0.22f};

    unsigned int roadTexture = 0 ,pillarSideTexture = 0, pillarfaceTexture = 0;

    std::vector<Cuboid> roads;
    std::vector<Cylinder> pillars;

    void renderRoads();
    void renderPillars();
    void calculateRoads();
    void calculatePillars();

public:
    WoodenRoad();
    void loadTextures();

protected:
    void renderModel() override;
};