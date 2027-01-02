#pragma once

#include "objects/GameObject.h"
#include "objects/shared/Cylinder.h"
#include "utils/Cuboid.h"

class HouseChair : public GameObject
{
public:
    HouseChair();
    void loadTextures();
    void update(double deltaTime) override;

protected:
    void renderModel() override;

private:
    Cuboid back;
    Cylinder seat;
    Cylinder leftArm;
    Cylinder rightArm;

    unsigned int backTexture = 0;
    unsigned int seatTexture = 0;
    unsigned int armTexture = 0;
    unsigned int seatsidesTexture = 0;
};
