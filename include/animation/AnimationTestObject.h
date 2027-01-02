#pragma once
#include "objects/GameObject.h"
#include "GLFW/glfw3.h"

class AnimationTestObject : public GameObject
{

    protected:
        void renderModel() override;
};