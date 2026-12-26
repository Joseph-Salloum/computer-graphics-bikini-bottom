#pragma once

#include "objects/GameObject.h"

class TestObject : public GameObject
{
public:
    void update(double deltaTime) override;

protected:
    void renderModel() override;
};
