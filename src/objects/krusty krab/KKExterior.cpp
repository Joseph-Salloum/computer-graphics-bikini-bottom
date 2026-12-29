
#include "../../../include/objects/krusty krab/KKExterior.h"


KrustyKrabExterior::KrustyKrabExterior()
{
    calculateSidePoints();
    leftdoor = GlassDoor(doorWidth / 2,  wallHeight - addedWood, -1);
    leftdoor.setPosition(-doorWidth / 2.0, 0, radius - sideThickness + 0.02);
    rightdoor = GlassDoor(doorWidth / 2,  wallHeight - addedWood, 1);
    rightdoor.setPosition(doorWidth / 2.0, 0, radius - sideThickness + 0.02);
    chemney.loadTextures();
    upperShell.loadTextures();
    lowerShell.loadTextures();
    chemney.setPosition(-8,wallHeight+radius-sideThickness,0);
    upperShell.setPosition(signPos);
    lowerShell.setPosition(signPos);
    upperShell.setScale(0.7,0.7,0.7);
    lowerShell.setScale(0.7,0.7,0.7);
    lowerShell.setRotation(-75,0,180);
    interior.setPosition(0,0,-depth/2+1);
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
    interior.loadTextures();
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
    interior.render();
    renderSidewalls();
    renderMainBody();
    renderBackGlass();
    renderFrontGlass();
    renderDoors();
    renderFlags();
    renderPosters();
    renderShellSign();
    // renderSurrounding();
    chemney.render();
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
        double innerX = outerX + 3*sideThickness;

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
            {{1, i * circleStep}, {0, i * circleStep}, {0, (i + 1) * circleStep}, {1, (i + 1) * circleStep}},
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

    Helper::fillFace({{-width / 2.0 + sideThickness*3, 0.0, z},
                      {-doorHalf, 0.0, z},
                      {-doorHalf, wallHeight - addedWood, z},
                      {-width / 2.0 + sideThickness*3, wallHeight - addedWood, z}});

    // Right glass panel.

    Helper::fillFace({{doorHalf, 0.0, z},
                      {width / 2.0 - sideThickness*3, 0.0, z},
                      {width / 2.0 - sideThickness*3, wallHeight - addedWood, z},
                      {doorHalf, wallHeight - addedWood, z}});

    glDepthMask(oldDepthMask);

    if (!oldBlend)
        glDisable(GL_BLEND);

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    Helper::fillFace({{-doorHalf - 0.5, 0.0, z + 0.01},
                      {-doorHalf, 0.0, z + 0.01},
                      {-doorHalf, wallHeight - addedWood, z + 0.01},
                      {-doorHalf - 0.5, wallHeight - addedWood, z + 0.01}},
                     {{0, 0}, {0, 1}, {1, 1}, {1, 0}},
                     woodTexture);

    // Right glass panel.

    Helper::fillFace({{doorHalf, 0.0, z + 0.01},
                      {doorHalf + 0.5, 0.0, z + 0.01},
                      {doorHalf + 0.5, wallHeight - addedWood, z + 0.01},
                      {doorHalf, wallHeight - addedWood, z + 0.01}},
                     {{0, 0}, {0, 1}, {1, 1}, {1, 0}},
                     woodTexture);
//added wood

    Helper::fillFace({{-width / 2.0 + sideThickness*3, wallHeight, z},
                      {-width / 2.0 + sideThickness*3, wallHeight - addedWood, z},
                      {width / 2.0 - sideThickness*3, wallHeight - addedWood, z},
                      {width / 2.0 - sideThickness*3, wallHeight, z}},
                     {{0, 0}, {0, 1/5}, {1, 1/5}, {1, 0}},
                     woodTexture);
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
    rightdoor.render();
    leftdoor.render();
}

void KrustyKrabExterior::renderFlags()
{
    const int FLAG_COUNT = 5;
    const double flagWidth = 2;
    const double flagHeight = 1.2;
    const double startX = -9;
    const double y = wallHeight - addedWood/2 ;
    const double z = radius;
    const double spaceBetween = (-2 * startX - FLAG_COUNT * flagWidth) / (FLAG_COUNT - 1);
    const double fullAngle = 13;

    // glRotated(-angle , 0, 0 , 1);
    for (int i = 0; i < FLAG_COUNT; i++)
    {
        double x = startX + i * (spaceBetween + flagWidth);
        double angle = -fullAngle + i * 2 * fullAngle / (FLAG_COUNT - 1);
        glPushMatrix();
        glTranslated(x, y + angle * angle / 240, z);
        glRotated(angle, 0, 0, 1);
        Helper::fillFace(
            {{0, 0, 0},
             {0 + flagWidth, 0, 0},
             {0 + flagWidth, 0 + flagHeight, 0},
             {0, 0 + flagHeight, 0}},
            {{0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}},
            flagTexture);
        glPopMatrix();
    }
}

void KrustyKrabExterior::renderPosters()
{
    double posterY = 3.5;
    const double z = radius - 0.075;
    const double centerOffset = doorWidth / 2.0 + 3.0;

    for (int side = -1; side <= 1; side += 2, posterY-=1.9)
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

void KrustyKrabExterior::renderShellSign()
{
    const double shellRadius = 5.8;

    // Sign pole.

    glColor3f(0.6,0.6,0.3);
    glPushMatrix();
    glTranslated(signPos.x,0,signPos.z);
    Helper::fillFace(
        {{0 - 0.12, signPos.y, 0},
         {0 + 0.12, signPos.y, 0},
         {0 + 0.12, 0 , 0},
         {0 - 0.12, 0 , 0}}
        );
    glPopMatrix();
    upperShell.render();
    lowerShell.render();

}

void KrustyKrabExterior::renderSurrounding()
{
    double halfWidth = width / 2.0;
    double frontZ = depth / 2.0;
    double backZ = -depth / 2.0;

    double outerX = halfWidth + sideThickness;
    double outerFrontZ = frontZ + sideThickness;
    double outerBackZ = backZ - sideThickness;

    double doorHalf = doorWidth / 2.0;

    double leftDoorX = -doorHalf;
    double rightDoorX = doorHalf;

    double bottomY = 0.0;
    double topY = wallHeight;

    double uOuterLeft = 0.0f;
    double uOuterRight = 1.0f;
    double vBottom = 0.0f;
    double vTop = 1.0f;

    //todo kinda bored ;)
}