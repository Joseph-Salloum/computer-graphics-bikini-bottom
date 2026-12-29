#include "objects/driving school/BoatingSchoolBuilding.h"

BoatingSchoolBuilding::BoatingSchoolBuilding()
{
    createWalls();
    calculatePoints();
}

void BoatingSchoolBuilding::loadTextures()
{
}

void BoatingSchoolBuilding::renderModel()
{
    for (Wall& wall : walls)
        wall.render();

    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);

    renderFaces(baseFaces, BASE_COLOR);
    renderFaces(roofFaces, ROOF_COLOR);
    renderFaces(gableFaces, WALL_COLOR);

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}

void BoatingSchoolBuilding::renderFaces(const std::vector<std::vector<Vector3>>& faces, const float* color)
{
    glColor3fv(color);

    for (const std::vector<Vector3>& face : faces)
        Helper::fillFace(face);
}

void BoatingSchoolBuilding::createWalls()
{
    double hw = WIDTH / 2.0 - WALL_THICKNESS/2;
    double hd = DEPTH / 2.0 ;
    double sideWidth = DEPTH -   WALL_THICKNESS;

    Door door(DOOR_RADIUS, DOOR_HEIGHT);
    door.setPosition({0.0, 0.0, 0.0});

    walls.reserve(4);

    addWall(sideWidth, {hw, BASE_HEIGHT, 0.0}, 90.0, {}, {});
    addWall(WIDTH, {0.0, BASE_HEIGHT, -hd}, 180.0, {}, {createWindows({FRONT_WINDOW_X})});
    addWall(sideWidth, {-hw, BASE_HEIGHT, 0.0}, -90.0, {}, createWindows({0.0}));
    addWall(WIDTH, {0.0, BASE_HEIGHT, hd}, 0.0, {door}, createWindows({-FRONT_WINDOW_X, FRONT_WINDOW_X}));
}

void BoatingSchoolBuilding::addWall(double width, const Vector3& position, double angle,
                                    const std::vector<Door>& doors,
                                    const std::vector<RectWindow>& windows)
{
    double height = WALL_HEIGHT - BASE_HEIGHT;

    walls.push_back(Wall(width, height, WALL_THICKNESS, doors, windows,
                       static_cast<int>(std::lround(width / CELL_SIZE)),
                       static_cast<int>(std::lround(height / CELL_SIZE)),
                       Color(WALL_COLOR[0], WALL_COLOR[1], WALL_COLOR[2])));

    walls.back().setPosition(position);
    walls.back().setRotation(0.0, angle, 0.0);
}

std::vector<RectWindow> BoatingSchoolBuilding::createWindows(const std::vector<double>& positions)
{
    std::vector<RectWindow> windows;

    for (double x : positions)
    {
        RectWindow window(WINDOW_WIDTH, WINDOW_HEIGHT,true);
        window.setPosition({x, WINDOW_Y, 0.0});
        windows.push_back(window);
    }

    return windows;
}

void BoatingSchoolBuilding::calculatePoints()
{
    double hw = WIDTH / 2.0;
    double hd = DEPTH / 2.0;

    double bx = hw + BASE_MARGIN;
    double bz = hd + BASE_MARGIN;
    double by = BASE_HEIGHT;

    baseFaces = {
        {{-bx, by, bz}, {bx, by, bz}, {bx, by, -bz}, {-bx, by, -bz}},
        {{-bx, 0.0, bz}, {bx, 0.0, bz}, {bx, by, bz}, {-bx, by, bz}},
        {{bx, 0.0, -bz}, {-bx, 0.0, -bz}, {-bx, by, -bz}, {bx, by, -bz}},
        {{-bx, 0.0, -bz}, {-bx, 0.0, bz}, {-bx, by, bz}, {-bx, by, -bz}},
        {{bx, 0.0, bz}, {bx, 0.0, -bz}, {bx, by, -bz}, {bx, by, bz}}
    };

    double eaveX = hw + OVERHANG;
    double eaveZ = hd + OVERHANG;
    double ridgeX = hw + RIDGE_OVERHANG;
    double ridgeY = WALL_HEIGHT + ROOF_HEIGHT;

    roofFaces = {
        {{-eaveX, WALL_HEIGHT, eaveZ}, {eaveX, WALL_HEIGHT, eaveZ}, {ridgeX, ridgeY, 0.0}, {-ridgeX, ridgeY, 0.0}},
        {{eaveX, WALL_HEIGHT, -eaveZ}, {-eaveX, WALL_HEIGHT, -eaveZ}, {-ridgeX, ridgeY, 0.0}, {ridgeX, ridgeY, 0.0}}
    };

    gableFaces = {
        {{-hw, WALL_HEIGHT, -hd}, {-hw, WALL_HEIGHT, hd}, {-hw, ridgeY, 0.0}},
        {{hw, WALL_HEIGHT, hd}, {hw, WALL_HEIGHT, -hd}, {hw, ridgeY, 0.0}}
    };
}