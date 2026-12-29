#include "objects/driving school/BoatingSchool.h"

BoatingSchool::BoatingSchool()
{
    building.setPosition({BUILDING_X, 0.0, BUILDING_Z});
    lighthouse.setPosition({LIGHTHOUSE_X, 0.0, LIGHTHOUSE_Z});
    fence.setPosition({0.0, 0.0, 0.0});
}

void BoatingSchool::loadTextures()
{
    building.loadTextures();
    lighthouse.loadTextures();
    fence.loadTextures();
}

void BoatingSchool::renderModel()
{
    building.render();
    lighthouse.render();
    fence.render();
}