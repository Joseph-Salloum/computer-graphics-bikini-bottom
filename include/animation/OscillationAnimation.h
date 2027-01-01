#pragma once

#include "animation/Animation.h"
#include "utils/MathUtils.h"

class OscillationAnimation : public Animation
{
public:
    OscillationAnimation(
        const Vector3& amplitude,
        double frequency
    );

    void update(GameObject& target, double deltaTime) override;


private:
    Vector3 amplitude;
    double frequency;

    double elapsedTime = 0.0;

    Vector3 initialPosition;
    bool initialized = false;
};