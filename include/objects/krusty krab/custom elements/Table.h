#pragma once

#include "objects/GameObject.h"
#include "objects/shared/Cylinder.h"

class Table : public GameObject
{
private:
    static constexpr double RADIUS = 3.0;
    static constexpr double HEIGHT = 0.4;
    static constexpr double SPIKE_EXTRA = 0.9;
    static constexpr int ANGLE_STEP = 6;
    static constexpr double LEG_HEIGHT = 4;

    static constexpr double FOOT_RADIUS = 0.45;
    static constexpr double FOOT_HEIGHT = 0.35;

    static constexpr double X_EXTEND = RADIUS + SPIKE_EXTRA;
    static constexpr double Y_EXTEND = HEIGHT;
    bool withUmbrella;

    unsigned int umbrellaTexture;

    static constexpr int UMBRELLA_SEGMENTS = 12;
    static constexpr double UMBRELLA_RADIUS = 10.0;
    static constexpr double UMBRELLA_MID_RADIUS = 4.8;
    static constexpr double UMBRELLA_INNER_RADIUS = 0.8;
    static constexpr double UMBRELLA_HEIGHT = 8.5;

    std::vector<Vector3> umbrellaOuterPoints;
    std::vector<Vector3> umbrellaMiddlePoints;
    std::vector<Vector3> umbrellaInnerPoints;

    void renderUmbrella();
    void renderUmbrellaPole();
    void renderUmbrellaCanopy();
    unsigned int woodTexture;

    std::vector<Vector3> topPoints;
    std::vector<Vector3> bottomPoints;

    Cylinder foot;

    void calculatePoints();

    void renderTop();
    void renderSides();

    void renderLeg();
    void renderFoot();

public:
    Table(bool withUmbrella = false);

    void update(double deltaTime) override;
    void loadTextures();

    void passTextures(unsigned int woodTexture);

    void passTextures(unsigned int texture1, unsigned int texture2);

protected:
    void renderModel() override;
};