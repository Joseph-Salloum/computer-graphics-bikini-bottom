#pragma once

#include "objects/GameObject.h"

class RoundGlassWindow : public GameObject
{
public:
    explicit RoundGlassWindow(double radius);

    void update(double deltaTime) override;

    bool isInside(const std::vector<Vector3>& face) const;

protected:
    void renderModel() override;

private:
    static constexpr int NUM_POINTS = 20;
    static constexpr double PI = 3.14159265358979323846;

    double radius;
    double innerRadius;

    std::vector<Vector3> outerCircle;
    std::vector<Vector3> innerCircle;

    void calculateCircles();
    void renderFrame();
    void renderWindow();
};