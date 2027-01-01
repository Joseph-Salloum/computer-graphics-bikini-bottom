#pragma once

#include "animation/Animation.h"
#include "utils/MathUtils.h"

class RotationAnimation : public Animation
{
public:
    RotationAnimation(const Vector3& axis, double speed);

    void update(GameObject& target, double deltaTime) override;


private:
    Vector3 axis;
    double speed;
};