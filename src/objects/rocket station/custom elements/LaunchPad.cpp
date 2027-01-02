#include "objects/rocket station/custom elements/LaunchPad.h"

LaunchPad::LaunchPad(double width, double height)
    : width(width), height(height)
{
    calculatePoints();
}

void LaunchPad::renderModel()
{
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);

    renderCuboids(top);
    renderCuboids(legs);

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}

void LaunchPad::renderCuboids(std::vector<Cuboid>& cuboids)
{
    for (Cuboid& cuboid : cuboids)
        cuboid.render();
}

void LaunchPad::calculatePoints()
{
    top.emplace_back(width, TOP_THICKNESS*height, width,
                     Vector3{0.0, height - TOP_THICKNESS*height / 2.0, 0.0}, TOP_COLOR);
    double legHeight = (1-TOP_THICKNESS)*height;
    double offset = width / 2.0 - LEG_INSET - LEG_SIZE / 2.0;

    for (double x : {-offset, offset})
        for (double z : {-offset, offset})
            legs.emplace_back(LEG_SIZE, legHeight, LEG_SIZE,
                              Vector3{x, legHeight / 2.0, z},LEG_COLOR);
}