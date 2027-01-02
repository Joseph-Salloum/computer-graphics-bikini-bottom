#include "physics/PhysicsBody.h"

#include <cmath>
#include <stdexcept>

PhysicsBody::PhysicsBody(double mass, PhysicsBodyType type)
    : mass(mass),
      type(type),
      velocity(Vector3::zero()),
      acceleration(Vector3::zero()),
      accumulatedForce(Vector3::zero()),
      gravityEnabled(true),
      restitution(0.0),
      friction(0.5)
{
    setMass(mass);
}

void PhysicsBody::setMass(double newMass)
{
    if (!std::isfinite(newMass) || newMass <= 0.0)
        throw std::invalid_argument(
            "PhysicsBody mass must be finite and greater than zero."
        );

    mass = newMass;
}

double PhysicsBody::getMass() const
{
    return mass;
}

void PhysicsBody::setType(PhysicsBodyType newType)
{
    type = newType;

    acceleration = Vector3::zero();
    accumulatedForce = Vector3::zero();

    if (type == PhysicsBodyType::Static)
        velocity = Vector3::zero();
}

PhysicsBodyType PhysicsBody::getType() const
{
    return type;
}

void PhysicsBody::setVelocity(const Vector3& newVelocity)
{
    velocity = newVelocity;
}

const Vector3& PhysicsBody::getVelocity() const
{
    return velocity;
}

const Vector3& PhysicsBody::getAcceleration() const
{
    return acceleration;
}

void PhysicsBody::setGravityEnabled(bool enabled)
{
    gravityEnabled = enabled;
}

bool PhysicsBody::isGravityEnabled() const
{
    return gravityEnabled;
}

void PhysicsBody::setRestitution(double newRestitution)
{
    if (!std::isfinite(newRestitution) ||
        newRestitution < 0.0 ||
        newRestitution > 1.0)
    {
        throw std::invalid_argument(
            "PhysicsBody restitution must be between 0 and 1."
        );
    }

    restitution = newRestitution;
}

double PhysicsBody::getRestitution() const
{
    return restitution;
}

void PhysicsBody::setFriction(double newFriction)
{
    if (!std::isfinite(newFriction) || newFriction < 0.0)
    {
        throw std::invalid_argument(
            "PhysicsBody friction must be finite and non-negative."
        );
    }

    friction = newFriction;
}

double PhysicsBody::getFriction() const
{
    return friction;
}

void PhysicsBody::applyForce(const Vector3& force)
{
    if (type == PhysicsBodyType::Dynamic)
        accumulatedForce = accumulatedForce + force;
}

void PhysicsBody::clearForces()
{
    accumulatedForce = Vector3::zero();
}

const Vector3& PhysicsBody::getAccumulatedForce() const
{
    return accumulatedForce;
}

Vector3 PhysicsBody::integrate(
    double deltaTime,
    const Vector3& gravity)
{
    if (deltaTime <= 0.0)
        return Vector3::zero();

    if (type == PhysicsBodyType::Static)
    {
        acceleration = Vector3::zero();
        velocity = Vector3::zero();
        clearForces();

        return Vector3::zero();
    }

    if (type == PhysicsBodyType::Kinematic)
    {
        acceleration = Vector3::zero();
        clearForces();

        return velocity * deltaTime;
    }

    acceleration = accumulatedForce * (1.0 / mass);

    if (gravityEnabled)
        acceleration = acceleration + gravity;

    // Semi-implicit Euler integration.
    velocity = velocity + acceleration * deltaTime;

    const Vector3 displacement = velocity * deltaTime;

    clearForces();

    return displacement;
}