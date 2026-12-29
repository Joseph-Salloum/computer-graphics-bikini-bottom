#pragma once

#include "objects/GameObject.h"

class Car : public GameObject
{
private:
    static constexpr float RED[3] = {0.72f, 0.05f, 0.08f};
    static constexpr float WHITE[3] = {0.83f, 0.82f, 0.76f};
    static constexpr float TIRE[3] = {0.12f, 0.12f, 0.12f};
    static constexpr float HUB[3] = {0.60f, 0.60f, 0.62f};

    static constexpr int TOP = 0;
    static constexpr int LINE = 1;
    static constexpr int KEEL = 2;

    static constexpr int WHEEL_SEGMENTS = 10;
    static constexpr double WHEEL_RADIUS = 0.15;
    static constexpr double WHEEL_WIDTH = 0.12;
    static constexpr double WHEEL_Y = 0.2;
    static constexpr double FRONT_WHEEL_X = -1.40;
    static constexpr double FRONT_WHEEL_Z = 0.85;
    static constexpr double BACK_WHEEL_X = 2.30;
    static constexpr double BACK_WHEEL_Z = 1.05;

    bool hasWheels;

    std::vector<Vector3> frontPoints;
    std::vector<Vector3> frontMiddlePoints;
    std::vector<Vector3> backMiddlePoints;
    std::vector<Vector3> backPoints;
    std::vector<Vector3> wheelPoints;

    void renderSection(const std::vector<Vector3>& a, const std::vector<Vector3>& b);
    void renderBack();
    void renderWheel(double x, double z);
    void calculatePoints();

public:
    Car(bool hasWheels = true);
    void update(double deltaTime) override;
    void loadTextures();

protected:
    void renderModel() override;
};