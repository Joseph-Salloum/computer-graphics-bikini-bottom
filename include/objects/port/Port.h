#pragma once

#include "objects/GameObject.h"
#include "objects/port/Submarine.h"
#include "objects/port/WoodenRoad.h"

class Port : public GameObject
{
private:
    struct SubmarineSpec
    {
        double width;
        double radius;
        double x;
        double z;
        bool wfins;
        bool wportholes;
        bool wpropellers;
    };

    static constexpr double WATER_Y = 0.3;
    static constexpr int SUBMARINE_COUNT = 5;
    static constexpr SubmarineSpec SUBMARINES[SUBMARINE_COUNT] = {
        {5.0, 1.1, -9, 4, true, true, true},
        {3.8, 0.9, 15, 5, false, true, true},
        {8.0, 1.5, -5.7, 7, false, false, true},
        {6.0, 0.8, 2, 5, true, false, false},
        {10, 1, 7, 8, true, true, true}
    };
    inline static const std::vector<std::string> TEXTURE_PATHS = {
    "assets/textures/brick 2.jpg",
    "assets/textures/brick 3.jpg",
    "assets/textures/brick.jpg",
    "assets/textures/grass.jpg"
};

    WoodenRoad road;
    std::vector<Submarine> submarines;

    void renderSubmarines();
    void createSubmarines();

public:
    Port();

    void update(double deltaTime) override;
    void loadTextures();

protected:
    void renderModel() override;
};