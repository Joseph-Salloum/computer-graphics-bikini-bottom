#pragma once

#include "objects/GameObject.h"

class HouseWallFish : public GameObject
{
public:
    HouseWallFish();
    void loadTextures();
    void update(double deltaTime) override;

protected:
    void renderModel() override;
};
