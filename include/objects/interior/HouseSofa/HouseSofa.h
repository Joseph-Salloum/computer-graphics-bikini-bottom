#pragma once

#include "objects/GameObject.h"
#include "objects/shared/Cylinder.h"
#include "utils/Cuboid.h"

class HouseSofa : public GameObject
{
public:
    HouseSofa();
    void loadTextures();
    void update(double deltaTime) override;

protected:
    void renderModel() override;

private:
    Cylinder backLeft;
    Cylinder backMiddle;
    Cylinder backRight;
    Cuboid seat;

    unsigned int seatTexture = 0;
};
