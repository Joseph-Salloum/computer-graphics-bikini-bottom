#include "physics/PhysicsWorld.h"

#include "objects/GameObject.h"
#include "physics/PhysicsBody.h"
#include "physics/CollisionManager.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <variant>

namespace
{
constexpr double COLLISION_RESPONSE_EPSILON = 1e-9;
}

PhysicsWorld::PhysicsWorld(
    const Vector3& gravity,
    double fixedTimeStep)
    : gravity(gravity),
      fixedTimeStep(fixedTimeStep),
      accumulatedTime(0.0),
      maxSubSteps(8)
{
    setFixedTimeStep(fixedTimeStep);
}

void PhysicsWorld::registerBody(GameObject* object)
{
    if (object != nullptr && object->getPhysicsBody() != nullptr)
        bodies.insert(object);
}

void PhysicsWorld::unregisterBody(GameObject* object)
{
    bodies.erase(object);
}

void PhysicsWorld::update(double frameDeltaTime)
{
    if (frameDeltaTime <= 0.0)
        return;

    accumulatedTime += std::min(
        frameDeltaTime,
        fixedTimeStep * maxSubSteps
    );

    unsigned int steps = 0;

    while (accumulatedTime >= fixedTimeStep &&
           steps < maxSubSteps)
    {
        simulateStep(fixedTimeStep);

        accumulatedTime -= fixedTimeStep;
        ++steps;
    }
}

void PhysicsWorld::simulateStep(double deltaTime)
{
    for (GameObject* object : bodies)
    {
        if (object == nullptr)
            continue;

        PhysicsBody* body = object->getPhysicsBody();

        if (body == nullptr)
            continue;

        const Vector3 desiredDisplacement =
            body->integrate(deltaTime, gravity);

        if (desiredDisplacement == Vector3::zero())
            continue;

        Collider* collider = object->getCollider();

        if (collider == nullptr || !collider->isEnabled())
        {
            object->setPosition(
                object->getPosition() + desiredDisplacement
            );

            continue;
        }

        const ColliderWorldGeometry worldGeometry =
            collider->calculateWorldGeometry(
                object->getColliderTransform()
            );

        const auto* aabb =
            std::get_if<AABBGeometry>(&worldGeometry);

        // Dynamic-body collision response currently supports AABBs.
        // Other collider shapes retain ordinary integrated movement.
        if (aabb == nullptr)
        {
            object->setPosition(
                object->getPosition() + desiredDisplacement
            );

            continue;
        }

        Vector3 blockedAxes = Vector3::zero();

        const Vector3 actualDisplacement =
            CollisionManager::resolveAABBMovement(
                object,
                *aabb,
                desiredDisplacement,
                blockedAxes
            );

        object->setPosition(
            object->getPosition() + actualDisplacement
        );

        const bool hadCollision =
            blockedAxes.x != 0.0 ||
            blockedAxes.y != 0.0 ||
            blockedAxes.z != 0.0;

        if (!hadCollision)
            continue;

        Vector3 velocity = body->getVelocity();

        // Kinematic bodies remain velocity-controlled.
        // They are blocked, but do not receive dynamic collision impulses.
        if (body->getType() != PhysicsBodyType::Dynamic)
        {
            if (blockedAxes.x != 0.0)
                velocity.x = 0.0;

            if (blockedAxes.y != 0.0)
                velocity.y = 0.0;

            if (blockedAxes.z != 0.0)
                velocity.z = 0.0;

            body->setVelocity(velocity);
            continue;
        }

        const Vector3 velocityBeforeResponse = velocity;

        const double restitution = body->getRestitution();
        const double friction = body->getFriction();

        // Calculate the magnitude of velocity along blocked axes.
        double blockedNormalSpeedSquared = 0.0;

        if (blockedAxes.x != 0.0)
        {
            blockedNormalSpeedSquared +=
                velocityBeforeResponse.x *
                velocityBeforeResponse.x;

            velocity.x =
                -restitution * velocityBeforeResponse.x;
        }

        if (blockedAxes.y != 0.0)
        {
            blockedNormalSpeedSquared +=
                velocityBeforeResponse.y *
                velocityBeforeResponse.y;

            velocity.y =
                -restitution * velocityBeforeResponse.y;
        }

        if (blockedAxes.z != 0.0)
        {
            blockedNormalSpeedSquared +=
                velocityBeforeResponse.z *
                velocityBeforeResponse.z;

            velocity.z =
                -restitution * velocityBeforeResponse.z;
        }

        const double blockedNormalSpeed =
            std::sqrt(blockedNormalSpeedSquared);

        // Normal impulse magnitude for collision against a stationary surface:
        //
        // Jn = m * (1 + e) * |vn|
        //
        const double normalImpulseMagnitude =
            body->getMass() *
            (1.0 + restitution) *
            blockedNormalSpeed;

        // Extract velocity tangent to the contact surface.
        Vector3 tangentialVelocity = Vector3::zero();

        if (blockedAxes.x == 0.0)
            tangentialVelocity.x = velocityBeforeResponse.x;

        if (blockedAxes.y == 0.0)
            tangentialVelocity.y = velocityBeforeResponse.y;

        if (blockedAxes.z == 0.0)
            tangentialVelocity.z = velocityBeforeResponse.z;

        const double tangentialSpeed =
            tangentialVelocity.length();

        // Coulomb friction:
        //
        // |Jt| <= mu * Jn
        //
        // Friction opposes tangential velocity.
        if (friction > 0.0 &&
            normalImpulseMagnitude > 0.0 &&
            tangentialSpeed > COLLISION_RESPONSE_EPSILON)
        {
            const double impulseNeededToStop =
                body->getMass() * tangentialSpeed;

            const double maximumFrictionImpulse =
                friction * normalImpulseMagnitude;

            const double frictionImpulse =
                std::min(
                    impulseNeededToStop,
                    maximumFrictionImpulse
                );

            const double remainingSpeedRatio =
                std::max(
                    0.0,
                    1.0 -
                    frictionImpulse / impulseNeededToStop
                );

            tangentialVelocity =
                tangentialVelocity * remainingSpeedRatio;

            if (blockedAxes.x == 0.0)
                velocity.x = tangentialVelocity.x;

            if (blockedAxes.y == 0.0)
                velocity.y = tangentialVelocity.y;

            if (blockedAxes.z == 0.0)
                velocity.z = tangentialVelocity.z;
        }

        body->setVelocity(velocity);
    }
}

void PhysicsWorld::setGravity(const Vector3& newGravity)
{
    gravity = newGravity;
}

const Vector3& PhysicsWorld::getGravity() const
{
    return gravity;
}

void PhysicsWorld::setFixedTimeStep(double timeStep)
{
    if (timeStep <= 0.0)
    {
        throw std::invalid_argument(
            "PhysicsWorld timestep must be greater than zero."
        );
    }

    fixedTimeStep = timeStep;
}

double PhysicsWorld::getFixedTimeStep() const
{
    return fixedTimeStep;
}