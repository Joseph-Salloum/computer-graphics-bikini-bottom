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
#include <GL/glu.h>
#include "objects/TestObject.h"
#include "../include/objects/houses/pineapple house/PineappleHouse.h"
#include "../include/objects/houses/custom elements/Window.h"

void initGL() {

}

int main()
{
    if (!glfwInit())
        return EXIT_FAILURE;

    // Request a legacy-compatible OpenGL context.
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    GLFWwindow* window = glfwCreateWindow(
        800, 600,
        "OpenGL Legacy - First Test",
        nullptr, nullptr
    );

    if (!window)
    {
        glfwTerminate();
        return EXIT_FAILURE;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glEnable(GL_DEPTH_TEST);

    initGL();

    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    double time = glfwGetTime();
    double deltaTime;

    PineappleHouse ph(150, 160);
    ph.setRotation(0.0, 10, 0.0);
    ph.setPosition(0.0, -5.0, -50.0);
    ph.setScale(1, 1, 1);
    ph.loadTextures();

    while (!glfwWindowShouldClose(window))
    {
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);

        if (height == 0)
            height = 1;
        
        glViewport(0, 0, width, height);

        glClearColor(0.06f, 0.07f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();

        float aspect = (float)width / (float)height;
        gluPerspective(45.0f, aspect, 0.1f, 100.0f);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        double currentTime = glfwGetTime();

        deltaTime = currentTime - time;
        time = currentTime;

        ph.update(deltaTime);

        ph.render();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return EXIT_SUCCESS;
}
