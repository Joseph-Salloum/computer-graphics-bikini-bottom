#pragma once

#include "objects/GameObject.h"
#include "custom elements/LaunchPad.h"
#include "custom elements/LaunchTower.h"
#include "custom elements/Rocket.h"
#include "custom elements/LaunchTowerArm.h"

class RocketStation : public GameObject
{
public:
    RocketStation();
    void loadTextures();
    void update(double deltaTime) override;

protected:
    void renderModel() override;

private:
    LaunchPad pad;
    LaunchTower tower;
    Rocket rocket;
    LaunchTowerArm lowerLeft;
    LaunchTowerArm lowerRight;
    LaunchTowerArm upperLeft;
    LaunchTowerArm upperRight;
};
