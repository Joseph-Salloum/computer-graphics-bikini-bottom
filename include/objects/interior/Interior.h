#pragma once

#include "objects/GameObject.h"
#include "objects/interior/HouseSofa/HouseSofa.h"
#include "objects/interior/HouseChair/HouseChair.h"
#include "objects/interior/HouseTv/HouseTv.h"
#include "objects/interior/HouseWallFish/HouseWallFish.h"

class Interior : public GameObject
{
public:
    Interior();
    void loadTextures();
    void update(double deltaTime) override;

protected:
    void renderModel() override;

private:
    HouseSofa sofa;
    HouseChair chair1;
    HouseChair chair2;
    HouseTv tv;
    HouseWallFish wallFish;
};
