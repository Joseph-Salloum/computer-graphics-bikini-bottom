#ifndef CALLBACK
#ifdef _WIN32
#define CALLBACK __stdcall
#else
#define CALLBACK
#endif
#endif

#include <GLFW/glfw3.h>
#include <cstdlib>
#include <ctime>
#include <memory>
#include <variant>
#include <GL/glu.h>
#include "objects/TestObject.h"
#include "../include/objects/houses/pineapple house/PineappleHouse.h"
#include "../include/objects/houses/squidward house/SquidwardHouse.h"
#include "../include/objects/houses/rock house/RockHouse.h"
#include "../include/objects/rocket station/custom elements/LaunchPad.h"
#include "../include/objects/rocket station/custom elements/LaunchTower.h"
#include "../include/objects/rocket station/custom elements/Rocket.h"
#include "../include/objects/rocket station/custom elements/LaunchTowerArm.h"
#include "graphics/Camera.h"
#include "physics/CapsuleCollider.h"
#include "physics/CollisionManager.h"
#include "physics/PhysicsWorld.h"

namespace
{
    // GLFW C callbacks don't take member functions, so we point to the active Camera.
    Camera *g_camera = nullptr;
    bool g_cursorLocked = true;

    void mouseCallback(GLFWwindow * /*window*/, double xpos, double ypos)
    {
        if (g_camera != nullptr && g_cursorLocked)
        {
            g_camera->processMouseMove(xpos, ypos);
        }
    }

    void keyCallback(GLFWwindow *window, int key, int /*scancode*/, int action, int /*mods*/)
    {
        if (action != GLFW_PRESS || g_camera == nullptr)
        {
            return;
        }

        // Switch camera modes with number keys 1..4
        if (key == GLFW_KEY_1)
        {
            g_camera->setMode(CameraMode::FirstPerson);
        }
        else if (key == GLFW_KEY_2)
        {
            g_camera->setMode(CameraMode::ThirdPerson);
        }
        else if (key == GLFW_KEY_3)
        {
            g_camera->setMode(CameraMode::FreeRoam);
        }
        else if (key == GLFW_KEY_4)
        {
            g_camera->setMode(CameraMode::Orbit);
        }
        else if (key == GLFW_KEY_TAB)
        {
            // Toggle cursor lock so you can free your mouse if needed
            g_cursorLocked = !g_cursorLocked;
            glfwSetInputMode(
                window,
                GLFW_CURSOR,
                g_cursorLocked ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
            g_camera->resetMouse();
        }
    }
}

void initGL()
{
}

int main()
{
    if (!glfwInit())
        return EXIT_FAILURE;

    // Request a legacy-compatible OpenGL context.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    GLFWwindow *window = glfwCreateWindow(
        1200, 1200,
        "OpenGL Legacy - First Test",
        nullptr, nullptr);

    if (!window)
    {
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glEnable(GL_DEPTH_TEST);

    initGL();

    // --- [POINT 3: Mouse & Key Callbacks] ---
    Camera camera;
    camera.setMode(CameraMode::FreeRoam);

    // playerPos represents the player's feet/base position, not the camera eye position.
    Vector3 playerPos{0.0, 2.0, 8.0};
    CapsuleCollider playerCollider{0.65, 4.0, Vector3{0.0, 2.0, 0.0}};

    g_camera = &camera;
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, mouseCallback);
    glfwSetKeyCallback(window, keyCallback);
    // --------------------------------------

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    double lastTime = glfwGetTime();

    // SquidwardHouse ph(5,8,27);
    // ph.setRotation(0, -20, 0.0);
    // ph.setPosition(-20.0, -5.0, -70.0);
    // ph.setScale(0.7, 0.7, 0.7);
    // ph.loadTextures();
    // RockHouse ph1;
    // ph1.setRotation(0, -20, 0.0);
    // ph1.setPosition(0.0, -5.0, -70.0);
    // ph1.setScale(0.5, 0.5, 0.5);
    // PineappleHouse ph2;
    // ph2.setRotation(0, -20, 0.0);
    // ph2.setScale(0.7, 0.7, 0.7);
    // ph2.loadTextures();

    LaunchPad pad{10.0, 2.0};
    LaunchTower tower{14.0, 5, 2.0, 3.2};
    Rocket rocket{16.0, 1.5};

    LaunchTowerArm lowerLeft{2.5, 1.6, 1};
    LaunchTowerArm lowerRight{2.5, 1.6, -1};
    LaunchTowerArm upperLeft{2.5, 1.6, 1};
    LaunchTowerArm upperRight{2.5, 1.6, -1};

    tower.setPosition({-3.5, 2.0, 0.0});
    rocket.setPosition({0.0, 5.0, 0.0});

    double lowerY = 2.0 + 0.60 * 14.0;
    double upperY = 2.0 + 0.70 * 14.0;

    lowerLeft.setPosition({-2.5, lowerY, 0.0});
    lowerRight.setPosition({-2.5, lowerY, 0.0});
    upperLeft.setPosition({-2.5, upperY, 0.0});
    upperRight.setPosition({-2.5, upperY, 0.0});
    rocket.loadTextures();

    // The launch pad is the first registered environment collider. Other environment
    // GameObjects can be registered in the same way once their collider dimensions are known.
    CollisionManager::registerCollider(&pad);
    CollisionManager::registerCollider(&rocket);

    PhysicsWorld physicsWorld;

    rocket.setPhysicsBody(std::make_unique<PhysicsBody>(1.0));

    rocket.getPhysicsBody()->setRestitution(0.5);
    rocket.getPhysicsBody()->setFriction(1.0);

    physicsWorld.registerBody(&rocket);

    while (!glfwWindowShouldClose(window))
    {
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);

        if (height == 0)
            height = 1;

        glViewport(0, 0, width, height);

        glClearColor(0.06f, 0.07f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // --- [POINT 4a: Projection (far plane raised from 100 to 600)] ---
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        float aspect = static_cast<float>(width) / static_cast<float>(height);
        gluPerspective(45.0f, aspect, 0.1f, 600.0f);

        // --- [POINT 4b: DeltaTime + Input + Movement] ---
        double currentTime = glfwGetTime();
        double deltaTime = currentTime - lastTime;
        lastTime = currentTime;
        if (deltaTime > 0.05)
        {
            deltaTime = 0.05; // prevents big jumps after alt-tab
        }

        double forwardInput = 0.0;
        double rightInput = 0.0;
        double upInput = 0.0;

        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            forwardInput += 1.0;
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            forwardInput -= 1.0;
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            rightInput += 1.0;
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS || glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            rightInput -= 1.0;
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
            upInput += 1.0;
        if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
            upInput -= 1.0;

        if (camera.getMode() == CameraMode::FreeRoam)
        {
            // Developer camera: intentionally ignores all collision constraints.
            camera.updateFreeRoam(forwardInput, rightInput, upInput, deltaTime);
        }
        else if (camera.getMode() == CameraMode::FirstPerson ||
                 camera.getMode() == CameraMode::ThirdPerson)
        {
            const Vector3 desiredDisplacement = camera.calculatePlayerDisplacement(
                forwardInput, rightInput, deltaTime);

            const ColliderTransform playerTransform{
                playerPos,
                Vector3{0.0, 0.0, 0.0},
                Vector3{1.0, 1.0, 1.0}};

            const CapsuleGeometry playerGeometry = std::get<CapsuleGeometry>(
                playerCollider.calculateWorldGeometry(playerTransform));

            const Vector3 resolvedDisplacement = CollisionManager::resolveCapsuleMovement(
                playerGeometry, desiredDisplacement);

            playerPos = playerPos + resolvedDisplacement;
        }

        physicsWorld.update(deltaTime);

        // --- [POINT 4c: View Matrix (Camera) + Objects] ---
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        camera.applyViewMatrix(playerPos);

        glPushMatrix();
        
        // kk.update(deltaTime);
        pad.render();
        tower.render();
        rocket.render();
        lowerLeft.render();
        lowerRight.render();
        upperLeft.render();
        upperRight.render();

        glPopMatrix();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    CollisionManager::unRegisterCollider(&pad);
    CollisionManager::unRegisterCollider(&rocket);

    g_camera = nullptr;
    glfwDestroyWindow(window);
    glfwTerminate();

    return EXIT_SUCCESS;
}
