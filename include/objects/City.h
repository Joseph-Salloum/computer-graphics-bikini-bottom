#pragma once

#include <memory>
#include <vector>

#include "objects/GameObject.h"
#include "objects/Terrain.h"
#include "houses/pineapple house/PineappleHouse.h"
#include "houses/rock house/RockHouse.h"
#include "houses/squidward house/SquidwardHouse.h"
#include "krusty krab/KKExterior.h"
#include "driving school/BoatingSchool.h"
#include "port/Port.h"
#include "rocket station/RocketStation.h"
#include "animation/AnimationTestObject.h"
#include "physics/CapsuleCollider.h"

class City : public GameObject
{
public:
    City();
    ~City() override;

    void loadTextures();
    void update(double deltaTime) override;

    // Renders the registered environment collision proxies for development/debugging.
    void renderDebugColliders() const;

    // Applies horizontal movement, gravity, jumping, and collision resolution to the player.
    Vector3 updatePlayerMovement(
        const Vector3& playerPosition,
        const CapsuleCollider& playerCollider,
        const Vector3& horizontalDisplacement,
        double deltaTime,
        bool jumpRequested);

protected:
    void renderModel() override;

private:
    void addCollisionBox(
        const GameObject& owner,
        const Vector3& localCenter,
        const Vector3& localHalfExtents,
        bool isGround = false);

    void configureEnvironmentColliders();

    PineappleHouse pineapple;
    RockHouse rock;
    SquidwardHouse squidward;
    KrustyKrabExterior kk;
    BoatingSchool school;
    Port port;
    RocketStation station;

    Terrain ground{200.0, 200.0, 2.0, {
        {20, 20, 3.0},
        {21, 21, 3.0},
        {22, 22, 3.0},
        {23, 23, 3.0},
        {24, 24, 3.0},
        {25, 25, 3.0},
        {26, 26, 3.0},
        {30, 25, 0.0},
        {60, 70, 1.5}
    }};

    // Collision-only GameObjects. They have no rendering responsibilities.
    std::vector<std::unique_ptr<GameObject>> collisionVolumes;

    double playerVerticalVelocity{0.0};
};
