#pragma once

#include "objects/GameObject.h"

class LaunchTower : public GameObject
{
private:
    static constexpr int POLE_SIDES = 3;
    static constexpr int CORNERS = 4;

    static constexpr double LEG_THICKNESS = 0.30;

    static constexpr float SHADES[POLE_SIDES] = {1.0f, 0.8f, 0.6f};
    static constexpr float POLE_COLOR[3] = {0.80f, 0.25f, 0.18f};

    double height;
    int sections;
    double width;
    double depth;
    double lowerY = 2.0 + 0.60 * 14.0;
    double upperY = 2.0 + 0.70 * 14.0;

    std::vector<std::vector<Vector3>> poleFaces[POLE_SIDES];

    void renderPoles();
    void calculatePoints();

public:
    LaunchTower(double height, int sections, double width, double depth);

protected:
    LaunchTower();
    static constexpr double RING_THICKNESS = 0.18;
    static constexpr double BRACE_THICKNESS = 0.12;
    void addPole(const Vector3& a, const Vector3& b, double thickness);
    void renderModel() override;
};