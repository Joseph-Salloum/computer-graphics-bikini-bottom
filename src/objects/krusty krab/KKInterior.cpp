#include "objects/krusty krab/KKInterior.h"

KrustyKrabInterior::KrustyKrabInterior()
    : wall(WALL_WIDTH, WALL_HEIGHT, WALL_DEPTH,
           createDoors(), createWindows(),
           X_DIVIDE, Y_DIVIDE,
           Color(WALL_RED, WALL_GREEN, WALL_BLUE))
{
    wall.setPosition({0.0, 0.0, 0.0});
    tables = createTables();
    chairs = createChairs();
    cashier.setRotation(0,90,0);
    cashier.setScale(0.65,1.2,0.65);
    cashier.setPosition(0,0,3);
}

void KrustyKrabInterior::loadTextures(){
    for (Table& table : tables)
        table.loadTextures();
    for (Chair& chair : chairs)
        chair.loadTextures();
}

void KrustyKrabInterior::update(double deltaTime)
{
}

void KrustyKrabInterior::renderModel()
{
    wall.render();
    cashier.render();
    for (Table& table : tables)
        table.render();
    for (Chair& chair : chairs)
        chair.render();
    
}

std::vector<Door> KrustyKrabInterior::createDoors()
{
    std::vector<Door> doors(3, Door(DOOR_RADIUS, DOOR_HEIGHT));

    doors[0].setPosition({FIRST_DOOR_X, 0.0, 0.0});
    doors[1].setPosition({SECOND_DOOR_X, 0.0, 0.0});
    doors[2].setPosition({THIRD_DOOR_X, 0.0, 0.0});

    return doors;
}

std::vector<WindowFrame> KrustyKrabInterior::createWindows()
{
    WindowFrame WindowFrame(WINDOW_WIDTH, WINDOW_HEIGHT);
    WindowFrame.setPosition({WINDOW_X, WINDOW_Y, 0.0});

    return {WindowFrame};
}

std::vector<Table> KrustyKrabInterior::createTables()
{
    std::vector<Table> result(3);

    result[0].setPosition({-7.6, 0.0, 3.0});
    result[1].setPosition({0.4, 0.0, 8.5});
    result[2].setPosition({7.5, 0.0, 4.0});

    for (Table& table : result)
        table.setScale(0.35, 0.35, 0.35);

    return result;
}

std::vector<Chair> KrustyKrabInterior::createChairs()
{
    std::vector<Chair> result(6);

    result[0].setPosition({-9, 0.0, 3.0});
    result[1].setPosition({-6, 0.0, 3.0});
    result[2].setPosition({-1, 0.0, 8.5});
    result[3].setPosition({1.7, 0.0, 8.5});
    result[4].setPosition({6, 0.0, 4.0});
    result[5].setPosition({8.1, 0.0, 4.0});

    for (Chair& chair : result)
        chair.setScale(0.25, 0.25, 0.25);

    return result;
}