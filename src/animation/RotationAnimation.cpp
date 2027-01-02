#include "animation/RotationAnimation.h"
#include "objects/GameObject.h"

RotationAnimation::RotationAnimation(
    const Vector3& axis,
    double speed)
    : axis(axis.normalized()),
      speed(speed)
{
}


void RotationAnimation::update(
    GameObject& target,
    double deltaTime)
{
    target.rotate(
        axis.x * speed * deltaTime,
        axis.y * speed * deltaTime,
        axis.z * speed * deltaTime
    );
}