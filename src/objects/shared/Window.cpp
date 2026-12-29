#include "objects/shared/Window.h"

RoundGlassWindow::RoundGlassWindow(double radius)
    : radius(radius),
      innerRadius(radius - 0.5)
{
    if (radius <= 0.5)
        throw std::invalid_argument("Invalid window radius");

    calculateCircles();
}

void RoundGlassWindow::update(double deltaTime)
{
    (void)deltaTime;
}

void RoundGlassWindow::calculateCircles()
{
    outerCircle.clear();
    innerCircle.clear();

    outerCircle.reserve(NUM_POINTS);
    innerCircle.reserve(NUM_POINTS);

    for (int i = 0; i < NUM_POINTS; i++)
    {
        double angle = 2.0 * PI * i / NUM_POINTS;

        double cosA = cos(angle);
        double sinA = sin(angle);

        outerCircle.push_back({
            radius * cosA,
            radius * sinA,
            0
        });

        innerCircle.push_back({
            innerRadius * cosA,
            innerRadius * sinA,
            0
        });
    }
}

void RoundGlassWindow::renderModel()
{
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);
    GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);

    glDisable(GL_TEXTURE_2D);

    renderFrame();
    renderWindow();

    if (textureWasEnabled)
        glEnable(GL_TEXTURE_2D);

    if (!blendWasEnabled)
        glDisable(GL_BLEND);
}

void RoundGlassWindow::renderFrame()
{
    Color frameColor(0.55f, 0.55f, 0.55f);

    const double frontZ = -0.5;
    const double backZ = 0.5;

    glColor3f(frameColor.r, frameColor.g, frameColor.b);

    for (int i = 0; i < NUM_POINTS; i++)
    {
        int next = (i + 1) % NUM_POINTS;

        Vector3 outerFront1 = outerCircle[i];
        Vector3 outerFront2 = outerCircle[next];

        Vector3 innerFront1 = innerCircle[i];
        Vector3 innerFront2 = innerCircle[next];

        Vector3 outerBack1 = outerCircle[i];
        Vector3 outerBack2 = outerCircle[next];

        Vector3 innerBack1 = innerCircle[i];
        Vector3 innerBack2 = innerCircle[next];

        outerFront1.z = frontZ;
        outerFront2.z = frontZ;
        innerFront1.z = frontZ;
        innerFront2.z = frontZ;

        outerBack1.z = backZ;
        outerBack2.z = backZ;
        innerBack1.z = backZ;
        innerBack2.z = backZ;

        // Front surface
        Helper::fillFace({
            outerFront1,
            outerFront2,
            innerFront2,
            innerFront1
        });

        // Back surface
        Helper::fillFace({
            outerBack1,
            innerBack1,
            innerBack2,
            outerBack2
        });

        // Outer curved surface
        Helper::fillFace({
            outerFront1,
            outerBack1,
            outerBack2,
            outerFront2
        });

        // Inner curved surface
        Helper::fillFace({
            innerFront1,
            innerFront2,
            innerBack2,
            innerBack1
        });
    }
}

void RoundGlassWindow::renderWindow()
{
    const double frontZ = -0.25;
    const double backZ = 0.25;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Glass color with transparency
    glColor4f(0.55f, 0.8f, 0.9f, 0.35f);

    // Prevent the glass from writing to the depth buffer
    GLboolean depthMask;
    glGetBooleanv(GL_DEPTH_WRITEMASK, &depthMask);
    glDepthMask(GL_FALSE);

    for (int i = 0; i < NUM_POINTS; i++)
    {
        int next = (i + 1) % NUM_POINTS;

        Vector3 p1Front = innerCircle[i];
        Vector3 p2Front = innerCircle[next];

        Vector3 p1Back = innerCircle[i];
        Vector3 p2Back = innerCircle[next];

        p1Front.z = frontZ;
        p2Front.z = frontZ;

        p1Back.z = backZ;
        p2Back.z = backZ;

        // Front glass surface
        Helper::fillFace({
            {0, 0, frontZ},
            p1Front,
            p2Front
        });

        // Back glass surface
        Helper::fillFace({
            {0, 0, backZ},
            p2Back,
            p1Back
        });

        // Glass thickness
        Helper::fillFace({
            p1Front,
            p1Back,
            p2Back,
            p2Front
        });
    }

    glDepthMask(depthMask);
    glDisable(GL_BLEND);
}

bool RoundGlassWindow::isInside(const std::vector<Vector3>& face) const
{
    double radians = rotation.y * PI / 180.0;

    double cosA = cos(radians);
    double sinA = sin(radians);

    for (const Vector3& point : face)
    {
        // Convert world position to window-relative position
        double dx = point.x - position.x;
        double dy = point.y - position.y;
        double dz = point.z - position.z;

        // Apply the inverse Y rotation
        double localX = cosA * dx - sinA * dz;
        double localY = dy;
        double localZ = sinA * dx + cosA * dz;

        // Check the glass depth
        if (localZ < -2 || localZ > 2)
            continue;

        // Check whether the point is inside the circular glass
        if (localX * localX + localY * localY <=
            (innerRadius) * (innerRadius))
        {
            return true;
        }
    }

    return false;
}