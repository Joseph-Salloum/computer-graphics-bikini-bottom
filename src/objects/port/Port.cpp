#include "objects/port/Port.h"

Port::Port()
{
    createSubmarines();
}

void Port::update(double deltaTime)
{
    for (Submarine& submarine : submarines)
        submarine.update(deltaTime);
}
void Port::loadTextures()
{
    road.loadTextures();

    std::vector<unsigned int> textures;

    for (const std::string& path : TEXTURE_PATHS)
        textures.push_back(LoadTexture(path.c_str()));

    for (size_t i = 0; i < submarines.size(); i++)
        submarines[i].passTextures(textures[i % textures.size()]);
}

void Port::renderModel()
{
    road.render();
    renderSubmarines();
}

void Port::renderSubmarines()
{
    for (Submarine& submarine : submarines)
        submarine.render();
}

void Port::createSubmarines()
{
    submarines.reserve(SUBMARINE_COUNT);

    for (const SubmarineSpec& spec : SUBMARINES)
    {
        submarines.emplace_back(spec.width, spec.radius,
                                spec.wfins, spec.wportholes, spec.wpropellers);
        submarines.back().setPosition({spec.x, WATER_Y, spec.z});
        submarines.back().setRotation(0,90,0);
    }
}