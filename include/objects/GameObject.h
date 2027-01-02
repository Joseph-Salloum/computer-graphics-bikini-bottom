
#pragma once

#include <vector>
#include <string>
#include <GL/gl.h>
#include <memory>
#include "utils/MathUtils.h"
#include "../utils/Gfx.h"
#include "../utils/Helper.h"
#include "../utils/Texture.h"
#include "../utils/Color.h"
#include "physics/Collider.h"
#include "animation/AnimationController.h"
#include "physics/PhysicsBody.h"

class GameObject
{
public:
    GameObject();
    virtual ~GameObject() = default;

    GameObject(const GameObject& other);
    GameObject& operator=(const GameObject& other);
    GameObject(GameObject&&) noexcept = default;
    GameObject& operator=(GameObject&&) noexcept = default;

    // Update the object's logic.
    virtual void update(double deltaTime);

    // Render the object with its transformations.
    void render();

    // Position
    void setPosition(double x, double y, double z);

    void setPosition(Vector3 v);
    
    void translate(double x, double y, double z);

    // Rotation in degrees
    void setRotation(double x, double y, double z);
    void rotate(double x, double y, double z);

    // Scale
    void setScale(double x, double y, double z);

    void addTag(const std::string& tag);
    void removeTag(const std::string& tag);
    std::vector<std::string> getTags() const;
    bool isInTag(const std::string& tag) const;

    // Vector getters
    const Vector3& getPosition() const;
    const Vector3& getRotation() const;
    const Vector3& getScale() const;

    // Individual position getters
    double getX() const;
    double getY() const;
    double getZ() const;

    void setCollider(std::unique_ptr<Collider> collider);

    void setPhysicsBody(std::unique_ptr<PhysicsBody> body);
    PhysicsBody* getPhysicsBody();
    const PhysicsBody* getPhysicsBody() const;

    Collider* getCollider();
    const Collider* getCollider() const;

    ColliderTransform getColliderTransform() const;

    AnimationController& getAnimationController();

protected:
    // Implemented by each derived game object.
    virtual void renderModel() = 0;

    Vector3 position;
    Vector3 rotation;
    Vector3 scale;

private:
    std::vector<std::string> tags;
    std::unique_ptr<Collider> collider;

    AnimationController animationController;

    std::unique_ptr<PhysicsBody> physicsBody;
};
