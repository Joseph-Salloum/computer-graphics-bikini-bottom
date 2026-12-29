#include "objects/shared/Wall.h"

Wall::Wall(double width, double height, double depth,
           const std::vector<Door>& doors, const std::vector<WindowFrame>& windows,
           int xDivide, int yDivide, const Color& color)
    : width(width), height(height), depth(depth),
      doors(doors), windows(windows),
      xDivide(xDivide), yDivide(yDivide), color(color)
{
    calculatePoints();
}

void Wall::renderModel()
{
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);

    renderFaces(mainFaces, 1.0f);
    renderFaces(edgeFaces, EDGE_SHADE);
    for (Door& door : doors)
    door.render();
    for (WindowFrame& w : windows)
    w.render();

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}

void Wall::renderFaces(const std::vector<std::vector<Vector3>>& faces, float shade)
{
    glColor3f(static_cast<float>(color.r) * shade,
              static_cast<float>(color.g) * shade,
              static_cast<float>(color.b) * shade);

    for (const std::vector<Vector3>& face : faces)
        Helper::fillFace(face);
}

bool Wall::isOpening(std::vector<Vector3> points)
{
    for (Door& door : doors)
        if (door.isInside(points))
            return true;

    for (WindowFrame& WindowFrame : windows)
        if (WindowFrame.isInside(points))
            return true;

    return false;
}

void Wall::calculatePoints()
{
    double cellWidth = width / xDivide;
    double cellHeight = height / yDivide;
    double front = depth / 2.0;
    double back = -depth / 2.0;

    std::vector<std::vector<bool>> solid(xDivide, std::vector<bool>(yDivide));

    for (int i = 0; i < xDivide; i++)
    {
        for (int j = 0; j < yDivide; j++)
        {
            double x0 = -width / 2.0 + i * cellWidth;
            double y0 = j * cellHeight;
            double x1 = x0 + cellWidth;
            double y1 = y0 + cellHeight;

            solid[i][j] = !isOpening({
                {x0, y0, 0.0}, {x1, y0, 0.0}, {x1, y1, 0.0}, {x0, y1, 0.0},
                {(x0 + x1) / 2.0, (y0 + y1) / 2.0, 0.0}
            });
        }
    }

    for (int i = 0; i < xDivide; i++)
    {
        for (int j = 0; j < yDivide; j++)
        {
            if (!solid[i][j])
                continue;

            double x0 = -width / 2.0 + i * cellWidth;
            double y0 = j * cellHeight;
            double x1 = x0 + cellWidth;
            double y1 = y0 + cellHeight;

            mainFaces.push_back({{x0, y0, front}, {x1, y0, front}, {x1, y1, front}, {x0, y1, front}});
            mainFaces.push_back({{x1, y0, back}, {x0, y0, back}, {x0, y1, back}, {x1, y1, back}});

            if (i == 0 || !solid[i - 1][j])
                edgeFaces.push_back({{x0, y0, back}, {x0, y0, front}, {x0, y1, front}, {x0, y1, back}});

            if (i == xDivide - 1 || !solid[i + 1][j])
                edgeFaces.push_back({{x1, y0, front}, {x1, y0, back}, {x1, y1, back}, {x1, y1, front}});

            if (j == yDivide - 1 || !solid[i][j + 1])
                edgeFaces.push_back({{x0, y1, front}, {x1, y1, front}, {x1, y1, back}, {x0, y1, back}});

            if (j > 0 && !solid[i][j - 1])
                edgeFaces.push_back({{x0, y0, back}, {x1, y0, back}, {x1, y0, front}, {x0, y0, front}});
        }
    }
}