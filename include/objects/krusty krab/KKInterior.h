#pragma once

#include "objects/GameObject.h"
#include "objects/shared/Door.h"
#include "objects/shared/Car.h"
#include "objects/krusty krab/custom elements/Table.h"
#include "objects/krusty krab/custom elements/Chair.h"
#include "objects/shared/Wall.h"
#include "objects/shared/WindowFrame.h"

class KrustyKrabInterior : public GameObject
{
private:
    static constexpr double DOOR_RADIUS = 1;
    static constexpr double DOOR_HEIGHT = 4;
    static constexpr double WALL_WIDTH = 22.8;
    static constexpr double WALL_HEIGHT = 8.0;
    static constexpr double WALL_DEPTH = 0.2;
    static constexpr int X_DIVIDE = 90;
    static constexpr int Y_DIVIDE = 50;

    static constexpr float WALL_RED = 0.72f;
    static constexpr float WALL_GREEN = 0.82f;
    static constexpr float WALL_BLUE = 0.82f;

    static constexpr double FIRST_DOOR_X = -6;
    static constexpr double WINDOW_X = 0;
    static constexpr double SECOND_DOOR_X = 3.5;
    static constexpr double THIRD_DOOR_X = 7;

    static constexpr double WINDOW_WIDTH = 2.5;
    static constexpr double WINDOW_HEIGHT = 1.7;
    static constexpr double WINDOW_Y = (WALL_HEIGHT - WINDOW_HEIGHT) / 2.3;

    Wall wall;
    std::vector<Table> tables;
    std::vector<Chair> chairs;
    Car cashier{false};

    static std::vector<Door> createDoors();
    static std::vector<Table> createTables();
    static std::vector<Chair> createChairs();
    static std::vector<WindowFrame> createWindows();

public:
    KrustyKrabInterior();
    void loadTextures();
    void update(double deltaTime) override;

protected:
    void renderModel() override;
};