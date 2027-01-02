#pragma once

#include "utils/MathUtils.h"

enum class CameraMode
{
    FirstPerson,
    ThirdPerson,
    FreeRoam,
    Orbit
};

class Camera
{
public:
    Camera();

    void setMode(CameraMode mode);
    CameraMode getMode() const;

    void processMouseMove(double xpos, double ypos, bool constrainPitch = true);
    void resetMouse();

    void updateFreeRoam(double forwardInput, double rightInput, double upInput, double deltaTime);

    // Returns the player's intended displacement. Physics must resolve it before applying it.
    Vector3 calculatePlayerDisplacement(
        double forwardInput,
        double rightInput,
        double deltaTime) const;

    // Retained for compatibility with existing movement code that does not use collision.
    void updatePlayerMovement(
        Vector3& playerPos,
        double forwardInput,
        double rightInput,
        double deltaTime) const;

    void applyViewMatrix(const Vector3& playerPos) const;

    Vector3 getFlatForward() const;
    Vector3 getRight() const;
    double getYaw() const { return yaw; }

    Vector3 orbitTarget{0.0, 10.0, -80.0};
    double orbitDistance{45.0};
    double thirdPersonDistance{18.0};
    double thirdPersonHeight{6.0};
    double eyeHeight{3.0};
    double moveSpeed{25.0};
    double mouseSensitivity{0.12};

private:
    void updateVectors();

    CameraMode mode{CameraMode::FreeRoam};
    Vector3 freePos{0.0, 10.0, 20.0};
    Vector3 forward{0.0, 0.0, -1.0};
    Vector3 right{1.0, 0.0, 0.0};
    Vector3 up{0.0, 1.0, 0.0};

    double yaw{-90.0};
    double pitch{0.0};

    bool firstMouse{true};
    double lastX{0.0};
    double lastY{0.0};
};
