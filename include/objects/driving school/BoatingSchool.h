#pragma once

#include "objects/GameObject.h"
#include "objects/driving school/BoatingSchoolBuilding.h"
#include "objects/driving school/BoatingSchoolFence.h"
#include "objects/driving school/BoatingSchoolLighthouse.h"

class BoatingSchool : public GameObject
{
private:
    static constexpr double BUILDING_X = 0.0;
    static constexpr double BUILDING_Z = 0.0;
    static constexpr double LIGHTHOUSE_X = 9.8;
    static constexpr double LIGHTHOUSE_Z = -3.0;

    BoatingSchoolBuilding building;
    BoatingSchoolLighthouse lighthouse;
    BoatingSchoolFence fence;

public:
    BoatingSchool();
    void loadTextures();

protected:
    void renderModel() override;
};