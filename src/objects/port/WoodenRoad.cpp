#include "objects/port/WoodenRoad.h"

WoodenRoad::WoodenRoad()
{
    calculateRoads();
    calculatePillars();
}

void WoodenRoad::loadTextures()
{
    roadTexture = LoadTexture("assets/textures/port/road.jpeg");
    pillarSideTexture = LoadTexture("assets/textures/wood 1.jpg");
    for (Cuboid& road : roads)
        road.passtexture(roadTexture);
    pillarfaceTexture = LoadTexture("assets/textures/wood 2.jpg");
        for (Cylinder& pillar : pillars)
    {
        pillar.passtexture(pillarSideTexture,pillarfaceTexture);
    }
}

void WoodenRoad::renderModel()
{
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    glEnable(GL_TEXTURE_2D);

    renderRoads();
    renderPillars();

    if (!oldTexture)
        glDisable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}

void WoodenRoad::renderRoads()
{
    for (Cuboid& road : roads)
        road.render();
}

void WoodenRoad::renderPillars()
{
    for (Cylinder& pillar : pillars)
        pillar.render();
}

void WoodenRoad::calculateRoads()
{
    double centerY = DECK_Y + THICKNESS / 2.0;

    roads.emplace_back(  WIDTH,THICKNESS,MAIN_LENGTH/2, Vector3{0.0, centerY, MAIN_LENGTH/4});
    roads.emplace_back(  WIDTH,THICKNESS,MAIN_LENGTH/2, Vector3{0.0, centerY, -MAIN_LENGTH/4});
    roads[0].setRotation(0,90,0);
    roads[1].setRotation(0,90,0);
    for (int i = 0; i < SUB_COUNT; i++)
    {
        double centerZ = WIDTH / 2.0 + SUB_LENGTHS[i] / 2.0;

        roads.emplace_back(WIDTH, THICKNESS, SUB_LENGTHS[i], Vector3{SUB_XS[i], centerY, centerZ});
    }
}

void WoodenRoad::calculatePillars()
{
    pillars.reserve(PILLAR_COUNT);

    for (const auto& spot : PILLAR_POSITIONS)
    {
        pillars.emplace_back(PILLAR_RADIUS, PILLAR_HEIGHT, PILLAR_POINTS);
        pillars.back().setPosition({spot[0], 0.0, spot[1]});
    }
}