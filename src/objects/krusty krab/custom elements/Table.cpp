#include "../../../../include/objects/krusty krab/custom elements/Table.h"

Table::Table()
{
    calculatePoints();
}

void Table::update(double deltaTime)
{
    (void)deltaTime;
}

void Table::loadTextures()
{
    woodTexture = LoadTexture("assets/textures/wood 3.jpg");
}

void Table::renderModel()
{

    glPushMatrix();
    glTranslated(0,LEG_HEIGHT,0);
    renderTop();
    renderSides();
    renderLeg();
    glPopMatrix();
}

void Table::calculatePoints()
{
    topPoints.clear();
    bottomPoints.clear();

    topPoints.push_back({0, HEIGHT, 0});
    for (int angle = 0; angle <= 360; angle += ANGLE_STEP)
    {
        double radians = angle * PI / 180.0;

        bool isSpike = (angle % 60 == 0)||((angle - ANGLE_STEP) % 60 == 0);

        double currentRadius = RADIUS + (isSpike ? SPIKE_EXTRA : 0.0);

        double x = currentRadius * std::cos(radians);
        double z = currentRadius * std::sin(radians);

        topPoints.push_back({x, HEIGHT, z});
        bottomPoints.push_back({x, 0.0, z});
    }
}

void Table::renderTop()
{
    std::vector<std::pair<float, float>> textureCoords;

    for (const Vector3& point : topPoints)
    {
        textureCoords.push_back({
            static_cast<float>((point.x + X_EXTEND) / (2.0 * X_EXTEND)),
            static_cast<float>((point.z + X_EXTEND) / (2.0 * X_EXTEND))
        });
    }

    Helper::fillFace(topPoints, textureCoords, woodTexture);
}

void Table::renderSides()
{
    for (int i = 0; i < static_cast<int>(topPoints.size()); i++)
    {
        int next = (i + 1) % topPoints.size();

        const Vector3& topA = topPoints[i];
        const Vector3& topB = topPoints[next];
        const Vector3& bottomA = bottomPoints[i];
        const Vector3& bottomB = bottomPoints[next];

        double distanceA = std::sqrt(
            topA.x * topA.x + topA.z * topA.z
        );

        double distanceB = std::sqrt(
            topB.x * topB.x + topB.z * topB.z
        );

        double uA = static_cast<double>(i) / topPoints.size();
        double uB = static_cast<double>(i + 1) / topPoints.size();

        (void)distanceA;
        (void)distanceB;

        Helper::fillFace(
            {bottomA, bottomB, topB, topA},
            {
                {static_cast<float>(uA), 0.0f},
                {static_cast<float>(uB), 0.0f},
                {static_cast<float>(uB), static_cast<float>(HEIGHT / Y_EXTEND)},
                {static_cast<float>(uA), static_cast<float>(HEIGHT / Y_EXTEND)}
            },
            woodTexture
        );
    }
}

void Table::renderLeg()
{
    double half = 0.3;

    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);

    glDisable(GL_TEXTURE_2D);
    glColor3f(0.3f, 0.3f, 0.35f);

    Vector3 bottomLeftFront  = {-half, 0.0, half};
    Vector3 bottomRightFront = {half, 0.0, half};
    Vector3 bottomLeftBack   = {-half, 0.0, -half};
    Vector3 bottomRightBack  = {half, 0.0, -half};

    Vector3 topLeftFront  = {-half, -LEG_HEIGHT, half};
    Vector3 topRightFront = {half, -LEG_HEIGHT, half};
    Vector3 topLeftBack   = {-half, -LEG_HEIGHT, -half};
    Vector3 topRightBack  = {half, -LEG_HEIGHT, -half};

    Helper::fillFace({
        bottomLeftFront,
        bottomRightFront,
        topRightFront,
        topLeftFront
    });

    Helper::fillFace({
        bottomRightBack,
        bottomLeftBack,
        topLeftBack,
        topRightBack
    });

    Helper::fillFace({
        bottomLeftBack,
        bottomLeftFront,
        topLeftFront,
        topLeftBack
    });

    Helper::fillFace({
        bottomRightFront,
        bottomRightBack,
        topRightBack,
        topRightFront
    });

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}