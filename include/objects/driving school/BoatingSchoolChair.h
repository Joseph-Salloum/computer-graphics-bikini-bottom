#pragma once

#include <vector>

#include "objects/GameObject.h"
#include "objects/krusty krab/custom elements/Shell.h"

class BoatingSchoolChair : public GameObject
{
private:
    static constexpr double SHELL_SCALE = 0.09;
    static constexpr double SEAT_HEIGHT = 0.6;
    static constexpr double SEAT_ROTATION_X = -90.0;
    static constexpr double SEAT_ROTATION_Z = 180.0;

    static constexpr double LEG_SIZE = 0.08;
    static constexpr double LEG_X = 0.2;
    static constexpr double BACK_LEG_Z = 0.15;
    static constexpr double FRONT_LEG_Z = 0.8;

    static constexpr float LEG_COLOR[3] = {0.65f, 0.65f, 0.45f};

    Shell backShell;
    Shell seatShell;

    std::vector<std::vector<Vector3>> legFaces;

    void renderShells();
    void renderLegs();
    void calculatePoints();

public:
    BoatingSchoolChair();
    void loadTextures();
    void passTextures(unsigned int texture);

protected:
    void renderModel() override;
};