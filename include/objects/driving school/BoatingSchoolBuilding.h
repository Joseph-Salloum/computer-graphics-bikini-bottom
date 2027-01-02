#pragma once

#include "objects/GameObject.h"
#include "objects/shared/Door.h"
#include "objects/shared/Wall.h"
#include "objects/shared/WindowFrame.h"

class BoatingSchoolBuilding : public GameObject
{
private:

    static constexpr float WALL_COLOR[3] = {0.95f, 0.80f, 0.30f};
    static constexpr float BASE_COLOR[3] = {0.72f, 0.68f, 0.60f};
    static constexpr float ROOF_COLOR[3] = {0.45f, 0.30f, 0.20f};

    std::vector<Wall> walls;
    std::vector<std::vector<Vector3>> baseFaces;
    std::vector<std::vector<Vector3>> roofFaces;
    std::vector<std::vector<Vector3>> gableFaces;

    void renderFaces(const std::vector<std::vector<Vector3>>& faces, const float* color);
    void createWalls();
    void addWall(double width, const Vector3& position, double angle, const std::vector<Door>& doors, const std::vector<RectWindow>& windows);
    static std::vector<RectWindow> createWindows(const std::vector<double>& positions);
    void calculatePoints();

public:
    BoatingSchoolBuilding();
    void loadTextures();
    static constexpr double WIDTH = 12.0;
    static constexpr double DEPTH = 7.5;
    static constexpr double WALL_HEIGHT = 5.3;
    static constexpr double WALL_THICKNESS = 0.15;
    static constexpr double CELL_SIZE = 0.25;

    static constexpr double BASE_HEIGHT = 0.45;
    static constexpr double BASE_MARGIN = 0.15;

    static constexpr double ROOF_HEIGHT = 2.2;
    static constexpr double OVERHANG = 0.1;
    static constexpr double RIDGE_OVERHANG = 0.3;

    static constexpr double DOOR_RADIUS = 1.0;
    static constexpr double DOOR_HEIGHT = 2.0;

    static constexpr double WINDOW_WIDTH = 2.0;
    static constexpr double WINDOW_HEIGHT = 1.75;
    static constexpr double WINDOW_Y = 1.4;
    static constexpr double FRONT_WINDOW_X = 3;

protected:
    void renderModel() override;
};