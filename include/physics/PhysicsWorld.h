#pragma once

#include <unordered_set>
#include "utils/MathUtils.h"

class GameObject;

class PhysicsWorld
{
public:
    explicit PhysicsWorld(const Vector3& gravity = Vector3{0.0, -9.81, 0.0},
                          double fixedTimeStep = 1.0 / 60.0);

    void registerBody(GameObject* object);
    void unregisterBody(GameObject* object);

    // Accumulates frame time and performs fixed-size simulation steps.
    void update(double frameDeltaTime);

    void setGravity(const Vector3& gravity);
    const Vector3& getGravity() const;

    void setFixedTimeStep(double timeStep);
    double getFixedTimeStep() const;

private:
    void simulateStep(double deltaTime);

    std::unordered_set<GameObject*> bodies;
    Vector3 gravity;
    double fixedTimeStep;
    double accumulatedTime;
    unsigned int maxSubSteps;
};
