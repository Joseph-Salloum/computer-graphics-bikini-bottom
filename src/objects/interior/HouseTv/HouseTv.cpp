#include "objects/interior/HouseTv/HouseTv.h"

HouseTv::HouseTv()
{
    calculateBodyPoints();
    calculateStandPoints();
}

void HouseTv::update(double deltaTime)
{
    (void)deltaTime;
}

void HouseTv::loadTextures()
{
    tvTexture = LoadTexture("assets/textures/wood 1.png");
}

void HouseTv::renderModel()
{
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT | GL_TEXTURE_BIT);

    glDisable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);

    renderStand();
    renderNeck();
    renderBody();
    renderSideExtensions();
    renderScreen();
    renderButtons();
    renderAntennas();

    glColor3f(1.0f, 1.0f, 1.0f);

    glPopAttrib();
}

void HouseTv::calculateBodyPoints()
{
    double halfWidth = BODY_WIDTH / 2.0;

    bodyPoints = {
        {-halfWidth * 0.65, BODY_BOTTOM, 0.0},
        {-halfWidth * 0.88, BODY_BOTTOM + 0.20, 0.0},
        {-halfWidth, BODY_BOTTOM + 0.65, 0.0},
        {-halfWidth, BODY_BOTTOM + BODY_HEIGHT - 0.65, 0.0},
        {-halfWidth * 0.85, BODY_BOTTOM + BODY_HEIGHT - 0.20, 0.0},
        {-halfWidth * 0.60, BODY_BOTTOM + BODY_HEIGHT, 0.0},
        {halfWidth * 0.60, BODY_BOTTOM + BODY_HEIGHT, 0.0},
        {halfWidth * 0.85, BODY_BOTTOM + BODY_HEIGHT - 0.20, 0.0},
        {halfWidth, BODY_BOTTOM + BODY_HEIGHT - 0.65, 0.0},
        {halfWidth, BODY_BOTTOM + 0.65, 0.0},
        {halfWidth * 0.88, BODY_BOTTOM + 0.20, 0.0},
        {halfWidth * 0.65, BODY_BOTTOM, 0.0}
    };

    // Rounded outer screen frame and inner screen.
    double outerHalfW = SCREEN_WIDTH / 2.0;
    double outerHalfH = SCREEN_HEIGHT / 2.0;

    double innerHalfW = outerHalfW - 0.18;
    double innerHalfH = outerHalfH - 0.18;

    double outerRadius = SCREEN_CORNER_RADIUS;
    double innerRadius = SCREEN_CORNER_RADIUS * 0.75;

    auto calculateRoundedRectangle = [&](double halfW, double halfH, double radius)
    {
        std::vector<Vector3> points;

        const double centers[4][2] = {
            {halfW - radius, SCREEN_CENTER_Y + halfH - radius},
            {-halfW + radius, SCREEN_CENTER_Y + halfH - radius},
            {-halfW + radius, SCREEN_CENTER_Y - halfH + radius},
            {halfW - radius, SCREEN_CENTER_Y - halfH + radius}
        };

        const double startAngles[4] = {0.0, 90.0, 180.0, 270.0};

        for (int corner = 0; corner < 4; ++corner)
        {
            for (int i = 0; i < 3; ++i)
            {
                double angle = (startAngles[corner] + i * 45.0) * PI / 180.0;

                points.push_back({
                    centers[corner][0] + radius * std::cos(angle),
                    centers[corner][1] + radius * std::sin(angle),
                    BODY_FRONT_Z + SCREEN_FRAME_DEPTH
                });
            }
        }

        return points;
    };

    screenOuterPoints = calculateRoundedRectangle(
        outerHalfW,
        outerHalfH,
        outerRadius
    );

    screenInnerPoints = calculateRoundedRectangle(
        innerHalfW,
        innerHalfH,
        innerRadius
    );

    screenTextureCoords.clear();

    for (const Vector3& point : screenInnerPoints)
    {
        screenTextureCoords.push_back({
            static_cast<float>((point.x + innerHalfW) / (innerHalfW * 2.0)),
            static_cast<float>(1.0 - (point.y - (SCREEN_CENTER_Y - innerHalfH)) / (innerHalfH * 2.0))
        });
    }
}

void HouseTv::calculateStandPoints()
{
    double bottomHalf = STAND_BOTTOM_WIDTH / 2.0;
    double topHalf = STAND_TOP_WIDTH / 2.0;

    standPoints = {
        {-bottomHalf, STAND_BOTTOM_Y, 0.0},
        {bottomHalf, STAND_BOTTOM_Y, 0.0},
        {topHalf, STAND_TOP_Y, 0.0},
        {-topHalf, STAND_TOP_Y, 0.0}
    };
}

void HouseTv::renderBody()
{
    std::vector<Vector3> front;
    std::vector<Vector3> back;

    for (const Vector3& point : bodyPoints)
    {
        front.push_back({point.x, point.y, BODY_FRONT_Z});
        back.push_back({point.x, point.y, BODY_BACK_Z});
    }

    glColor3f(BODY_R, BODY_G, BODY_B);

    Helper::fillFace(front);
    Helper::fillFace(back);

    for (size_t i = 0; i < bodyPoints.size(); ++i)
    {
        size_t next = (i + 1) % bodyPoints.size();

        Helper::fillFace({
            front[i],
            front[next],
            back[next],
            back[i]
        });
    }

    glColor3f(1.0f, 1.0f, 1.0f);
}

void HouseTv::renderScreen()
{
    double frameZ = BODY_FRONT_Z + SCREEN_FRAME_DEPTH;
    double screenZ = frameZ + 0.035;

    glColor3f(SCREEN_R,SCREEN_G,SCREEN_B);

    for (size_t i = 0; i < screenOuterPoints.size(); ++i)
    {
        size_t next = (i + 1) % screenOuterPoints.size();

        Vector3 a = screenOuterPoints[i];
        Vector3 b = screenOuterPoints[next];

        a.z = frameZ;
        b.z = frameZ;

        Vector3 c = screenInnerPoints[next];
        Vector3 d = screenInnerPoints[i];

        c.z = screenZ;
        d.z = screenZ;

        Helper::fillFace({a, b, c, d});
    }

    // Screen surface
    std::vector<Vector3> screen = screenInnerPoints;

    for (Vector3& point : screen)
        point.z = screenZ;

    if (tvTexture != 0)
    {
        Helper::fillFace(screen, screenTextureCoords, tvTexture);
    }
    else
    {
        glColor3f(SCREEN_R, SCREEN_G, SCREEN_B);
        Helper::fillFace(screen);
    }

    glColor3f(1.0f, 1.0f, 1.0f);
}

void HouseTv::renderStand()
{
    std::vector<Vector3> front;
    std::vector<Vector3> back;

    for (const Vector3& point : standPoints)
    {
        front.push_back({point.x, point.y, STAND_FRONT_Z});
        back.push_back({point.x, point.y, STAND_BACK_Z});
    }

    glColor3f(FRAME_R,FRAME_G,FRAME_B);

    Helper::fillFace(front);
    Helper::fillFace(back);

    for (size_t i = 0; i < standPoints.size(); ++i)
    {
        size_t next = (i + 1) % standPoints.size();

        Helper::fillFace({
            front[i],
            front[next],
            back[next],
            back[i]
        });
    }

    glColor3f(1.0f, 1.0f, 1.0f);
}

void HouseTv::renderNeck()
{
    drawBox(
        {-NECK_WIDTH / 2.0, NECK_BOTTOM_Y, -NECK_DEPTH / 2.0},
        {NECK_WIDTH / 2.0, NECK_TOP_Y, NECK_DEPTH / 2.0},
        BODY_R, BODY_G, BODY_B
    );
}

void HouseTv::renderAntennas()
{
    glColor3f(BUTTON_R,BUTTON_G,BUTTON_B);

    double leftAngle = ANTENNA_ANGLE_LEFT * PI / 180.0;
    double rightAngle = ANTENNA_ANGLE_RIGHT * PI / 180.0;

    Vector3 base = {
        -0.15,
        ANTENNA_BASE_Y,
        ANTENNA_BASE_Z
    };

    Vector3 leftEnd = {
        base.x + ANTENNA_LENGTH * std::cos(leftAngle),
        base.y + ANTENNA_LENGTH * std::sin(leftAngle),
        base.z
    };

    Vector3 rightEnd = {
        base.x + ANTENNA_LENGTH * std::cos(rightAngle),
        base.y + ANTENNA_LENGTH * std::sin(rightAngle),
        base.z
    };

    drawRod(base, leftEnd);

    base.x = 0.15;

    rightEnd.x = base.x + ANTENNA_LENGTH * std::cos(rightAngle);

    drawRod(base, rightEnd);

    // Antenna tips
    double tipSize = 0.09;

    drawBox(
        {leftEnd.x - tipSize / 2.0, leftEnd.y - tipSize / 2.0, leftEnd.z - tipSize / 2.0},
        {leftEnd.x + tipSize / 2.0, leftEnd.y + tipSize / 2.0, leftEnd.z + tipSize / 2.0},
        0.65f, 0.45f, 0.30f
    );

    drawBox(
        {rightEnd.x - tipSize / 2.0, rightEnd.y - tipSize / 2.0, rightEnd.z - tipSize / 2.0},
        {rightEnd.x + tipSize / 2.0, rightEnd.y + tipSize / 2.0, rightEnd.z + tipSize / 2.0},
        0.65f, 0.45f, 0.30f
    );

    // Antenna mounting base
    drawBox(
        {-0.38, BODY_BOTTOM + BODY_HEIGHT, -0.25},
        {0.38, BODY_BOTTOM + BODY_HEIGHT + 0.12, 0.25},
        FRAME_R, FRAME_G, FRAME_B
    );

    glColor3f(1.0f, 1.0f, 1.0f);
}

void HouseTv::renderSideExtensions()
{
    double halfWidth = BODY_WIDTH / 2.0;

    for (double side : {-1.0, 1.0})
    {
        double x = side * (halfWidth + SIDE_EXTENSION_WIDTH / 2.0);

        drawBox(
            {x - SIDE_EXTENSION_WIDTH / 2.0,
             SIDE_EXTENSION_Y - SIDE_EXTENSION_HEIGHT / 2.0,
             -SIDE_EXTENSION_DEPTH / 2.0},

            {x + SIDE_EXTENSION_WIDTH / 2.0,
             SIDE_EXTENSION_Y + SIDE_EXTENSION_HEIGHT / 2.0,
             SIDE_EXTENSION_DEPTH / 2.0},

            FRAME_R, FRAME_G, FRAME_B
        );
    }
}

void HouseTv::renderButtons()
{
    double frontZ = BODY_FRONT_Z + 0.06;

    for (double x : {-0.55, 0.55})
    {
        drawBox(
            {x - BUTTON_WIDTH / 2.0,
             BUTTON_Y - BUTTON_HEIGHT / 2.0,
             frontZ},

            {x + BUTTON_WIDTH / 2.0,
             BUTTON_Y + BUTTON_HEIGHT / 2.0,
             frontZ + BUTTON_DEPTH},

            BUTTON_R, BUTTON_G, BUTTON_B
        );
    }
}

void HouseTv::drawRod(const Vector3& start, const Vector3& end)
{
    double dx = end.x - start.x;
    double dy = end.y - start.y;
    double length = std::sqrt(dx * dx + dy * dy);

    if (length == 0.0)
        return;

    double px = -dy / length * ANTENNA_WIDTH / 2.0;
    double py = dx / length * ANTENNA_WIDTH / 2.0;

    Vector3 a = {start.x + px, start.y + py, start.z + ANTENNA_DEPTH / 2.0};
    Vector3 b = {end.x + px, end.y + py, end.z + ANTENNA_DEPTH / 2.0};
    Vector3 c = {end.x - px, end.y - py, end.z + ANTENNA_DEPTH / 2.0};
    Vector3 d = {start.x - px, start.y - py, start.z + ANTENNA_DEPTH / 2.0};

    Vector3 e = {start.x + px, start.y + py, start.z - ANTENNA_DEPTH / 2.0};
    Vector3 f = {end.x + px, end.y + py, end.z - ANTENNA_DEPTH / 2.0};
    Vector3 g = {end.x - px, end.y - py, end.z - ANTENNA_DEPTH / 2.0};
    Vector3 h = {start.x - px, start.y - py, start.z - ANTENNA_DEPTH / 2.0};

    Helper::fillFace({a, b, c, d});
    Helper::fillFace({e, h, g, f});
    Helper::fillFace({a, e, f, b});
    Helper::fillFace({b, f, g, c});
    Helper::fillFace({c, g, h, d});
    Helper::fillFace({d, h, e, a});
}

void HouseTv::drawBox(const Vector3& min, const Vector3& max, float r, float g, float b)
{
    std::vector<Vector3> c = {
        {min.x, min.y, min.z},
        {max.x, min.y, min.z},
        {max.x, min.y, max.z},
        {min.x, min.y, max.z},
        {min.x, max.y, min.z},
        {max.x, max.y, min.z},
        {max.x, max.y, max.z},
        {min.x, max.y, max.z}
    };

    glColor3f(r, g, b);

    Helper::fillFace({c[4], c[5], c[6], c[7]});
    Helper::fillFace({c[0], c[3], c[2], c[1]});
    Helper::fillFace({c[0], c[1], c[5], c[4]});
    Helper::fillFace({c[2], c[3], c[7], c[6]});
    Helper::fillFace({c[0], c[4], c[7], c[3]});
    Helper::fillFace({c[1], c[2], c[6], c[5]});

    glColor3f(1.0f, 1.0f, 1.0f);
}