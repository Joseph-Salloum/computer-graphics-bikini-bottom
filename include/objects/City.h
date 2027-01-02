#pragma once

#include "objects/GameObject.h"
#include "objects/Terrain.h"
#include "houses/pineapple house/PineappleHouse.h"
#include "houses/rock house/RockHouse.h"
#include "houses/squidward house/SquidwardHouse.h"
#include "krusty krab/KKExterior.h"
#include "driving school/BoatingSchool.h"
#include "port/Port.h"
#include "rocket station/RocketStation.h"
#include "animation/AnimationTestObject.h"
#include "objects/shared/Flower.h"


class City : public GameObject
{
public:
    City();
    void loadTextures();
    void update(double deltaTime) override;

protected:
    void renderModel() override;

private:
    PineappleHouse pineapple;
    RockHouse rock;
    SquidwardHouse squidward;
    KrustyKrabExterior kk; 
    BoatingSchool school;
    Port port;
    RocketStation station;
  //  AnimationTestObject animationTest;
  Flower blueFlower{
    Color(0.0f, 0.1, 0.8),
    3.0f,
    false
  };

Flower redFlower{
    Color(0.9f, 0.0f, 0.0f),
    4.0f,
    true
};

Flower purpleFlower{
    Color(0.7f, 0.1f, 0.8f),
    2.5f,
    true
};

    Terrain ground{200.0, 200.0, 2.0, {
        {20, 20, 3.0},
        {21, 21, 3.0},
        {22, 22, 3.0},
        {23, 23, 3.0},
        {24, 24, 3.0},
        {25, 25, 3.0},
        {26, 26, 3.0},
        {30, 25, 0.0},
        {60, 70, 1.5}
    }};
};
