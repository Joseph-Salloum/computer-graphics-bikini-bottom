#include "animation/AnimationController.h"

#include <utility>

void AnimationController::addAnimation(
    std::unique_ptr<Animation> animation)
{
    if (animation)
    {
        animations.push_back(std::move(animation));
    }
}

void AnimationController::update(
    GameObject& target, double deltaTime)
{
    for (const auto& animation : animations)
    {
        animation->update(target, deltaTime);
    }
}