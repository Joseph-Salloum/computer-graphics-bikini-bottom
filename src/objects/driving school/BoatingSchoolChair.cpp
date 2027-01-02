#include "objects/driving school/BoatingSchoolChair.h"

BoatingSchoolChair::BoatingSchoolChair()
{
    backShell.setPosition({0.0, SEAT_HEIGHT, 0.0});
    backShell.setScale(SHELL_SCALE, SHELL_SCALE, SHELL_SCALE);

    seatShell.setPosition({0.0, SEAT_HEIGHT, 0.0});
    seatShell.setScale(SHELL_SCALE, SHELL_SCALE, SHELL_SCALE);
    seatShell.setRotation(SEAT_ROTATION_X, 0.0, SEAT_ROTATION_Z);

    calculatePoints();
    addTag("movable");
}

void BoatingSchoolChair::loadTextures()
{
    backShell.loadTextures();
    seatShell.loadTextures();
}

void BoatingSchoolChair::passTextures(unsigned int texture)
{
    backShell.passTextures(texture);
    seatShell.passTextures(texture);
}

void BoatingSchoolChair::renderModel()
{
    renderLegs();
    renderShells();
}

void BoatingSchoolChair::renderShells()
{
    backShell.render();
    seatShell.render();
}

void BoatingSchoolChair::renderLegs()
{
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);
    glColor3fv(LEG_COLOR);

    for (const std::vector<Vector3>& face : legFaces)
        Helper::fillFace(face);

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}

void BoatingSchoolChair::calculatePoints()
{
    double half = LEG_SIZE / 2.0;

    for (double x : {-LEG_X, LEG_X})
    {
        for (double z : {BACK_LEG_Z, FRONT_LEG_Z})
        {
            double x0 = x - half;
            double x1 = x + half;
            double z0 = z - half;
            double z1 = z + half;
            double y = SEAT_HEIGHT;

            legFaces.push_back({{x0, 0.0, z1}, {x1, 0.0, z1}, {x1, y, z1}, {x0, y, z1}});
            legFaces.push_back({{x1, 0.0, z0}, {x0, 0.0, z0}, {x0, y, z0}, {x1, y, z0}});
            legFaces.push_back({{x0, 0.0, z0}, {x0, 0.0, z1}, {x0, y, z1}, {x0, y, z0}});
            legFaces.push_back({{x1, 0.0, z1}, {x1, 0.0, z0}, {x1, y, z0}, {x1, y, z1}});
        }
    }
}