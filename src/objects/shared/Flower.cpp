#include "objects/shared/Flower.h"

Flower::Flower(Color color, float strokeThickness, bool big)
    : flowerColor(color),
      strokeThickness(strokeThickness),
      big(big)
{
    calculatePoints();
}

void Flower::update(double deltaTime)
{
    (void)deltaTime;
}

void Flower::calculatePoints()
{
    flowerPoints.clear();
    centerPoints.clear();

    int pointCount = big ? BIG_POINT_COUNT : SMALL_POINT_COUNT;

    // Generate the five-petal outline
    for (int i = 0; i < pointCount; i++)
    {
        double angle = START_ANGLE + TWO_PI * i / pointCount;

        double petal = (
            1 + std::cos(PETAL_COUNT * angle)
        ) / 2;

        double radius = INNER_RADIUS +
            (OUTER_RADIUS - INNER_RADIUS) *
            std::pow(petal, PETAL_POWER);

        double x = radius * std::cos(angle);
        double y = radius * std::sin(angle);

        flowerPoints.push_back({
            x,
            y,
            0
        });
    }

    // Generate the small center circle
    for (int i = 0; i < CENTER_POINT_COUNT; i++)
    {
        double angle = TWO_PI * i / CENTER_POINT_COUNT;

        centerPoints.push_back({
            CENTER_RADIUS * std::cos(angle),
            CENTER_RADIUS * std::sin(angle),
            0
        });
    }
}

void Flower::renderModel()
{
    glPushAttrib(
        GL_ENABLE_BIT |
        GL_LINE_BIT |
        GL_CURRENT_BIT |
        GL_COLOR_BUFFER_BIT
    );

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glEnable(GL_LINE_SMOOTH);

    glColor3f(
        static_cast<float>(flowerColor.r),
        static_cast<float>(flowerColor.g),
        static_cast<float>(flowerColor.b)
    );

    glLineWidth(strokeThickness);

    // Main flower outline
    glBegin(GL_LINE_LOOP);

    for (const Vector3& point : flowerPoints)
    {
        glVertex3d(point.x, point.y, point.z);
    }

    glEnd();

    // Small center circle
    glBegin(GL_LINE_LOOP);

    for (const Vector3& point : centerPoints)
    {
        glVertex3d(point.x, point.y, point.z);
    }

    glEnd();

    glPopAttrib();
}