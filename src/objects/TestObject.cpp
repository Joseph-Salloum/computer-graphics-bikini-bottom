
#include "objects/TestObject.h"

void TestObject::update(double deltaTime)
{
    // Rotate the object continuously.
    rotate(0.0, 60.0 * deltaTime, 0.0);
}

void TestObject::renderModel()
{
    // Draw a simple triangle as a test model.
    glColor3f(1.0, 0.0, 0.0);

    glBegin(GL_TRIANGLES);

    glVertex3d(0.0, 1.0, 0.0);
    glVertex3d(-1.0, -1.0, 0.0);
    glVertex3d(1.0, -1.0, 0.0);

    glEnd();
}
