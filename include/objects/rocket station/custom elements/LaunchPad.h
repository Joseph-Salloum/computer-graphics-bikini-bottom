#pragma once

#include "objects/GameObject.h"
#include "utils/Cuboid.h"

class LaunchPad : public GameObject
{
private:
    static constexpr double TOP_THICKNESS = 0.7;
    static constexpr double LEG_SIZE = 0.9;
    static constexpr double LEG_INSET = 0.1;

    Color TOP_COLOR{0.55f, 0.57f, 0.60f};
    Color LEG_COLOR{0.35f, 0.37f, 0.40f};

    double width;
    double height;

    std::vector<Cuboid> top;
    std::vector<Cuboid> legs;

    void calculatePoints();
    void renderModel() override;
    void renderCuboids(std::vector<Cuboid> &cuboids);

public:
    LaunchPad(double width, double height);

};