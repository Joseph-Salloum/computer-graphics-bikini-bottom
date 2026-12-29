#pragma once

#include "objects/GameObject.h"

class Table : public GameObject
{
private:
    static constexpr double RADIUS = 3.0;
    static constexpr double HEIGHT = 0.4;
    static constexpr double SPIKE_EXTRA = 0.9;
    static constexpr int ANGLE_STEP = 6;
    static constexpr double LEG_HEIGHT = 4;

    static constexpr double X_EXTEND = RADIUS + SPIKE_EXTRA;
    static constexpr double Y_EXTEND = HEIGHT;

    unsigned int woodTexture;

    std::vector<Vector3> topPoints;
    std::vector<Vector3> bottomPoints;

    void calculatePoints();

    void renderTop();
    void renderSides();

    void renderLeg();

public:
    Table();

    void update(double deltaTime) override;
    void loadTextures();

protected:
    void renderModel() override;
};