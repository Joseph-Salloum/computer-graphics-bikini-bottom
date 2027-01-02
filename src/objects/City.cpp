#include "objects/City.h"

#include "animation/RotationAnimation.h"
#include "animation/OscillationAnimation.h"
#include "physics/AABBCollider.h"
#include "physics/CollisionManager.h"
#include "physics/DebugRenderer.h"

#include <algorithm>
#include <cmath>
#include <memory>
#include <variant>

namespace
{
class CollisionVolume final : public GameObject
{
protected:
    void renderModel() override
    {
        // Collision volumes are intentionally invisible.
    }
};

ColliderTransform makePlayerTransform(const Vector3& playerPosition)
{
    return {
        playerPosition,
        Vector3{0.0, 0.0, 0.0},
        Vector3{1.0, 1.0, 1.0}
    };
}
}

City::City()
    : pineapple(),
      rock(),
      squidward(5, 8, 27),
      kk(),
      school(),
      port(),
      station()
{
    pineapple.setScale(1.1, 1.1, 1.1);
    pineapple.setPosition(-80.0, 0.0, -63.0);
    pineapple.setRotation(0.0, 90.0, 0.0);

    rock.setScale(0.6, 0.6, 0.6);
    rock.setPosition(-78.0, 0.0, -28.0);
    rock.setRotation(0.0, 90.0, 0.0);

    squidward.setScale(1.0, 1.0, 1.0);
    squidward.setPosition(-80.0, 0.0, 5.0);
    squidward.setRotation(0.0, 90.0, 0.0);

    kk.setScale(1.1, 1.1, 1.1);
    kk.setPosition(-17.0, 0.0, -20.0);

    school.setScale(0.8, 0.8, 0.8);
    school.setPosition(58.0, 0.0, -50.0);

    station.setScale(1.7, 1.7, 1.7);
    station.setPosition(-82.0, 0.0, 70.0);
    station.setRotation(0.0, 180.0, 0.0);

    port.setScale(2.0, 2.0, 2.0);
    port.setPosition(50.0, 0.0, 61.0);

    configureEnvironmentColliders();
}

City::~City()
{
    for (const std::unique_ptr<GameObject>& volume : collisionVolumes)
        CollisionManager::unRegisterCollider(volume.get());
}

void City::addCollisionBox(
    const GameObject& owner,
    const Vector3& localCenter,
    const Vector3& localHalfExtents,
    bool isGround)
{
    auto volume = std::make_unique<CollisionVolume>();

    // Reuse the owning scene object's transform so the proxy follows its position,
    // rotation, and scale without depending on rendered mesh complexity.
    volume->setPosition(owner.getPosition());
    volume->setRotation(owner.getRotation().x,
                        owner.getRotation().y,
                        owner.getRotation().z);
    volume->setScale(owner.getScale().x,
                     owner.getScale().y,
                     owner.getScale().z);

    volume->setCollider(std::make_unique<AABBCollider>(
        localHalfExtents,
        localCenter));

    if (isGround)
        volume->addTag("ground");
    else
        volume->addTag("environment");

    CollisionManager::registerCollider(volume.get());
    collisionVolumes.push_back(std::move(volume));
}

void City::configureEnvironmentColliders()
{
    // Pineapple house: the rendered Door is positioned at local +Z (z = 5.5).
    // Leave the opening in that wall, centered on local X = 0. The house is
    // rotated 90 degrees in City, so local +Z becomes world +X.
    constexpr double pineappleRadius = 5.8;
    constexpr double pineappleWallHalfThickness = 0.65;
    constexpr double pineappleHalfHeight = 9.65;
    constexpr double pineappleDoorwayHalfWidth = 2.0;
    constexpr double pineappleFrontWallSegmentHalfWidth =
        (pineappleRadius - pineappleDoorwayHalfWidth) * 0.5;
    constexpr double pineappleFrontWallSegmentCenter =
        (pineappleRadius + pineappleDoorwayHalfWidth) * 0.5;

    // Back wall (local -Z).
    addCollisionBox(pineapple, {0.0, pineappleHalfHeight, -pineappleRadius},
                    {pineappleRadius, pineappleHalfHeight, pineappleWallHalfThickness});

    // Left and right side walls (local -X and +X).
    addCollisionBox(pineapple, {-pineappleRadius, pineappleHalfHeight, 0.0},
                    {pineappleWallHalfThickness, pineappleHalfHeight, pineappleRadius});
    addCollisionBox(pineapple, {pineappleRadius, pineappleHalfHeight, 0.0},
                    {pineappleWallHalfThickness, pineappleHalfHeight, pineappleRadius});

    // Front wall (local +Z), split around the actual doorway.
    addCollisionBox(
        pineapple,
        {-pineappleFrontWallSegmentCenter, pineappleHalfHeight, pineappleRadius},
        {pineappleFrontWallSegmentHalfWidth, pineappleHalfHeight, pineappleWallHalfThickness});
    addCollisionBox(
        pineapple,
        {pineappleFrontWallSegmentCenter, pineappleHalfHeight, pineappleRadius},
        {pineappleFrontWallSegmentHalfWidth, pineappleHalfHeight, pineappleWallHalfThickness});

    // Rock house is a solid boulder with no walk-through entrance.
    addCollisionBox(rock, {0.0, 0.0, 0.0}, {15.0, 15.0, 15.0});

    // Squidward house: approximate its circular shell with wall sections and
    // preserve the doorway opening on local +Z (world +X after rotation).
    constexpr double squidwardRadius = 7.5;
    constexpr double squidwardHalfHeight = 13.5;
    constexpr double squidwardWallHalfThickness = 0.8;
    addCollisionBox(squidward, {0.0, squidwardHalfHeight, -squidwardRadius},
                    {squidwardRadius, squidwardHalfHeight, squidwardWallHalfThickness});
    addCollisionBox(squidward, {-squidwardRadius, squidwardHalfHeight, 0.0},
                    {squidwardWallHalfThickness, squidwardHalfHeight, squidwardRadius});
    addCollisionBox(squidward, {squidwardRadius, squidwardHalfHeight, 0.0},
                    {squidwardWallHalfThickness, squidwardHalfHeight, squidwardRadius});
    addCollisionBox(squidward, {-4.5, squidwardHalfHeight, squidwardRadius},
                    {2.5, squidwardHalfHeight, squidwardWallHalfThickness});
    addCollisionBox(squidward, {4.5, squidwardHalfHeight, squidwardRadius},
                    {2.5, squidwardHalfHeight, squidwardWallHalfThickness});

    // Krusty Krab: perimeter walls with a five-unit opening at the front entrance.
    constexpr double kkWallHalfHeight = 4.0;
    constexpr double kkWallHalfThickness = 1.0;
    addCollisionBox(kk, {-10.8, kkWallHalfHeight, 0.0},
                    {kkWallHalfThickness, kkWallHalfHeight, 6.0});
    addCollisionBox(kk, {10.8, kkWallHalfHeight, 0.0},
                    {kkWallHalfThickness, kkWallHalfHeight, 6.0});
    addCollisionBox(kk, {0.0, kkWallHalfHeight, -5.8},
                    {10.8, kkWallHalfHeight, kkWallHalfThickness});
    addCollisionBox(kk, {-7.25, kkWallHalfHeight, 5.8},
                    {4.75, kkWallHalfHeight, kkWallHalfThickness});
    addCollisionBox(kk, {7.25, kkWallHalfHeight, 5.8},
                    {4.75, kkWallHalfHeight, kkWallHalfThickness});

    // Boating school: four wall sides, preserving the front doorway.
    constexpr double schoolWallHalfHeight = 2.65;
    constexpr double schoolWallHalfThickness = 0.22;
    addCollisionBox(school, {-5.9, schoolWallHalfHeight, 0.0},
                    {schoolWallHalfThickness, schoolWallHalfHeight, 3.55});
    addCollisionBox(school, {5.9, schoolWallHalfHeight, 0.0},
                    {schoolWallHalfThickness, schoolWallHalfHeight, 3.55});
    addCollisionBox(school, {0.0, schoolWallHalfHeight, -3.65},
                    {5.9, schoolWallHalfHeight, schoolWallHalfThickness});
    addCollisionBox(school, {-3.5, schoolWallHalfHeight, 3.65},
                    {2.5, schoolWallHalfHeight, schoolWallHalfThickness});
    addCollisionBox(school, {3.5, schoolWallHalfHeight, 3.65},
                    {2.5, schoolWallHalfHeight, schoolWallHalfThickness});

    // Lighthouse at the school compound.
    addCollisionBox(school, {9.8, 9.5, -3.0}, {3.25, 9.5, 3.25});

    // Wooden harbor walkways. These deck proxies are tagged as ground so the
    // player can land on them and jump again.
    constexpr double dockDeckY = 1.35;
    constexpr double dockHalfThickness = 0.15;
    addCollisionBox(port, {7.5, dockDeckY, 0.0},
                    {7.5, dockHalfThickness, 1.25}, true);
    addCollisionBox(port, {-7.5, dockDeckY, 0.0},
                    {7.5, dockHalfThickness, 1.25}, true);
    addCollisionBox(port, {-12.0, dockDeckY, 3.75},
                    {1.25, dockHalfThickness, 2.5}, true);
    addCollisionBox(port, {-2.0, dockDeckY, 5.75},
                    {1.25, dockHalfThickness, 4.5}, true);
    addCollisionBox(port, {11.0, dockDeckY, 4.5},
                    {1.25, dockHalfThickness, 3.25}, true);

    // Rocket launch pad is a walkable platform. The "ground" tag allows the
    // player controller to recognize it as a valid surface for jumping.
    addCollisionBox(station, {0.0, 1.0, 0.0}, {5.0, 1.0, 5.0}, true);
}

void City::loadTextures()
{
    pineapple.loadTextures();
    rock.loadTextures();
    squidward.loadTextures();
    kk.loadTextures();
    school.loadTextures();
    port.loadTextures();
    station.loadTextures();
}

void City::update(double deltaTime)
{
    port.update(deltaTime);
}

void City::renderDebugColliders() const
{
    for (const std::unique_ptr<GameObject>& volume : collisionVolumes)
    {
        if (!volume || volume->getCollider() == nullptr)
            continue;

        const bool isGround = volume->isInTag("ground");
        DebugRenderer::renderCollider(
            *volume->getCollider(),
            volume->getColliderTransform(),
            isGround ? 0.1f : 1.0f,
            isGround ? 0.85f : 0.25f,
            isGround ? 1.0f : 0.1f);
    }
}

Vector3 City::updatePlayerMovement(
    const Vector3& playerPosition,
    const CapsuleCollider& playerCollider,
    const Vector3& horizontalDisplacement,
    double deltaTime,
    bool jumpRequested)
{
    if (deltaTime <= 0.0)
        return playerPosition;

    const ColliderTransform initialTransform = makePlayerTransform(playerPosition);
    const CapsuleGeometry initialCapsule = std::get<CapsuleGeometry>(
        playerCollider.calculateWorldGeometry(initialTransform));

    const bool hasTaggedTerrain = ground.isInTag("ground");
    const double terrainHeight = hasTaggedTerrain
        ? ground.getHeight(
              playerPosition.x - position.x,
              playerPosition.z - position.z) * scale.y + position.y
        : -1e9;

    const bool onTerrain =
        hasTaggedTerrain &&
        playerPosition.y <= terrainHeight + 0.04 &&
        playerVerticalVelocity <= 0.0;
    const bool onTaggedPlatform =
        CollisionManager::isCapsuleGrounded(initialCapsule);
    const bool grounded = onTerrain || onTaggedPlatform;

    if (grounded && playerVerticalVelocity < 0.0)
        playerVerticalVelocity = 0.0;

    if (jumpRequested && grounded)
        playerVerticalVelocity = 9.0;

    // Gravity is integrated for the player independently of the rigid-body world.
    // The player is a camera/capsule controller, not a movable GameObject.
    playerVerticalVelocity -= 22.0 * deltaTime;

    const Vector3 desiredDisplacement =
        horizontalDisplacement + Vector3{0.0, playerVerticalVelocity * deltaTime, 0.0};

    const Vector3 resolvedDisplacement = CollisionManager::resolveCapsuleMovement(
        initialCapsule,
        desiredDisplacement);

    Vector3 newPosition = playerPosition + resolvedDisplacement;

    // A ceiling or overhead obstacle blocks upward movement; cancel upward velocity.
    if (playerVerticalVelocity > 0.0 &&
        resolvedDisplacement.y + 1e-6 < desiredDisplacement.y)
    {
        playerVerticalVelocity = 0.0;
    }

    const double newTerrainHeight = hasTaggedTerrain
        ? ground.getHeight(
              newPosition.x - position.x,
              newPosition.z - position.z) * scale.y + position.y
        : -1e9;

    // Terrain is a height field rather than an AABB. Resolve it using its actual
    // interpolated height, including the shallow depressions in the rendered mesh.
    if (hasTaggedTerrain && newPosition.y <= newTerrainHeight)
    {
        newPosition.y = newTerrainHeight;
        playerVerticalVelocity = 0.0;
    }
    else
    {
        const ColliderTransform newTransform = makePlayerTransform(newPosition);
        const CapsuleGeometry newCapsule = std::get<CapsuleGeometry>(
            playerCollider.calculateWorldGeometry(newTransform));

        if (playerVerticalVelocity <= 0.0 &&
            CollisionManager::isCapsuleGrounded(newCapsule))
        {
            playerVerticalVelocity = 0.0;
        }
    }

    return newPosition;
}

void City::renderModel()
{
    ground.render();

    pineapple.render();
    rock.render();
    squidward.render();
    kk.render();
    school.render();
    port.render();
    station.render();
}
