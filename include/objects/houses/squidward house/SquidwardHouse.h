#pragma once

#include "objects/GameObject.h"
#include "utils/Cuboid.h"
#include "objects/houses/custom elements/Door.h"
#include "objects/houses/custom elements/Window.h"

#include <vector>

class SquidwardHouse : public GameObject
{
public:
    SquidwardHouse(double upperRadius, double lowerRadius, double height);

    void loadTextures();
    void update(double deltaTime) override;

protected:
    void renderModel() override;

private:
    static constexpr int FRONT_POINTS = 50;
    static constexpr int BACK_POINTS = 12;
    static constexpr int TOTAL_POINTS = FRONT_POINTS + BACK_POINTS;

    double upperRadius;
    double lowerRadius;
    double height;

    unsigned int houseTexture = 0;

    std::vector<Vector3> lowerCircle;
    std::vector<Vector3> upperCircle;

    Door door{2,7.5};
    Window leftWindow{1.5};
    Window rightWindow{1.5};

    void calculateSidePoints();

    void renderBody();
    void renderEars();
    void renderEyebrow();
    void renderNose();

    double getRadiusAtHeight(double y) const;
};