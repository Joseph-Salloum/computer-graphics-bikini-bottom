#pragma once

#include <memory>
#include <vector>

#include "animation/Animation.h"

class AnimationController
{
public:
    void addAnimation(std::unique_ptr<Animation> animation);

    void update(GameObject& target, double deltaTime);

private:
    std::vector<std::unique_ptr<Animation>> animations;
};