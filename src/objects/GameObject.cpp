
#include <utility>
#include "objects/GameObject.h"
#include <utility>

GameObject::GameObject()
    : position{0.0, 0.0, 0.0},
      rotation{0.0, 0.0, 0.0},
      scale{1.0, 1.0, 1.0}
{
}

GameObject::GameObject(const GameObject& other)
    : position(other.position),
      rotation(other.rotation),
      scale(other.scale),
      collider(other.collider ? other.collider->clone() : nullptr),
      physicsBody(other.physicsBody ? std::make_unique<PhysicsBody>(*other.physicsBody) : nullptr)
{
}

GameObject& GameObject::operator=(const GameObject& other)
{
    if (this == &other)
        return *this;

    // Clone first so the assignment remains safe if cloning throws.
    std::unique_ptr<Collider> copiedCollider =
        other.collider ? other.collider->clone() : nullptr;
    std::unique_ptr<PhysicsBody> copiedBody =
        other.physicsBody ? std::make_unique<PhysicsBody>(*other.physicsBody) : nullptr;

    position = other.position;
    rotation = other.rotation;
    scale = other.scale;
    collider = std::move(copiedCollider);
    physicsBody = std::move(copiedBody);

    return *this;
}

void GameObject::update(double deltaTime)
{
    // Default implementation does nothing.
    // Derived objects can override this method.
    animationController.update(*this, deltaTime);
}

void GameObject::render()
{
    glPushMatrix();

    glTranslated(position.x, position.y, position.z);

    glRotated(rotation.x, 1.0, 0.0, 0.0);
    glRotated(rotation.y, 0.0, 1.0, 0.0);
    glRotated(rotation.z, 0.0, 0.0, 1.0);

    glScaled(scale.x, scale.y, scale.z);

    renderModel();

    glPopMatrix();
}

void GameObject::setPosition(double x, double y, double z)
{
    position = Vector3{x, y, z};
}

void GameObject::setPosition(Vector3 v)
{
    position = v;
}

void GameObject::translate(double x, double y, double z)
{
    position = position + Vector3{x, y, z};
}

void GameObject::setRotation(double x, double y, double z)
{
    rotation = Vector3{x, y, z};
}

void GameObject::rotate(double x, double y, double z)
{
    rotation = rotation + Vector3{x, y, z};
}

void GameObject::setScale(double x, double y, double z)
{
    scale = Vector3{x, y, z};
}

const Vector3& GameObject::getPosition() const
{
    return position;
}

const Vector3& GameObject::getRotation() const
{
    return rotation;
}

const Vector3& GameObject::getScale() const
{
    return scale;
}

double GameObject::getX() const
{
    return position.x;
}

double GameObject::getY() const
{
    return position.y;
}

double GameObject::getZ() const
{
    return position.z;
}

void GameObject::setCollider(std::unique_ptr<Collider> collider) {
    this->collider = std::move(collider);
}

Collider* GameObject::getCollider() {
    return collider.get();
}

const Collider* GameObject::getCollider() const {
    return collider.get();
}

ColliderTransform GameObject::getColliderTransform() const {
    return {
        position,
        rotation,
        scale
    };
}

AnimationController& GameObject::getAnimationController() {
    return animationController;
}

void GameObject::setPhysicsBody(std::unique_ptr<PhysicsBody> body)
{
    physicsBody = std::move(body);
}

PhysicsBody* GameObject::getPhysicsBody()
{
    return physicsBody.get();
}

const PhysicsBody* GameObject::getPhysicsBody() const
{
    return physicsBody.get();
}

void GameObject::addTag(const std::string& tag)
{
    if (!isInTag(tag)) tags.push_back(tag);
}

void GameObject::removeTag(const std::string& tag)
{
    tags.erase(std::remove(tags.begin(), tags.end(), tag), tags.end());
}

std::vector<std::string> GameObject::getTags() const
{
    return tags;
}

bool GameObject::isInTag(const std::string& tag) const
{
    return std::find(tags.begin(), tags.end(), tag) != tags.end();
}
