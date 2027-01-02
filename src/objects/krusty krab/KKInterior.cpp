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
    cashier.setScale(0.6,1.15,0.6);
    cashier.setPosition(0,0,2.5);
}

void KrustyKrabInterior::loadTextures(){
    unsigned int woodTexture = LoadTexture("assets/textures/kk/kk table.jpeg");
    unsigned int woodTexture2 = LoadTexture("assets/textures/kk/kk chair.jpeg");
    unsigned int umbrella = LoadTexture("assets/textures/kk/umbrella.jpeg");
    
    for (Table& table : tables)
        table.passTextures(woodTexture, umbrella);
    for (Chair& chair : chairs)
        chair.passTextures(woodTexture2);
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

std::vector<RectWindow> KrustyKrabInterior::createWindows()
{
    RectWindow WindowFrame(WINDOW_WIDTH, WINDOW_HEIGHT);
    WindowFrame.setPosition({WINDOW_X, WINDOW_Y, 0.0});

    return {WindowFrame};
}

std::vector<Table> KrustyKrabInterior::createTables()
{
    std::vector<Table> result;

    // Indoor tables
    result.emplace_back(false);
    result.emplace_back(false);
    result.emplace_back(false);

    result[0].setPosition({-7.6, 0.0, 3.0});
    result[1].setPosition({-4.0, 0.0, 8.2});
    result[2].setPosition({7.0, 0.0, 4.0});

    // Outdoor tables
    result.emplace_back(true);
    result.emplace_back(true);
    result.emplace_back(true);
    result.emplace_back(true);
    result.emplace_back(true);
    result.emplace_back(true);

    result[3].setPosition({-8.0, 0.0, 27.0});
    result[4].setPosition({-16.0, 0.0, 15.0});
    result[5].setPosition({-17.0, 0.0, 25.0});
    result[6].setPosition({17.0, 0.0, 18.0});
    result[7].setPosition({9.0, 0.0, 21.0});
    result[8].setPosition({15.0, 0.0, 27.0});

    for (Table& table : result)
        table.setScale(0.3, 0.3, 0.3);

    return result;
}

std::vector<Chair> KrustyKrabInterior::createChairs()
{
    std::vector<Chair> result(18);

    // Indoor tables
    result[0].setPosition({-9.0, 0.0, 3.0});
    result[1].setPosition({-6.0, 0.0, 3.0});

    result[2].setPosition({-5.0, 0.0, 8.2});
    result[3].setPosition({-3.0, 0.0, 8.2});

    result[4].setPosition({6.0, 0.0, 4.0});
    result[5].setPosition({8.1, 0.0, 4.0});

    // Outdoor table 1: (-8, 27)
    result[6].setPosition({-9.5, 0.0, 27.0});
    result[7].setPosition({-6.5, 0.0, 27.0});

    // Outdoor table 2: (-16, 15)
    result[8].setPosition({-17.5, 0.0, 15.0});
    result[9].setPosition({-14.5, 0.0, 15.0});

    // Outdoor table 3: (-17, 25)
    result[10].setPosition({-18.5, 0.0, 25.0});
    result[11].setPosition({-15.5, 0.0, 25.0});

    // Outdoor table 4: (17, 18)
    result[12].setPosition({15.5, 0.0, 18.0});
    result[13].setPosition({18.5, 0.0, 18.0});

    // Outdoor table 5: (9, 21)
    result[14].setPosition({7.5, 0.0, 21.0});
    result[15].setPosition({10.5, 0.0, 21.0});

    // Outdoor table 6: (15, 27)
    result[16].setPosition({13.5, 0.0, 27.0});
    result[17].setPosition({16.5, 0.0, 27.0});

    for (Chair& chair : result)
        chair.setScale(0.2, 0.2, 0.2);

    return result;
}