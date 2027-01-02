#pragma once

#include "utils/MathUtils.h"

enum class PhysicsBodyType
{
    Static,
    Dynamic,
    Kinematic
};

class PhysicsBody
{
public:
    explicit PhysicsBody(double mass = 1.0,
                         PhysicsBodyType type = PhysicsBodyType::Dynamic);

    void setMass(double mass);
    double getMass() const;

    void setType(PhysicsBodyType type);
    PhysicsBodyType getType() const;

    void setVelocity(const Vector3& velocity);
    const Vector3& getVelocity() const;

    const Vector3& getAcceleration() const;

    void setGravityEnabled(bool enabled);
    bool isGravityEnabled() const;

    // 0 = no bounce, 1 = perfectly elastic impact.
    void setRestitution(double restitution);
    double getRestitution() const;

    // Must be non-negative.
    void setFriction(double friction);
    double getFriction() const;

    void applyForce(const Vector3& force);
    void clearForces();
    const Vector3& getAccumulatedForce() const;

    Vector3 integrate(double deltaTime, const Vector3& gravity);

private:
    double mass;
    PhysicsBodyType type;

    Vector3 velocity;
    Vector3 acceleration;
    Vector3 accumulatedForce;

    bool gravityEnabled;

    double restitution;
    double friction;
};