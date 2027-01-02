#include "../../../../include/objects/krusty krab/custom elements/Chair.h"

Chair::Chair()
    : chairTexture(0)
{
    calculatePoints();
    addTag("movable");
}

void Chair::update(double deltaTime)
{
}

void Chair::loadTextures()
{
    chairTexture = LoadTexture("assets/textures/kk/kk chair.png");
}

void Chair::passTextures(unsigned int texture){
    chairTexture = texture;
}

void Chair::renderModel()
{
    std::vector<Vector3> bottomSmall;
    std::vector<Vector3> firstBig;
    std::vector<Vector3> secondBig;
    std::vector<Vector3> topSmall;

    for (const Vector3& point : smallCircle)
    {
        bottomSmall.push_back(point.copyWithY(0.0));
        topSmall.push_back(point.copyWithY(HEIGHT));
    }

    for (const Vector3& point : bigCircle)
    {
        firstBig.push_back(point.copyWithY(HEIGHT / 3.0));
        secondBig.push_back(point.copyWithY(2.0 * HEIGHT / 3.0));
    }

    renderCylinder(bottomSmall, firstBig, 0.0, HEIGHT / 3.0);
    renderCylinder(firstBig, secondBig, HEIGHT / 3.0, 2.0 * HEIGHT / 3.0);
    renderCylinder(secondBig, topSmall, 2.0 * HEIGHT / 3.0, HEIGHT);
}

void Chair::calculatePoints()
{
    smallCircle.clear();
    bigCircle.clear();

    for (int i = 0; i < POINTS; i++)
    {
        double angle = 2.0 * PI * i / POINTS;

        smallCircle.push_back({
            SMALL_RADIUS * std::cos(angle),
            0.0,
            SMALL_RADIUS * std::sin(angle)
        });

        bigCircle.push_back({
            BIG_RADIUS * std::cos(angle),
            0.0,
            BIG_RADIUS * std::sin(angle)
        });
    }
}

void Chair::renderCylinder(
    const std::vector<Vector3>& bottomCircle,
    const std::vector<Vector3>& topCircle,
    double bottomY,
    double topY
)
{
    for (int i = 0; i < POINTS; i++)
    {
        int next = (i + 1) % POINTS;

        double uA = static_cast<double>(i) / POINTS;
        double uB = static_cast<double>(i + 1) / POINTS;

        Helper::fillFace(
            {
                bottomCircle[i],
                bottomCircle[next],
                topCircle[next],
                topCircle[i]
            },
            {
                {static_cast<float>(uA), static_cast<float>(bottomY / Y_EXTEND)},
                {static_cast<float>(uB), static_cast<float>(bottomY / Y_EXTEND)},
                {static_cast<float>(uB), static_cast<float>(topY / Y_EXTEND)},
                {static_cast<float>(uA), static_cast<float>(topY / Y_EXTEND)}
            },
            chairTexture
        );
    }
}