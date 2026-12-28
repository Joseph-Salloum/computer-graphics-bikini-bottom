#pragma once

#include "objects/GameObject.h"
#include "utils/Cuboid.h"

class GlassDoor : public GameObject
{
public:
    GlassDoor(double width, double height,int side);

    void update(double deltaTime) override;

protected:
    void renderModel() override;

private:
    static constexpr int NUM_POINTS = 20;

    double width;
    double height;
    int side;

    void renderFrame();
    void renderDoor();
    void renderHandle();
};