
#include "../../../include/objects/krusty krab/KKExterior.h"

KrustyKrabExterior::KrustyKrabExterior(
    double width,
    double depth,
    double wallHeight)
    : width(width),
      depth(depth),
      wallHeight(wallHeight),
      radius(depth / 2.0),
      sideThickness(1),
      doorWidth(5.0)
{
    calculateSidePoints();
}

void KrustyKrabExterior::update(double deltaTime)
{
}

void KrustyKrabExterior::loadTextures()
{
    woodTexture = LoadTexture("assets/textures/wood 1.jpg");
    flagTexture = LoadTexture("assets/textures/wood 2.jpg");
    posterTexture = LoadTexture("assets/textures/wood 2.jpg");
    shellTexture = LoadTexture("assets/textures/wood 3.png");
}

void KrustyKrabExterior::calculateSidePoints()
{
    const double innerRadius = radius - sideThickness;

    outerSidePoints.clear();
    innerSidePoints.clear();

    for (int i = 0; i < POINTS; i++)
    {
        double angle = PI * i / (POINTS - 1);
        outerSidePoints.push_back({0.0, wallHeight + radius * std::sin(angle), radius * std::cos(angle)});
        innerSidePoints.push_back({0.0, wallHeight + innerRadius * std::sin(angle), innerRadius * std::cos(angle)});
    }
}

void KrustyKrabExterior::renderModel()
{
    renderSidewalls();
    renderMainBody();
    renderBackGlass();
    renderFrontGlass();
    renderDoors();
    // renderFlags();
    // renderPosters();
    // renderShellSign();
}

void KrustyKrabExterior::renderSidewalls()
{
    double totalLength = radius * PI + 2 * wallHeight;
    double circleStep = radius * PI / POINTS / totalLength;
    for (int side = 0; side < 2; side++)
    {
        glPushMatrix();
        if (side == 1)
            glRotated(180, 0, 1, 0);

        double outerX = -width / 2.0;
        double innerX = outerX + sideThickness;

        std::vector<Vector3> outerface;
        std::vector<Vector3> innerface;

        for (int i = 0; i < POINTS - 1; i++)
        {
            Vector3 outerA = outerSidePoints[i].copyWithX(outerX);
            Vector3 outerB = outerSidePoints[i + 1].copyWithX(outerX);
            Vector3 innerA = outerSidePoints[i].copyWithX(innerX);
            Vector3 innerB = outerSidePoints[i + 1].copyWithX(innerX);

            outerface.push_back(outerA);
            innerface.push_back(innerA);

            float vA = static_cast<float>(i * circleStep);
            float vB = static_cast<float>((i + 1) * circleStep);

            Helper::fillFace(
                {outerA, outerB, innerB, innerA},
                {{0.0f, vA},
                 {0.0f, vB},
                 {1.0f, vB},
                 {1.0f, vA}},
                woodTexture);
        }

        Vector3 innerback = innerface.back();
        Vector3 innerfront = innerface.front();
        Vector3 outerback = outerface.back();
        Vector3 outerfront = outerface.front();

        Vector3 ninnerback = innerback.copyWithY(0);
        Vector3 ninnerfront = innerfront.copyWithY(0);
        Vector3 nouterback = outerback.copyWithY(0);
        Vector3 nouterfront = outerfront.copyWithY(0);

        outerface.push_back(nouterback);
        outerface.push_back(nouterfront);

        innerface.push_back(ninnerback);
        innerface.push_back(ninnerfront);

        std::vector<std::pair<float, float>> outerUV;
        std::vector<std::pair<float, float>> innerUV;

        for (const Vector3 &point : outerface)
        {
            outerUV.push_back({static_cast<float>(point.x / (2.0 * radius)),
                               static_cast<float>(point.y / (wallHeight + radius))});
        }

        for (const Vector3 &point : innerface)
        {
            innerUV.push_back({static_cast<float>(point.x / (2.0 * radius)),
                               static_cast<float>(point.y / (wallHeight + radius))});
        }

        Helper::fillFace(outerface, outerUV, woodTexture);
        Helper::fillFace(innerface, innerUV, woodTexture);

        Helper::fillFace(
            {ninnerback,
             nouterback,
             outerback,
             innerback},
            {{1.0f, 0},
             {0.0f, 0},
             {0.0f, wallHeight / totalLength},
             {1.0f, wallHeight / totalLength}},
            woodTexture);

        Helper::fillFace(
            {ninnerfront,
             nouterfront,
             outerfront,
             innerfront},
            {{1.0f, 1 - wallHeight / totalLength},
             {0.0f, 1 - wallHeight / totalLength},
             {0.0f, 1.0f},
             {1.0f, 1.0f}},
            woodTexture);
        glPopMatrix();
    }
}

void KrustyKrabExterior::renderMainBody()
{
    double circleStep = 1 / POINTS;
    double x1 = width / 2.0;
    double x2 = -width / 2.0;

    for (int i = 0; i < POINTS - 1; i++)
    {
        Vector3 p1 = innerSidePoints[i];
        Vector3 p2 = innerSidePoints[i + 1];

        Helper::fillFace(
            {{x1, p1.y, p1.z},
             {x2, p1.y, p1.z},
             {x2, p2.y, p2.z},
             {x1, p2.y, p2.z}},
            {{1,i*circleStep},{0,i*circleStep},{0,(i+1)*circleStep},{1,(i+1)*circleStep}},
            woodTexture);
    }
}

void KrustyKrabExterior::renderFrontGlass()
{
    GLboolean oldBlend = glIsEnabled(GL_BLEND);
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    GLboolean oldDepthMask;

    glGetBooleanv(GL_DEPTH_WRITEMASK, &oldDepthMask);

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glColor4f(0.45f, 0.85f, 0.95f, 0.35f);

    double z = radius - sideThickness + 0.02;
    double doorHalf = doorWidth / 2.0;

    // Left glass panel.

    Helper::fillFace({{-width / 2.0 + sideThickness, 0.0, z},
                      {-doorHalf, 0.0, z},
                      {-doorHalf, wallHeight, z},
                      {-width / 2.0 + sideThickness, wallHeight, z}});

    // Right glass panel.

    Helper::fillFace({{doorHalf, 0.0, z},
                      {width / 2.0 - sideThickness, 0.0, z},
                      {width / 2.0 - sideThickness, wallHeight, z},
                      {doorHalf, wallHeight, z}});


    glDepthMask(oldDepthMask);

    if (!oldBlend)
        glDisable(GL_BLEND);

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);
}

void KrustyKrabExterior::renderBackGlass()
{
    GLboolean oldBlend = glIsEnabled(GL_BLEND);
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    GLboolean oldDepthMask;

    glGetBooleanv(GL_DEPTH_WRITEMASK, &oldDepthMask);

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glColor4f(0.45f, 0.85f, 0.95f, 0.35f);

    double z = -radius + sideThickness - 0.02;

    Helper::fillFace({{-width / 2.0 + sideThickness, 0.0, z},
                      {-width / 2.0 + sideThickness, wallHeight, z},
                      {width / 2.0 - sideThickness, wallHeight, z},
                      {width / 2.0 - sideThickness, 0.0, z}});

    glDepthMask(oldDepthMask);

    if (!oldBlend)
        glDisable(GL_BLEND);

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}

void KrustyKrabExterior::renderDoors()
{
    GLboolean oldBlend = glIsEnabled(GL_BLEND);
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    GLboolean oldDepthMask;

    glGetBooleanv(GL_DEPTH_WRITEMASK, &oldDepthMask);

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glColor4f(0.45f, 0.85f, 0.95f, 0.45f);

    double z = radius - sideThickness + 0.02;
    double halfDoor = doorWidth / 2.0;

    // Left door leaf.

    Helper::fillFace({{-halfDoor, 0.0, z},
                      {0.0, 0.0, z},
                      {0.0, wallHeight, z},
                      {-halfDoor, wallHeight, z}});

    // Right door leaf.

    Helper::fillFace({{0.0, 0.0, z},
                      {halfDoor, 0.0, z},
                      {halfDoor, wallHeight, z},
                      {0.0, wallHeight, z}});

    glDepthMask(oldDepthMask);

    if (!oldBlend)
        glDisable(GL_BLEND);

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

}

void KrustyKrabExterior::renderFlags()
{
    glColor3f(1.0f, 1.0f, 1.0f);

    const int FLAG_COUNT = 5;
    const double flagWidth = 1.5;
    const double flagHeight = 1.8;
    const double startX = -4.5;
    const double y = wallHeight + 0.5;
    const double z = radius + 0.2;

    for (int i = 0; i < FLAG_COUNT; i++)
    {
        double x = startX + i * 2.0;

        Helper::fillFace(
            {{x, y, z},
             {x + flagWidth, y, z},
             {x + flagWidth, y + flagHeight, z},
             {x, y + flagHeight, z}},
            {{0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}},
            flagTexture);
    }
}

// ==================================================
// POSTERS ON THE FRONT GLASS
// ==================================================

void KrustyKrabExterior::renderPosters()
{
    glColor3f(1.0f, 1.0f, 1.0f);

    const double posterWidth = 1.6;
    const double posterHeight = 2.0;
    const double posterY = 2.0;
    const double z = radius + 0.075;
    const double centerOffset = doorWidth / 2.0 + 3.0;

    for (int side = -1; side <= 1; side += 2)
    {
        double centerX = side * centerOffset;

        Helper::fillFace(
            {{centerX - posterWidth / 2.0, posterY, z},
             {centerX + posterWidth / 2.0, posterY, z},
             {centerX + posterWidth / 2.0, posterY + posterHeight, z},
             {centerX - posterWidth / 2.0, posterY + posterHeight, z}},
            {{0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}},
            posterTexture);
    }
}

// ==================================================
// OPEN SHELL SIGN
// ==================================================

void KrustyKrabExterior::renderShellSign()
{
    glColor3f(1.0f, 1.0f, 1.0f);

    const double signX = -width / 2.0 - 3.0;
    const double signY = wallHeight + radius * 0.65;
    const double signZ = radius + 0.3;
    const double shellRadius = 1.8;

    // Sign pole.

    Helper::fillFace(
        {{signX - 0.12, wallHeight, signZ},
         {signX + 0.12, wallHeight, signZ},
         {signX + 0.12, signY + shellRadius + 0.5, signZ},
         {signX - 0.12, signY + shellRadius + 0.5, signZ}},
        {{0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 2.0f}, {0.0f, 2.0f}},
        woodTexture);

    const int POINTS = 13;

    std::vector<Vector3> upperShell;
    std::vector<Vector3> lowerShell;

    std::vector<std::pair<float, float>> upperUV;
    std::vector<std::pair<float, float>> lowerUV;

    for (int i = 0; i < POINTS; i++)
    {
        double angle = PI * i / (POINTS - 1);

        double x = signX + shellRadius * std::cos(angle);
        double y = shellRadius * std::sin(angle);

        upperShell.push_back({x, signY + y, signZ});
        lowerShell.push_back({x, signY - y, signZ});

        float u = static_cast<float>(i) / (POINTS - 1);
        float v = static_cast<float>(std::sin(angle));

        upperUV.push_back({u, v});
        lowerUV.push_back({u, v});
    }

    Helper::fillFace(upperShell, upperUV, shellTexture);
    Helper::fillFace(lowerShell, lowerUV, shellTexture);
}
