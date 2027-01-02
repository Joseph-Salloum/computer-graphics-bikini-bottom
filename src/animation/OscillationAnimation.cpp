#include "animation/OscillationAnimation.h"
#include "objects/GameObject.h"

#include <cmath>

OscillationAnimation::OscillationAnimation(
    const Vector3& amplitude,
    double frequency)
    : amplitude(amplitude),
      frequency(frequency)
{
}


void OscillationAnimation::update(
    GameObject& target,
    double deltaTime)
{
    if (!initialized)
    {
        initialPosition = target.getPosition();
        initialized = true;
    }

    elapsedTime += deltaTime;

    double offset =
        std::sin(2.0 * PI * frequency * elapsedTime);

    target.setPosition(
        initialPosition.x + amplitude.x * offset,
        initialPosition.y + amplitude.y * offset,
        initialPosition.z + amplitude.z * offset
    );
}