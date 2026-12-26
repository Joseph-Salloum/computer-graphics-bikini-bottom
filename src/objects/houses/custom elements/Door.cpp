#include "../../../../include/objects/houses/custom elements/Door.h"

Door::Door(double radius, double height)
    : radius(radius),
      height(height),
      innerRadius(radius - 0.5)
{
    if (radius <= 0.5 || height <= radius)
        throw std::invalid_argument("Invalid door dimensions");
    calculateCircles();
}

void Door::update(double deltaTime)
{
}

void Door::calculateCircles()
{
    outerCircle.clear();
    innerCircle.clear();

    outerCircle.reserve(NUM_POINTS);
    innerCircle.reserve(NUM_POINTS);

    double centerY = height - radius;

    for (int i = 0; i < NUM_POINTS; i++)
    {
        double angle = 2.0 * PI * i / NUM_POINTS;

        double cosA = cos(angle);
        double sinA = sin(angle);

        outerCircle.push_back({
            radius * cosA,
            centerY + radius * sinA,
            0
        });

        innerCircle.push_back({
            innerRadius * cosA,
            centerY + innerRadius * sinA,
            0
        });
    }
}

void Door::renderModel()
{
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);

    renderFrame();
    // renderDoor();

    if (textureWasEnabled)
        glEnable(GL_TEXTURE_2D);
}

void Door::renderFrame()
{
    Color frameColor(0.55f, 0.55f, 0.55f);

    const double frontZ = -0.5;
    const double backZ = 0.5;

    // The semicircular frame
    for (int i = 0; i < NUM_POINTS / 2; i++)
    {
        int next = i + 1;

        Vector3 outerFront1 = outerCircle[i];
        Vector3 outerFront2 = outerCircle[next];

        Vector3 innerFront1 = innerCircle[i];
        Vector3 innerFront2 = innerCircle[next];

        outerFront1.z = frontZ;
        outerFront2.z = frontZ;
        innerFront1.z = frontZ;
        innerFront2.z = frontZ;

        Vector3 outerBack1 = outerCircle[i];
        Vector3 outerBack2 = outerCircle[next];

        Vector3 innerBack1 = innerCircle[i];
        Vector3 innerBack2 = innerCircle[next];

        outerBack1.z = backZ;
        outerBack2.z = backZ;
        innerBack1.z = backZ;
        innerBack2.z = backZ;

        // Front surface
    glColor3f(frameColor.r, frameColor.g, frameColor.b);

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

    // Two vertical sides of the frame
    double centerY = height - radius;

    Cuboid leftSide(
        0.5f,
        centerY,
        1.0f,
        {-radius + 0.25, centerY / 2.0, 0}
    );

    Cuboid rightSide(
        0.5f,
        centerY,
        1.0f,
        {radius - 0.25, centerY / 2.0, 0}
    );

    leftSide.draw(frameColor);
    rightSide.draw(frameColor);
}

void Door::renderDoor()
{
    Color doorColor(0.35f, 0.35f, 0.35f);

    double centerY = height - radius;

    const double frontZ = -0.25;
    const double backZ = 0.25;

    Vector3 centerFront = {0, centerY, frontZ};
    Vector3 centerBack = {0, centerY, backZ};

    // The semicircular upper part of the door
    for (int i = 0; i < NUM_POINTS / 2; i++)
    {
        int next = i + 1;

        Vector3 p1Front = innerCircle[i];
        Vector3 p2Front = innerCircle[next];

        Vector3 p1Back = innerCircle[i];
        Vector3 p2Back = innerCircle[next];

        p1Front.z = frontZ;
        p2Front.z = frontZ;

        p1Back.z = backZ;
        p2Back.z = backZ;

        glColor3f(doorColor.r,doorColor.g,doorColor.b);
        // Front semicircle
        Helper::fillFace({
            centerFront,
            p1Front,
            p2Front
        });

        // Back semicircle
        Helper::fillFace({
            centerBack,
            p2Back,
            p1Back
        });

        // Curved side surface
        Helper::fillFace({
            p1Front,
            p1Back,
            p2Back,
            p2Front
        });
    }

    // The rectangular lower part of the door
    Cuboid lowerDoor(
        2.0f * innerRadius,
        centerY,
        0.5f,
        {0, centerY / 2.0, 0}
    );

    lowerDoor.draw(doorColor);
}

bool Door::isInside(const std::vector<Vector3>& face) const
{
    double centerY = height - radius;

    for (const Vector3& point : face)
    {
        // Check the door's depth
        if (point.z < -1 + position.z || point.z > 1 + position.z )
            continue;

        // Check whether the point is inside the lower rectangle
        if (point.y >= 0 + position.y && point.y <= centerY + position.y && std::abs(point.x) <= innerRadius)
        {
            return true;
        }

        // Check whether the point is inside the upper semicircle
        if (point.y > centerY + position.y)
        {
            double dx = point.x;
            double dy = point.y - centerY;

            if (dx * dx + dy * dy <= innerRadius * innerRadius)
                return true;
        }
    }

    return false;
}