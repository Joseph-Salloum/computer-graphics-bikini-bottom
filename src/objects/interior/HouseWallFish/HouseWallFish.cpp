#include "objects/interior/HouseWallFish/HouseWallFish.h"

HouseWallFish::HouseWallFish()
{
    calculatePoints();
}

void HouseWallFish::update(double deltaTime)
{
}

void HouseWallFish::loadTextures()
{
    fishTexture = LoadTexture("assets/textures/interior/fish.png");
}

void HouseWallFish::renderModel()
{
    renderFishLayers();
    renderFishSides();
}

void HouseWallFish::calculatePoints()
{
    // Main silhouette, viewed from the front.
    std::vector<Vector3> mainPoints = {
        {-2.50,  0.85, 0.0},
        {-2.20,  1.12, 0.0},
        {-1.65,  1.20, 0.0},
        {-0.95,  1.12, 0.0},
        {-0.20,  0.90, 0.0},
        { 0.55,  0.62, 0.0},
        { 1.35,  0.30, 0.0},
        { 2.20, -0.02, 0.0},
        { 2.50, -0.18, 0.0},
        { 1.95, -0.60, 0.0},
        { 1.10, -0.90, 0.0},
        { 0.15, -1.08, 0.0},
        {-1.9, -1.02, 0.0}
    };

    fishLayers.clear();
    textureCoords.clear();

    const double scales[LAYERS] = {
        1.0,
        MIDDLE_SCALE,
        FRONT_SCALE
    };

    const double depths[LAYERS] = {
        BACK_Z,
        MIDDLE_Z,
        FRONT_Z
    };

    for (int layer = 0; layer < LAYERS; ++layer)
    {
        std::vector<Vector3> points;
        std::vector<std::pair<float, float>> uv;

        for (const Vector3& original : mainPoints)
        {
            double x = CENTER_X + (original.x - CENTER_X) * scales[layer];
            double y = CENTER_Y + (original.y - CENTER_Y) * scales[layer];

            points.push_back({x, y, depths[layer]});

            uv.push_back({
                static_cast<float>((x + TEXTURE_WIDTH / 2.0) / TEXTURE_WIDTH),
                static_cast<float>(1.0 - (y + TEXTURE_HEIGHT / 2.0) / TEXTURE_HEIGHT)
            });
        }

        fishLayers.push_back(points);
        textureCoords.push_back(uv);
    }
}

void HouseWallFish::renderFishLayers()
{
    glColor3f(1.0f, 1.0f, 1.0f);

    for (int layer = 0; layer < LAYERS; ++layer)
    {
        if (fishTexture != 0)
        {
            Helper::fillFace(
                fishLayers[layer],
                textureCoords[layer],
                fishTexture
            );
        }
        else
        {
            glColor3f(0.35f, 0.55f, 0.35f);
            Helper::fillFace(fishLayers[layer]);
            glColor3f(1.0f, 1.0f, 1.0f);
        }
    }
}

void HouseWallFish::renderFishSides()
{
    if (fishTexture != 0)
        glColor3f(1.0f, 1.0f, 1.0f);
    else
        glColor3f(0.25f, 0.35f, 0.35f);

    for (int layer = 0; layer < LAYERS - 1; ++layer)
    {
        const std::vector<Vector3>& back = fishLayers[layer];
        const std::vector<Vector3>& front = fishLayers[layer + 1];

        for (int i = 0; i < POINTS; ++i)
        {
            int next = (i + 1) % POINTS;

            std::vector<Vector3> face = {
                back[i],
                back[next],
                front[next],
                front[i]
            };

            std::vector<std::pair<float, float>> uv;

            for (const Vector3& point : face)
            {
                uv.push_back({
                    static_cast<float>((point.x + TEXTURE_WIDTH / 2.0) / TEXTURE_WIDTH),
                    static_cast<float>(1.0 - (point.y + TEXTURE_HEIGHT / 2.0) / TEXTURE_HEIGHT)
                });
            }

            if (fishTexture != 0)
                Helper::fillFace(face, uv, fishTexture);
            else
                Helper::fillFace(face);
        }
    }

    glColor3f(1.0f, 1.0f, 1.0f);
}