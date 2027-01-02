#include "objects/driving school/BoatingSchool.h"


BoatingSchool::BoatingSchool()
{
    building.setPosition({BUILDING_X, 0.0, BUILDING_Z});
    lighthouse.setPosition({LIGHTHOUSE_X, 0.0, LIGHTHOUSE_Z});
    fence.setPosition({0.0, 0.0, 0.0});
    board.setPosition(building.WIDTH/2-building.WALL_THICKNESS-0.4, 1.8, 0.0);
    board.setRotation(0, 90, 0);
    claculateChairs();
    claculateCars();
}

void BoatingSchool::loadTextures()
{
    building.loadTextures();
    lighthouse.loadTextures();
    fence.loadTextures();
    board.loadTextures();
    unsigned int shell = LoadTexture("assets/textures/kk/eshell.jpeg");

    for (BoatingSchoolChair& chair : chairs)
    {
        chair.passTextures(shell);
    }
}

void BoatingSchool::renderModel()
{
    building.render();
    lighthouse.render();
    fence.render();
    board.render();

    for (BoatingSchoolChair& chair : chairs)
        chair.render();

    for(int i = 0 ; i < CAR_COUNT ; i++){
        cars[i].render();
    }
}

void BoatingSchool::claculateChairs()
{
    chairs.resize(CHAIR_COUNT);
    const int rowCounts[3] = {4, 4, 2};
    int idx = 0;
    for (int row = 0; row < 3; ++row) {
        for (int i = 0; i < rowCounts[row]; ++i) {
            chairs[idx].setPosition(CHAIR_BASE_X - row * CHAIR_SPACE, building.BASE_HEIGHT , -building.DEPTH/2 + 2 + i * CHAIR_SPACE);
            chairs[idx].setRotation(0,90,0);
            chairs[idx].setScale(0.7,0.7,0.7);
            ++idx;
        }
    }
}


void BoatingSchool::claculateCars()
{
    for(int i = 0 ; i < CAR_COUNT ; i++){
        Car c = Car(true);
        c.setPosition(-7, 0, 6 + i*CAR_SPACE);
        c.setScale(0.6,0.6,0.6);
        cars.push_back(c);
    }
}