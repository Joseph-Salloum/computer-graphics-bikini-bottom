#pragma once

#include "objects/GameObject.h"
#include "../shared/Door.h"
#include "objects/interior/HouseSofa/HouseSofa.h"
#include "objects/interior/HouseChair/HouseChair.h"
#include "objects/interior/HouseTv/HouseTv.h"
#include "objects/interior/HouseWallFish/HouseWallFish.h"

class Interior : public GameObject
{
public:
    explicit Interior(Door& doorRef);
    void loadTextures();
    void update(double deltaTime) override;

protected:
    void renderModel() override;

private:
    Door& door;

    HouseSofa sofa;
    HouseChair chair1;
    HouseChair chair2;
    HouseTv tv;
    HouseWallFish wallFish;

    unsigned int wallTexture = 0, ceilingTexture = 0;
    static constexpr double ROOM_WIDTH = 8.3;
    static constexpr double ROOM_DEPTH = 8.5;
    static constexpr double ROOM_HEIGHT = 7;

    double roomHalfW;
    double roomFrontZ;
    double roomBackZ;
    double roomBottomY;
    double roomTopY;

    void calculateRoomPoints();
    void renderRoom();
};
