#pragma once

#include "objects/GameObject.h"
#include "objects/driving school/BoatingSchoolBuilding.h"
#include "objects/driving school/BoatingSchoolFence.h"
#include "objects/driving school/BoatingSchoolLighthouse.h"
#include "objects/driving school/BoatingSchoolChair.h"
#include "objects/driving school/Board.h"
#include "objects/shared/Car.h"

class BoatingSchool : public GameObject
{
private:
    static constexpr double BUILDING_X = 0.0;
    static constexpr double BUILDING_Z = 0.0;
    static constexpr double LIGHTHOUSE_X = 9.8;
    static constexpr double LIGHTHOUSE_Z = -3.0;
    static constexpr double CAR_COUNT = 4;
    static constexpr double CAR_SPACE = 2.5;
    static constexpr int CHAIR_COUNT = 10;
    static constexpr double CHAIR_SPACE = 1.3;
    static constexpr double CHAIR_BASE_X = 0.0;
    static constexpr double CHAIR_BASE_Z = 0.0;
    static constexpr double CHAIR_ROTATION_Y = 90.0;


    BoatingSchoolBuilding building;
    BoatingSchoolLighthouse lighthouse;
    BoatingSchoolFence fence;
    std::vector<BoatingSchoolChair> chairs;
    Board board{3.5,2};
    std::vector<Car> cars;
    void claculateCars();
    void claculateChairs();

public:
    BoatingSchool();
    void loadTextures();

protected:
    void renderModel() override;
};