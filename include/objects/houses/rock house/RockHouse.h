#pragma once

#include "objects/GameObject.h"

class RockHouse : public GameObject
{
public:
    RockHouse();

    void loadTextures();
    void update(double deltaTime) override;

protected:
    void renderModel() override;

private:
    unsigned int rockTexture = 0;

    void renderAntenna();

    void drawTriangularPrism(
        const Vector3& start,
        const Vector3& end,
        double thickness
    );
};