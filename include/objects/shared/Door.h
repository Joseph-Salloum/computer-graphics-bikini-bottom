#pragma once

#include "objects/GameObject.h"
#include "utils/Cuboid.h"

class Door : public GameObject
{
public:
    Door(double radius, double height,
         double thickness = 0.5, double depth = 0.4);

    void update(double deltaTime) override;
    bool isInside(const std::vector<Vector3>& face) const;

protected:
    void renderModel() override;

private:
    static constexpr int NUM_POINTS = 20;
    static constexpr double PI = 3.14159265358979323846;

    double radius;
    double height;
    double thickness;
    double depth;
    double innerRadius;

    std::vector<Vector3> outerCircle;
    std::vector<Vector3> innerCircle;

    void calculateCircles();

    void renderFrame();
    void renderDoor();

    void drawFace(
        const std::vector<Vector3>& points,
        const Color& color
    );
};