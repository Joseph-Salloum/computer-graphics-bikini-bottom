#pragma once

// Forward declaration
class GameObject;

class Animation
{
public:
    virtual ~Animation() = default;

    virtual void update(GameObject& target, double deltaTime) = 0;
};