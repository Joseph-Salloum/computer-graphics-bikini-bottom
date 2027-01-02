#pragma once

#include "objects/GameObject.h"

class Chair : public GameObject
{
private:
    static constexpr double HEIGHT = 3.0;
    static constexpr double SMALL_RADIUS = 1.0;
    static constexpr double BIG_RADIUS = 1.5;
    static constexpr int POINTS = 60;

    static constexpr double X_EXTEND = BIG_RADIUS;
    static constexpr double Y_EXTEND = HEIGHT;

    unsigned int chairTexture;

    std::vector<Vector3> smallCircle;
    std::vector<Vector3> bigCircle;

    void calculatePoints();

    void renderCylinder(
        const std::vector<Vector3>& bottomCircle,
        const std::vector<Vector3>& topCircle,
        double bottomY,
        double topY
    );

public:
    Chair();

    void update(double deltaTime) override;
    void loadTextures();
    void passTextures(unsigned int texture);

protected:
    void renderModel() override;
};