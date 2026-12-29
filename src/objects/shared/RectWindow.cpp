#include "objects/shared/WindowFrame.h"

RectWindow::RectWindow(double width, double height, bool glass)
    : width(width), height(height), glass(glass)
{
    calculatePoints();
}

void RectWindow::renderModel()
{
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);

    renderFrame();

    if(glass)
        renderGlass();
    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}

void RectWindow::renderFrame()
{
    glColor3fv(FRAME_COLOR);

    for (int i = 0; i < CORNERS; i++)
    {
        int next = (i + 1) % CORNERS;

        Vector3 outerFront1 = outerPoints[i].copyWithZ(HALF_DEPTH);
        Vector3 outerFront2 = outerPoints[next].copyWithZ(HALF_DEPTH);
        Vector3 innerFront1 = innerPoints[i].copyWithZ(HALF_DEPTH);
        Vector3 innerFront2 = innerPoints[next].copyWithZ(HALF_DEPTH);

        Vector3 outerBack1 = outerPoints[i].copyWithZ(-HALF_DEPTH);
        Vector3 outerBack2 = outerPoints[next].copyWithZ(-HALF_DEPTH);
        Vector3 innerBack1 = innerPoints[i].copyWithZ(-HALF_DEPTH);
        Vector3 innerBack2 = innerPoints[next].copyWithZ(-HALF_DEPTH);

        Helper::fillFace({outerFront1, outerFront2, innerFront2, innerFront1});
        Helper::fillFace({outerBack1, innerBack1, innerBack2, outerBack2});
        Helper::fillFace({outerFront1, outerBack1, outerBack2, outerFront2});
        Helper::fillFace({innerFront1, innerFront2, innerBack2, innerBack1});
    }
}
void RectWindow::renderGlass()
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(0.55f, 0.8f, 0.9f, 0.35f);

    GLboolean depthMask;
    glGetBooleanv(GL_DEPTH_WRITEMASK, &depthMask);
    glDepthMask(GL_FALSE);

    Helper::fillFace(innerPoints);

    glDepthMask(depthMask);
    glDisable(GL_BLEND);
}

bool RectWindow::isInside(const std::vector<Vector3>& points) const
{
    double left = position.x - (width-2*FRAME_WIDTH) / 2.0;
    double right = position.x + (width-2*FRAME_WIDTH) / 2.0;
    double bottom = position.y + FRAME_WIDTH;
    double top = position.y + height -FRAME_WIDTH;

    for (const Vector3& point : points)
        if (point.x > left && point.x < right && point.y > bottom && point.y < top)
            return true;

    return false;
}

void RectWindow::calculatePoints()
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