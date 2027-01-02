#include <cstdio>
#include "../../../include/objects/krusty krab/KKExterior.h"

KrustyKrabExterior::KrustyKrabExterior()
    : rightdoor(doorWidth / 2.0, doorTop, 1),
      leftdoor(doorWidth / 2.0, doorTop, -1)
{
    double frontZ = radius - sideThickness + layerGap;

    leftdoor.setPosition(-doorWidth / 2.0, 0, frontZ);
    rightdoor.setPosition(doorWidth / 2.0, 0, frontZ);
    chemney.setPosition(-8, wallHeight + radius - sideThickness, 0);
    upperShell.setPosition(signPos);
    lowerShell.setPosition(signPos);
    upperShell.setScale(shellScale, shellScale, shellScale);
    lowerShell.setScale(shellScale, shellScale, shellScale);
    lowerShell.setRotation(-75, 0, 180);
    interior.setPosition(0, 0, -depth / 2.0 + 1);

    calculatePoints();
}

void KrustyKrabExterior::update(double deltaTime)
{
    (void)deltaTime;
}

void KrustyKrabExterior::loadTextures()
{
    woodTexture = LoadTexture("assets/textures/kk/kk exterior wood.jpeg");
    floorTexture = LoadTexture("assets/textures/kk/kk floor.jpeg");
    posterTextures[0] = LoadTexture("assets/textures/kk/poster2.jpeg");
    posterTextures[1] = LoadTexture("assets/textures/kk/poster1.jpeg");
    posterTexture = posterTextures[0];
    for (int i = 0; i < 5; ++i)
    {
        char path[128];
        std::snprintf(path, sizeof(path), "assets/textures/kk/f%d.jpeg", i + 1);
        flagTextures[i] = LoadTexture(path);
    }

    chemney.loadTextures();
    unsigned int typedShellTexture = LoadTexture("assets/textures/kk/tshell.jpeg");
    unsigned int emptyShellTexture = LoadTexture("assets/textures/kk/eshell.jpeg");
    upperShell.passTextures(typedShellTexture);
    lowerShell.passTextures(emptyShellTexture);
    interior.loadTextures();
}

void KrustyKrabExterior::renderModel()
{
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);

    interior.render();

    glEnable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f);

    renderSidewalls();
    renderRoof();
    renderFloor();
    renderFrontFrame();
    renderFlags();
    renderPosters();
    renderSignPole();

    upperShell.render();
    lowerShell.render();
    chemney.render();
    leftdoor.render();
    rightdoor.render();

    renderGlass();

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);
    else
        glDisable(GL_TEXTURE_2D);
}

void KrustyKrabExterior::renderSidewalls()
{
    for (double side : {-1.0, 1.0})
    {
        double outerX = side * width / 2.0;
        double innerX = side * innerHalfWidth;

        for (size_t i = 0; i + 1 < sideOutline.size(); i++)
        {
            Vector3 a = sideOutline[i];
            Vector3 b = sideOutline[i + 1];

            Helper::fillFace(
                {a.copyWithX(outerX), b.copyWithX(outerX), b.copyWithX(innerX), a.copyWithX(innerX)},
                {textureCoord(0.0, sideLengths[i]), textureCoord(0.0, sideLengths[i + 1]),
                 textureCoord(sideWidth, sideLengths[i + 1]), textureCoord(sideWidth, sideLengths[i])},
                woodTexture);
        }

        for (double x : {outerX, innerX})
        {
            std::vector<Vector3> face;
            std::vector<std::pair<float, float>> textureCoords;

            for (Vector3 point : sideOutline)
            {
                face.push_back(point.copyWithX(x));
                textureCoords.push_back(textureCoord(point.z + radius, point.y));
            }

            Helper::fillFace(face, textureCoords, woodTexture);
        }
    }
}

void KrustyKrabExterior::renderRoof()
{
    double right = innerHalfWidth;
    double left = -innerHalfWidth;

    for (size_t i = 0; i + 1 < roofPoints.size(); i++)
    {
        Vector3 a = roofPoints[i];
        Vector3 b = roofPoints[i + 1];

        Helper::fillFace(
            {a.copyWithX(left), a.copyWithX(right), b.copyWithX(right), b.copyWithX(left)},
            {textureCoord(0.0, roofLengths[i]), textureCoord(right - left, roofLengths[i]),
             textureCoord(right - left, roofLengths[i + 1]), textureCoord(0.0, roofLengths[i + 1])},
            woodTexture);
    }
}

void KrustyKrabExterior::renderFloor()
{
    double x = width / 2.0;
    double z = depth / 2.0;
    float vMax = static_cast<float>(depth / width);

    Helper::fillFace(
        {{-x, layerGap, -z}, {x, layerGap, -z}, {x, layerGap, z}, {-x, layerGap, z}},
        {{0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, vMax}, {0.0f, vMax}},
        floorTexture);
}

void KrustyKrabExterior::renderFrontFrame()
{
    double z = radius - sideThickness + 2.0 * layerGap;
    double doorHalf = doorWidth / 2.0;

    renderWoodPanel(-doorHalf - frameWidth, -doorHalf, 0.0, doorTop, z);
    renderWoodPanel(doorHalf, doorHalf + frameWidth, 0.0, doorTop, z);
    renderWoodPanel(-innerHalfWidth, innerHalfWidth, doorTop, wallHeight, z);
}

void KrustyKrabExterior::renderFlags()
{
    double spacing = (-2.0 * flagStartX - flagCount * flagWidth) / (flagCount - 1);
    double y = wallHeight - addedWood / 2.0;

    for (int i = 0; i < flagCount; i++)
    {
        double angle = -flagAngle + i * 2.0 * flagAngle / (flagCount - 1);

        glPushMatrix();
        glTranslated(flagStartX + i * (spacing + flagWidth), y + angle * angle / flagSag, radius);
        glRotated(angle, 0, 0, 1);
        renderImage(0.0, 0.0, 0.0, flagWidth, flagHeight, flagTextures[i]);
        glPopMatrix();
    }
}

void KrustyKrabExterior::renderPosters()
{
    double offset = doorWidth / 2.0 + posterOffset;
    double z = radius - posterInset;

    renderImage(-offset - posterWidth / 2.0, posterY, z, posterWidth, posterHeight, posterTextures[0]);
    renderImage(offset - posterWidth / 2.0, posterY - posterDrop, z, posterWidth, posterHeight, posterTextures[1]);
}

void KrustyKrabExterior::renderSignPole()
{
    glDisable(GL_TEXTURE_2D);
    glColor3fv(poleColor);

    Helper::fillFace({{signPos.x - poleHalfWidth, 0.0, signPos.z},
                      {signPos.x + poleHalfWidth, 0.0, signPos.z},
                      {signPos.x + poleHalfWidth, signPos.y, signPos.z},
                      {signPos.x - poleHalfWidth, signPos.y, signPos.z}});

    glEnable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f);
}

void KrustyKrabExterior::renderGlass()
{
    GLboolean oldBlend = glIsEnabled(GL_BLEND);
    GLboolean oldDepthMask;
    glGetBooleanv(GL_DEPTH_WRITEMASK, &oldDepthMask);

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    glColor4fv(glassColor);

    double frontZ = radius - sideThickness + layerGap;
    double backZ = -frontZ;
    double inner = innerHalfWidth;
    double doorHalf = doorWidth / 2.0;

    Helper::fillFace({{-inner, 0.0, backZ}, {inner, 0.0, backZ},
                      {inner, wallHeight, backZ}, {-inner, wallHeight, backZ}});
    Helper::fillFace({{-inner, 0.0, frontZ}, {-doorHalf, 0.0, frontZ},
                      {-doorHalf, doorTop, frontZ}, {-inner, doorTop, frontZ}});
    Helper::fillFace({{doorHalf, 0.0, frontZ}, {inner, 0.0, frontZ},
                      {inner, doorTop, frontZ}, {doorHalf, doorTop, frontZ}});

    glDepthMask(oldDepthMask);

    if (!oldBlend)
        glDisable(GL_BLEND);

    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
}

void KrustyKrabExterior::renderWoodPanel(double left, double right, double bottom, double top, double z)
{
    double x = width / 2.0;

    Helper::fillFace(
        {{left, bottom, z}, {right, bottom, z}, {right, top, z}, {left, top, z}},
        {textureCoord(bottom, left), textureCoord(bottom, right),
         textureCoord(top, right), textureCoord(top, left)},
        woodTexture);
}

void KrustyKrabExterior::renderImage(double x, double y, double z, double w, double h, unsigned int texture)
{
    Helper::fillFace(
        {{x, y, z}, {x + w, y, z}, {x + w, y + h, z}, {x, y + h, z}},
        {{0.0f, 1.0f}, {1.0f, 1.0f}, {1.0f, 0.0f}, {0.0f, 0.0f}},
        texture);
}

std::pair<float, float> KrustyKrabExterior::textureCoord(double u, double v)
{
    return {static_cast<float>(u / TEXTURE_SPAN), static_cast<float>(v / TEXTURE_SPAN)};
}

void KrustyKrabExterior::calculatePoints()
{
    double innerRadius = radius - sideThickness;

    sideOutline = {{0.0, 0.0, radius}};
    roofPoints.clear();

    for (int i = 0; i < POINTS; i++)
    {
        double angle = PI * i / (POINTS - 1);

        sideOutline.push_back({0.0, wallHeight + radius * std::sin(angle), radius * std::cos(angle)});
        roofPoints.push_back({0.0, wallHeight + innerRadius * std::sin(angle), innerRadius * std::cos(angle)});
    }

    sideOutline.push_back({0.0, 0.0, -radius});

    sideLengths = calculateLengths(sideOutline);
    roofLengths = calculateLengths(roofPoints);
}

std::vector<double> KrustyKrabExterior::calculateLengths(const std::vector<Vector3>& points)
{
    std::vector<double> lengths = {0.0};

    for (size_t i = 1; i < points.size(); i++)
        lengths.push_back(lengths.back() + std::hypot(points[i].y - points[i - 1].y,
                                                      points[i].z - points[i - 1].z));

    return lengths;
}