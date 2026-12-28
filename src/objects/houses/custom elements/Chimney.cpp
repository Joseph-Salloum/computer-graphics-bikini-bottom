#include "../../../../include/objects/houses/custom elements/Chimney.h"

Chimney::Chimney(
    double radius1,
    double radius2,
    double radius3,
    double radius4)
    : radiuses{radius1, radius2, radius3, radius4}
{
    calculateCircles();
}

void Chimney::update(double deltaTime)
{
    (void)deltaTime;
}

void Chimney::loadTextures()
{
    chimneyTexture = LoadTexture("assets/textures/glass.jpg");
}

void Chimney::createCircle(
    const Vector3 &center,
    double radius,
    const Vector3 &axis1,
    const Vector3 &axis2)
{
    std::vector<Vector3> circle;
    circle.reserve(NUM_POINTS);

    for (int i = 0; i < NUM_POINTS; i++)
    {
        double angle = 2.0 * PI * i / NUM_POINTS;

        double c = std::cos(angle) * radius;
        double s = std::sin(angle) * radius;

        circle.push_back({center.x + c * axis1.x + s * axis2.x,
                          center.y + c * axis1.y + s * axis2.y,
                          center.z + c * axis1.z + s * axis2.z});
    }

    circles.push_back(circle);
}

void Chimney::calculateCircles()
{
    circles.clear();
    circles.reserve(4);

    if (radiuses[0] != 0 || radiuses[1] != 0)
        createCircle(
            {0, 0, 0},
            radiuses[0],
            {0, 1, 0},
            {0, 0, 1});

    if (radiuses[0] != 0 || radiuses[1] != 0)
        createCircle(
            {2, 0, 0},
            radiuses[1],
            {0, 1, 0},
            {0, 0, 1});

    if (radiuses[0] != 0 || radiuses[1] != 0)
    {
        double invSqrt2 = 1.0 / std::sqrt(2.0);
        createCircle(
            {4, 0, 0},
            radiuses[2],
            {invSqrt2, invSqrt2, 0},
            {0, 0, 1});
    }
    else
    {
        createCircle(
            {4, 0, 0},
            radiuses[2],
            {1, 0, 0},
            {0, 0, 1});
    }

    createCircle(
        {4, 3, 0},
        radiuses[3],
        {1, 0, 0},
        {0, 0, 1});
}

void Chimney::renderModel()
{
    if (circles.size() == 4)
        for (int ring = 0; ring < 3; ring++)
        {
            const auto &currentCircle = circles[ring];
            const auto &nextCircle = circles[ring + 1];

            for (int i = 0; i < NUM_POINTS; i++)
            {
                int next = (i + 1) % NUM_POINTS;

                float u1 = static_cast<float>(i) / NUM_POINTS;
                float u2 = static_cast<float>(i + 1) / NUM_POINTS;

                std::vector<Vector3> face = {
                    currentCircle[i],
                    currentCircle[next],
                    nextCircle[next],
                    nextCircle[i]};

                std::vector<std::pair<float, float>> textureCoords = {
                    {u1, 0},
                    {u2, 0},
                    {u2, 1},
                    {u1, 1}};

                Helper::fillFace(
                    face,
                    textureCoords,
                    chimneyTexture);
            }
        }
    else
    {
        const auto &currentCircle = circles[0];
        const auto &nextCircle = circles[1];

        for (int i = 0; i < NUM_POINTS; i++)
        {
            int next = (i + 1) % NUM_POINTS;

            float u1 = static_cast<float>(i) / NUM_POINTS;
            float u2 = static_cast<float>(i + 1) / NUM_POINTS;

            std::vector<Vector3> face = {
                currentCircle[i],
                currentCircle[next],
                nextCircle[next],
                nextCircle[i]};

            std::vector<std::pair<float, float>> textureCoords = {
                {u1, 0},
                {u2, 0},
                {u2, 1},
                {u1, 1}};

            Helper::fillFace(
                face,
                textureCoords,
                chimneyTexture);
        }
    }
}