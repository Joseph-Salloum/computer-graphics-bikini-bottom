#include "objects/interior/HouseChair/HouseChair.h"

HouseChair::HouseChair()
    : back(0.8f, 1, 0.2f, Vector3{0.0f, 0.6f, -0.35f}),
      seat(0.45, 0.16, 24),
      leftArm(0.08, 0.6, 24),
      rightArm(0.08, 0.6, 24)
{
    seat.setPosition(0.0, 0.1, 0.0);

    leftArm.setRotation(90, 0, 0);
    leftArm.setPosition(-0.4, 0.3, -0.3);

    rightArm.setRotation(90, 0, 0);
    rightArm.setPosition(0.4, 0.3, -0.3);
}

void HouseChair::loadTextures()
{
    backTexture = LoadTexture("assets/textures/interior/chair back face.jpeg");
    seatTexture = LoadTexture("assets/textures/interior/chair seat face.jpeg");
    seatsidesTexture = LoadTexture("assets/textures/interior/chair seat sides.jpeg");
    armTexture = LoadTexture("assets/textures/interior/chair seat sides.jpeg");

    seat.passtexture(seatsidesTexture, seatTexture);
    leftArm.passtexture(armTexture, armTexture);
    rightArm.passtexture(armTexture, armTexture);
}

void HouseChair::update(double deltaTime)
{
    (void)deltaTime;
}

void HouseChair::renderModel()
{
    back.passtexture(backTexture);
    back.render();
    seat.render();
    leftArm.render();
    rightArm.render();
}
