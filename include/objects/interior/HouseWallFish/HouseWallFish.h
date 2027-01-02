#pragma once

#include "objects/GameObject.h"

class HouseWallFish : public GameObject
{
public:
    HouseWallFish();

    void update(double deltaTime) override;
    void loadTextures();

protected:
    void renderModel() override;

private:
    static constexpr int POINTS = 13;
    static constexpr int LAYERS = 3;

    static constexpr double WIDTH = 5.0;
    static constexpr double HEIGHT = 2.4;

    static constexpr double BACK_Z = 0.0;
    static constexpr double MIDDLE_Z = 0.30;
    static constexpr double FRONT_Z = 0.60;

    static constexpr double MIDDLE_SCALE = 0.8;
    static constexpr double FRONT_SCALE = 0.3;

    static constexpr double CENTER_X = 0.0;
    static constexpr double CENTER_Y = 0.0;

    static constexpr double TEXTURE_WIDTH = WIDTH;
    static constexpr double TEXTURE_HEIGHT = HEIGHT + 0.5;

    std::vector<std::vector<Vector3>> fishLayers;
    std::vector<std::vector<std::pair<float, float>>> textureCoords;

    unsigned int fishTexture = 0;

    void calculatePoints();

    void renderFishLayers();
    void renderFishSides();
};