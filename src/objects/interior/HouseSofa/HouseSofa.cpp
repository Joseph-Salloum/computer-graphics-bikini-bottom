#include "objects/interior/HouseSofa/HouseSofa.h"

HouseSofa::HouseSofa()
    : backLeft(0.2, 2, 12),
      backMiddle(0.2, 2, 12),
      backRight(0.2, 2, 12),
      seat(2, 0.3f, 1.2f, Vector3{0.0f, 0.15, 0.0f})
{
    backLeft.setRotation(0, 0, 90);
    backLeft.setPosition(1, 0.5, -0.5);

    backMiddle.setRotation(0, 0, 90);
    backMiddle.setPosition(1, 0.85, -0.5);

    backRight.setRotation(0, 0, 90);
    backRight.setPosition(1, 1.2, -0.5);
    addTag("movable");
}

void HouseSofa::loadTextures()
{
    seatTexture = LoadTexture("assets/textures/interior/sofa seat.jpeg");

    unsigned int backTexture = LoadTexture("assets/textures/interior/sofaback.jpg");
    unsigned int backFace = LoadTexture("assets/textures/interior/sofaback.jpg");

    backLeft.passtexture(backTexture, backFace);
    backMiddle.passtexture(backTexture, backFace);
    backRight.passtexture(backTexture, backFace);
    seat.passtexture(seatTexture);
}

void HouseSofa::update(double deltaTime)
{
    (void)deltaTime;
}

void HouseSofa::renderModel()
{
    backLeft.render();
    backMiddle.render();
    backRight.render();
    seat.render();
}
