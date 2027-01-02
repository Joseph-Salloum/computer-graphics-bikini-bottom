#include "objects/City.h"
#include "animation/RotationAnimation.h"
#include "animation/OscillationAnimation.h"
#include <memory>
City::City()
    : pineapple(),
      rock(),
      squidward(5, 8, 27),
      kk(),
      school(),
      port(),
      station()
{
    pineapple.setScale(1.1, 1.1, 1.1);
    pineapple.setPosition(-80.0, 0.0, -63.0);
    pineapple.setRotation(0.0, 90.0, 0.0);

    rock.setScale(0.6, 0.6, 0.6);
    rock.setPosition(-78.0, 0.0, -28.0);
    rock.setRotation(0.0, 90.0, 0.0);

    squidward.setScale(1.0, 1.0, 1.0);
    squidward.setPosition(-80.0, 0.0, 5.0);
    squidward.setRotation(0.0, 90.0, 0.0);

    kk.setScale(1.1, 1.1, 1.1);
    kk.setPosition(-17.0, 0.0, -20.0);

    school.setScale(0.8, 0.8, 0.8);
    school.setPosition(58.0, 0.0, -50.0);

    station.setScale(1.7, 1.7, 1.7);
    station.setPosition(-82.0, 0.0, 70.0);
    station.setRotation(0.0, 180.0, 0.0);

    port.setScale(2.0, 2.0, 2.0);
    port.setPosition(50.0, 0.0, 61.0);

    blueFlower.setPosition(-30.0, 0.0, 0.0);
    redFlower.setPosition(-20.0, 0.0, 0.0);
    purpleFlower.setPosition(-10.0, 0.0, 0.0);

    /*Temporary animation test object
animationTest.setPosition(0.0, 5.0, 0.0);
animationTest.setScale(1.5, 1.5, 1.5);

animationTest.getAnimationController().addAnimation(
    std::make_unique<RotationAnimation>(
        Vector3{0.0, 1.0, 0.0},
        90.0
    )
);

animationTest.getAnimationController().addAnimation(
    std::make_unique<OscillationAnimation>(
        Vector3{0.0, 0.5, 0.0},
        0.5
    )
);*/
}

void City::loadTextures()
{
    pineapple.loadTextures();
    rock.loadTextures();
    squidward.loadTextures();
    kk.loadTextures();
    school.loadTextures();
    port.loadTextures();
    station.loadTextures();
}

void City::update(double deltaTime)
{
    port.update(deltaTime);
    //animationTest.update(deltaTime);
}

void City::renderModel()
{
    ground.render();

    pineapple.render();
    rock.render();
    squidward.render();
    kk.render();
    school.render();
    port.render();
    station.render();
    blueFlower.render();
    redFlower.render();
    purpleFlower.render();
   // animationTest.render();
}
