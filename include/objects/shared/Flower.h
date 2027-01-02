#pragma once

#include "objects/GameObject.h"
#include <array>

class Flower : public GameObject
{
private:
    Color flowerColor;
    float strokeThickness;
    bool big;

static constexpr int PETAL_COUNT = 5;

static constexpr int SMALL_POINT_COUNT = 100;
static constexpr int BIG_POINT_COUNT = 200;
static constexpr int CENTER_POINT_COUNT = 32;

static constexpr double OUTER_RADIUS = 2.0;
static constexpr double INNER_RADIUS = 0.72;
static constexpr double CENTER_RADIUS = 0.085;

static constexpr double PETAL_HALF_WIDTH = 0.56;
static constexpr double PETAL_POWER = 1.25;

static constexpr std::array<double, PETAL_COUNT> PETAL_ANGLE_OFFSETS = {
    -0.035, 0.025, -0.018, 0.045, -0.015
};

static constexpr std::array<double, PETAL_COUNT> PETAL_LENGTH_FACTORS = {
    1.00, 0.94, 1.08, 0.96, 1.03
};

static constexpr std::array<double, PETAL_COUNT> PETAL_WIDTH_FACTORS = {
    1.00, 0.94, 1.04, 0.97, 1.02
};

static constexpr double ORGANIC_VARIATION = 0.025;
static constexpr double TWO_PI = 2.0 * PI;
static constexpr double START_ANGLE = -PI / 2.0;

    std::vector<Vector3> flowerPoints;
    std::vector<Vector3> centerPoints;

    void calculatePoints();

protected:
    void renderModel() override;

public:
    Flower(Color color, float strokeThickness, bool big);

    void update(double deltaTime) override;
};