#include "objects/driving school/Board.h"

Board::Board(double width, double height)
    : width(width), height(height)
{
    calculatePoints();
}

void Board::loadTextures()
{
}

void Board::renderModel()
{
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);

    renderFrame();

    glColor3fv(BOARD_COLOR);

    std::vector<Vector3> frontFace;
    for (const Vector3& p : innerPoints)
        frontFace.push_back(p.copyWithZ(HALF_DEPTH));
    Helper::fillFace(frontFace);

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}

void Board::renderFrame()
{
    glColor3fv(FRAME_COLOR);

    double d = HALF_DEPTH;

    for (int i = 0; i < 4; i++)
    {
        int next = (i + 1) % 4;

        Vector3 oi0 = outerPoints[i].copyWithZ(d);
        Vector3 oi1 = outerPoints[next].copyWithZ(d);
        Vector3 ii0 = innerPoints[i].copyWithZ(d);
        Vector3 ii1 = innerPoints[next].copyWithZ(d);

        Vector3 ob0 = outerPoints[i].copyWithZ(-d);
        Vector3 ob1 = outerPoints[next].copyWithZ(-d);

        Helper::fillFace({oi0, oi1, ii1, ii0});
        Helper::fillFace({oi0, ob0, ob1, oi1});
        Helper::fillFace({ii0, ii1, ob1, ob0});
    }
}

void Board::calculatePoints()
{
    double half = width / 2.0;

    outerPoints = {
        {-half, 0.0, 0.0},
        {half, 0.0, 0.0},
        {half, height, 0.0},
        {-half, height, 0.0}
    };

    innerPoints = {
        {-half + FRAME_WIDTH, FRAME_WIDTH, 0.0},
        {half - FRAME_WIDTH, FRAME_WIDTH, 0.0},
        {half - FRAME_WIDTH, height - FRAME_WIDTH, 0.0},
        {-half + FRAME_WIDTH, height - FRAME_WIDTH, 0.0}
    };
}
