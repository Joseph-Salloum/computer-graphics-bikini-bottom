#include "objects/interior/Interior.h"

Interior::Interior()
{
    sofa.setPosition(0.0, 0.0, -2.0);

    chair1.setPosition(-2.2, 0.0, -0.5);
    chair1.setRotation(0, 45, 0);

    chair2.setPosition(2.2, 0.0, -0.5);
    chair2.setRotation(0, -45, 0);

    tv.setPosition(0.0, 0.3, 2.4);
    tv.setRotation(0, 180, 0);
    tv.setScale(0.3,0.3,0.3);

    wallFish.setPosition(0.0, 1.5, 0.0);
}

void Interior::loadTextures()
{
    sofa.loadTextures();
    chair1.loadTextures();
    chair2.loadTextures();
    tv.loadTextures();
    wallFish.loadTextures();
}

void Interior::update(double deltaTime)
{
    (void)deltaTime;
}

void Interior::renderModel()
{
    sofa.render();
    chair1.render();
    chair2.render();
    tv.render();
    wallFish.render();
}
