#include "graphics/Camera.h"
#include <GLFW/glfw3.h>
#include <GL/glu.h>
#include <cmath>

Camera::Camera()
{
    updateVectors();
}

void Camera::setMode(CameraMode newMode)
{
    mode = newMode;
    resetMouse();
}

CameraMode Camera::getMode() const
{
    return mode;
}

void Camera::resetMouse()
{
    firstMouse = true;
}

void Camera::processMouseMove(double xpos, double ypos, bool constrainPitch)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
        return;
    }

    double dx = xpos - lastX;
    double dy = lastY - ypos; // Reversed: screen Y goes down, OpenGL Y goes up
    lastX = xpos;
    lastY = ypos;

    yaw += dx * mouseSensitivity;
    pitch += dy * mouseSensitivity;

    if (constrainPitch)
    {
        if (pitch > 89.0)
            pitch = 89.0;
        if (pitch < -89.0)
            pitch = -89.0;
    }

    updateVectors();
}

void Camera::updateVectors()
{
    double yawRad = yaw * DEG2RAD;
    double pitchRad = pitch * DEG2RAD;

    Vector3 dir{
        std::cos(yawRad) * std::cos(pitchRad),
        std::sin(pitchRad),
        std::sin(yawRad) * std::cos(pitchRad)};
    forward = dir.normalized();

    Vector3 worldUp{0.0, 1.0, 0.0};
    right = forward.cross(worldUp).normalized();
    up = right.cross(forward).normalized();
}

Vector3 Camera::getFlatForward() const
{
    Vector3 flat{forward.x, 0.0, forward.z};
    if (flat.length() < 1e-6)
    {
        return Vector3{0.0, 0.0, -1.0};
    }
    return flat.normalized();
}

Vector3 Camera::getRight() const
{
    return right;
}

void Camera::updateFreeRoam(double forwardInput, double rightInput, double upInput, double deltaTime)
{
    double velocity = moveSpeed * deltaTime;
    Vector3 worldUp{0.0, 1.0, 0.0};

    freePos = freePos + forward * (forwardInput * velocity);
    freePos = freePos + right * (rightInput * velocity);
    freePos = freePos + worldUp * (upInput * velocity);
}

Vector3 Camera::calculatePlayerDisplacement(
    double forwardInput,
    double rightInput,
    double deltaTime) const
{
    Vector3 movement = getFlatForward() * forwardInput + right * rightInput;

    // Normalize diagonal input so diagonal movement is not faster than straight movement.
    const double movementLength = movement.length();
    if (movementLength > 1.0)
        movement = movement * (1.0 / movementLength);

    return movement * (moveSpeed * deltaTime);
}

void Camera::updatePlayerMovement(
    Vector3& playerPos,
    double forwardInput,
    double rightInput,
    double deltaTime) const
{
    playerPos = playerPos + calculatePlayerDisplacement(
        forwardInput, rightInput, deltaTime);
}

void Camera::applyViewMatrix(const Vector3 &playerPos) const
{
    Vector3 eye = freePos;
    Vector3 center = freePos + forward;

    switch (mode)
    {
    case CameraMode::FirstPerson:
        eye = playerPos + Vector3{0.0, eyeHeight, 0.0};
        center = eye + forward;
        break;

    case CameraMode::ThirdPerson:
        eye = playerPos - forward * thirdPersonDistance + Vector3{0.0, thirdPersonHeight, 0.0};
        center = playerPos + Vector3{0.0, eyeHeight * 0.5, 0.0};
        break;

    case CameraMode::Orbit:
        eye = orbitTarget - forward * orbitDistance;
        center = orbitTarget;
        break;

    case CameraMode::FreeRoam:
    default:
        eye = freePos;
        center = eye + forward;
        break;
    }

    gluLookAt(
        eye.x, eye.y, eye.z,
        center.x, center.y, center.z,
        up.x, up.y, up.z);
}