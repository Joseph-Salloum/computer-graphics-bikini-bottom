#include "objects/rocket station/RocketStation.h"

RocketStation::RocketStation()
    : pad(10.0, 2.0),
      tower(14.0, 5, 2.0, 3.2),
      rocket(16.0, 1.5),
      lowerLeft(2.5, 1.6, 1),
      lowerRight(2.5, 1.6, -1),
      upperLeft(2.5, 1.6, 1),
      upperRight(2.5, 1.6, -1)
{
    tower.setPosition(-3.5, 2.0, 0.0);
    rocket.setPosition(0.0, 2.0, 0.0);

    double lowerY = 2.0 + 0.60 * 14.0;
    double upperY = 2.0 + 0.70 * 14.0;

    lowerLeft.setPosition(-2.5, lowerY, 0.0);
    lowerRight.setPosition(-2.5, lowerY, 0.0);
    upperLeft.setPosition(-2.5, upperY, 0.0);
    upperRight.setPosition(-2.5, upperY, 0.0);
}

void RocketStation::loadTextures()
{
    rocket.loadTextures();
}

void RocketStation::update(double deltaTime)
{
    (void)deltaTime;
}

void RocketStation::renderModel()
{
    pad.render();
    tower.render();
    rocket.render();
    lowerLeft.render();
    lowerRight.render();
    upperLeft.render();
    upperRight.render();
}
