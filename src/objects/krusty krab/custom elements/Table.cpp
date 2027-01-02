#include "../../../../include/objects/krusty krab/custom elements/Table.h"

Table::Table(bool withUmbrella)
    : withUmbrella(withUmbrella),
      woodTexture(0),
      umbrellaTexture(0),
      foot(FOOT_RADIUS, FOOT_HEIGHT, 24)
{
    foot.setPosition(0.0, -LEG_HEIGHT, 0.0);
    calculatePoints();
}

void Table::loadTextures()
{
    woodTexture = LoadTexture("assets/textures/kk/kk table.jpeg");

    foot.passtexture(woodTexture, woodTexture);

    if (withUmbrella)
        umbrellaTexture = LoadTexture("assets/textures/kk/umbrella.jpeg");
}

void Table::passTextures(unsigned int texture){
    woodTexture = texture;
}

void Table::passTextures(unsigned int texture1,unsigned int texture2){
    woodTexture = texture1;
    umbrellaTexture = texture2;
}

void Table::update(double deltaTime)
{
}


void Table::renderModel()
{
    glPushMatrix();

    glTranslated(0, LEG_HEIGHT, 0);

    renderTop();
    renderSides();
    renderLeg();
    renderFoot();

    if (withUmbrella)
        renderUmbrella();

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
    umbrellaOuterPoints.clear();
umbrellaMiddlePoints.clear();
umbrellaInnerPoints.clear();

for (int i = 0; i < UMBRELLA_SEGMENTS; i++)
{
    double angle = 2.0 * PI * i / UMBRELLA_SEGMENTS;

    double x = std::cos(angle);
    double z = std::sin(angle);

    double scallop = 0.12 * std::cos(angle * 8.0);

    umbrellaInnerPoints.push_back({
        UMBRELLA_INNER_RADIUS * x,
        HEIGHT + UMBRELLA_HEIGHT - 0.25,
        UMBRELLA_INNER_RADIUS * z
    });

    umbrellaMiddlePoints.push_back({
        UMBRELLA_MID_RADIUS * x,
        HEIGHT + UMBRELLA_HEIGHT - 1.2,
        UMBRELLA_MID_RADIUS * z
    });

    umbrellaOuterPoints.push_back({
        UMBRELLA_RADIUS * x,
        HEIGHT + UMBRELLA_HEIGHT - 2.5 + scallop,
        UMBRELLA_RADIUS * z
    });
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
    // bottomPoints contains the perimeter points only.
    // The final point duplicates the first point (360 degrees).
    for (size_t i = 0; i < bottomPoints.size() - 1; i++)
    {
        size_t next = i + 1;

        const Vector3& topA = topPoints[i + 1];
        const Vector3& topB = topPoints[next + 1];

        const Vector3& bottomA = bottomPoints[i];
        const Vector3& bottomB = bottomPoints[next];

        double uA = static_cast<double>(i) / (bottomPoints.size() - 1);
        double uB = static_cast<double>(next) / (bottomPoints.size() - 1);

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

void Table::renderFoot()
{
    foot.render();
}

void Table::renderUmbrella()
{
    renderUmbrellaPole();
    renderUmbrellaCanopy();
}
void Table::renderUmbrellaPole()
{
    double half = 0.12;
    double bottomY = HEIGHT;
    double topY = HEIGHT + UMBRELLA_HEIGHT;

    Vector3 blf = {-half, bottomY, half};
    Vector3 brf = {half, bottomY, half};
    Vector3 blb = {-half, bottomY, -half};
    Vector3 brb = {half, bottomY, -half};

    Vector3 tlf = {-half, topY, half};
    Vector3 trf = {half, topY, half};
    Vector3 tlb = {-half, topY, -half};
    Vector3 trb = {half, topY, -half};

    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);

    glDisable(GL_TEXTURE_2D);
    glColor3f(0.45f, 0.25f, 0.12f);

    Helper::fillFace({blf, brf, trf, tlf});
    Helper::fillFace({brb, blb, tlb, trb});
    Helper::fillFace({blb, blf, tlf, tlb});
    Helper::fillFace({brf, brb, trb, trf});

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}
void Table::renderUmbrellaCanopy()
{
    double apexY = HEIGHT + UMBRELLA_HEIGHT;

    Vector3 apex = {0.0, apexY, 0.0};

    auto getUV = [](const Vector3& point) {
        return std::pair<float, float>{
            static_cast<float>(
                (point.x + UMBRELLA_RADIUS) / (2.0 * UMBRELLA_RADIUS)
            ),
            static_cast<float>(
                (point.z + UMBRELLA_RADIUS) / (2.0 * UMBRELLA_RADIUS)
            )
        };
    };

    for (int i = 0; i < UMBRELLA_SEGMENTS; i++)
    {
        int next = (i + 1) % UMBRELLA_SEGMENTS;

        const Vector3& innerA = umbrellaInnerPoints[i];
        const Vector3& innerB = umbrellaInnerPoints[next];

        const Vector3& middleA = umbrellaMiddlePoints[i];
        const Vector3& middleB = umbrellaMiddlePoints[next];

        const Vector3& outerA = umbrellaOuterPoints[i];
        const Vector3& outerB = umbrellaOuterPoints[next];

        Helper::fillFace(
            {apex, innerA, innerB},
            {getUV(apex), getUV(innerA), getUV(innerB)},
            umbrellaTexture
        );

        Helper::fillFace(
            {innerA, middleA, middleB, innerB},
            {
                getUV(innerA),
                getUV(middleA),
                getUV(middleB),
                getUV(innerB)
            },
            umbrellaTexture
        );

        Helper::fillFace(
            {middleA, outerA, outerB, middleB},
            {
                getUV(middleA),
                getUV(outerA),
                getUV(outerB),
                getUV(middleB)
            },
            umbrellaTexture
        );
    }
}