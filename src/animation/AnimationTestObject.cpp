#include "animation/AnimationTestObject.h"
#include <GL/gl.h>

void AnimationTestObject::renderModel()
{
    glBegin(GL_QUADS);

    // Front face
    glColor3f(1.0f, 0.0f, 0.0f);
    glVertex3d(-1, -1,  1);
    glVertex3d( 1, -1,  1);
    glVertex3d( 1,  1,  1);
    glVertex3d(-1,  1,  1);

    // Back face
    glColor3f(0.0f, 1.0f, 0.0f);
    glVertex3d(-1, -1, -1);
    glVertex3d(-1,  1, -1);
    glVertex3d( 1,  1, -1);
    glVertex3d( 1, -1, -1);

    // Left face
    glColor3f(0.0f, 0.0f, 1.0f);
    glVertex3d(-1, -1, -1);
    glVertex3d(-1, -1,  1);
    glVertex3d(-1,  1,  1);
    glVertex3d(-1,  1, -1);

    // Right face
    glColor3f(1.0f, 1.0f, 0.0f);
    glVertex3d(1, -1, -1);
    glVertex3d(1,  1, -1);
    glVertex3d(1,  1,  1);
    glVertex3d(1, -1,  1);

    // Top face
    glColor3f(1.0f, 0.0f, 1.0f);
    glVertex3d(-1, 1, -1);
    glVertex3d(-1, 1,  1);
    glVertex3d( 1, 1,  1);
    glVertex3d( 1, 1, -1);

    // Bottom face
    glColor3f(0.0f, 1.0f, 1.0f);
    glVertex3d(-1, -1, -1);
    glVertex3d( 1, -1, -1);
    glVertex3d( 1, -1,  1);
    glVertex3d(-1, -1,  1);

    glEnd();
}