#include "../../../../include/objects/houses/pineapple house/PineappleHouse.h"
#include <cmath>
#include <algorithm>
#include <utility>

PineappleHouse::PineappleHouse(
    int numOfPointsPerSide,
    int numOfAngles)
    : numOfPointsPerSide(std::max(2, numOfPointsPerSide)),
      numOfAngles(std::max(3, numOfAngles))
{
    calculateSidePoints();
}

void PineappleHouse::update(double deltaTime)
{
}

void PineappleHouse::loadTextures()
{
    pineappleTexture = LoadTexture("assets/textures/lot marble.jpg");
    leafTexture = LoadTexture("assets/textures/leaf 3.jpg");
}

double PineappleHouse::interpolation(double x) const
{
    return -0.0000018341421566 * std::pow(x, 6) + 0.0000846264929389 * std::pow(x, 5) - 0.0016261158987924 * std::pow(x, 4) + 0.0189642417246160 * std::pow(x, 3) - 0.17921739930900 * std::pow(x, 2) + 1.0505968848637 * x + 3.8967136830322;
}

void PineappleHouse::calculateSidePoints()
{
    sidePoints.clear();
    sidePoints.reserve(numOfPointsPerSide);

    for (int i = 0; i < numOfPointsPerSide; i++)
    {
        double t = 1.0 * i / (numOfPointsPerSide - 1);

        double height = X_MIN + t * (X_MAX - X_MIN);
        double radius = std::max(0.0, interpolation(height));

        sidePoints.push_back({radius, 0, height - X_MIN});
    }
}

Vector3 PineappleHouse::rotatePoint(
    const Vector3 &point,
    double angle) const
{
    double radians = angle * PI / 180.0;

    double cosA = std::cos(radians);
    double sinA = std::sin(radians);

    return Vector3{
        point.x * cosA - point.y * sinA,
        point.x * sinA + point.y * cosA,
        point.z};
}

void PineappleHouse::renderModel()
{
    // renderBody();
    renderLeaves();
}

void PineappleHouse::renderBody()
{

    glPushMatrix();
    if (sidePoints.size() < 2)
        return;

    std::vector<Vector3> currentSide;
    std::vector<Vector3> nextSide;

    currentSide.reserve(numOfPointsPerSide);
    nextSide.reserve(numOfPointsPerSide);

    for (const Vector3 &point : sidePoints)
        currentSide.push_back(point);

    double angleStep = 360.0 / numOfAngles;
    double totalHeight = X_MAX - X_MIN;

    for (int angleCounter = 0; angleCounter < numOfAngles; angleCounter++)
    {
        double nextAngle = (angleCounter + 1) * angleStep;

        nextSide.clear();

        for (const Vector3 &point : sidePoints)
            nextSide.push_back(rotatePoint(point, nextAngle));

        float u1 = static_cast<float>(angleCounter) / numOfAngles;
        float u2 = static_cast<float>(angleCounter + 1) / numOfAngles;

        for (int i = 0; i < numOfPointsPerSide - 1; i++)
        {
            float v1 = static_cast<float>(sidePoints[i].z / totalHeight);
            float v2 = static_cast<float>(sidePoints[i + 1].z / totalHeight);

            std::vector<Vector3> face = {
                currentSide[i],
                nextSide[i],
                nextSide[i + 1],
                currentSide[i + 1]};

            std::vector<std::pair<float, float>> textureCoords = {
                {u1, v1},
                {u2, v1},
                {u2, v2},
                {u1, v2}};

            Helper::fillFace(face, textureCoords, pineappleTexture);
        }

        currentSide = nextSide;
    }
    glPopMatrix();
}

void PineappleHouse::renderLeaves()
{
    glPushMatrix();
    glTranslated(0,50,0);
    double leafRotation = 0, leafScale = 1;
    for(int i = 0 ;i < 3 ; i++){
        leafRotation += 130;
        leafScale +=  0.1;
        glTranslated(0,0.1,0);
    renderLeaf(leafRotation, leafScale);
    }
    glPopMatrix();
}
void PineappleHouse::renderLeaf(double leafRotation, double leafScale)
{
    glPushMatrix();
    glRotated(leafRotation, 0,1,0);
    glScaled(leafScale,leafScale,leafScale);
    double xmax = 5, yscale = 5, zmax = 1;
    Vector3 curr[2] = {{-xmax, yscale * xmax * xmax, 0}, {-xmax, yscale * xmax * xmax, 0}};
    Vector3 next[2] = {{-xmax, yscale * xmax * xmax, 0}, {-xmax, yscale * xmax * xmax, 0}};
    std::vector<Vector3> face = {};
    for (double x = -xmax + 0.5; x <= xmax; x += 0.5)
    {
        next[0] = {x, yscale * x * x, (1 - abs(x) / xmax) * zmax};
        next[1] = {x, yscale * x * x, -(1 - abs(x) / xmax) * zmax};
        std::vector<Vector3> face = {curr[0], curr[1], next[1], next[0]};
        std::vector<std::pair<float, float>> textureCoords = {{(curr[0].z + zmax) / 2 * zmax, curr[0].y / yscale / xmax / xmax}, {(curr[1].z + zmax) / 2 * zmax, curr[1].y / yscale / xmax / xmax}, {(next[1].z + zmax) / 2 * zmax, next[1].y / yscale / xmax / xmax}, {(next[0].z + zmax) / 2 * zmax, next[0].y / yscale / xmax / xmax}};
        glColor3f(1, 0, 0);
        Helper::fillFace(face, textureCoords,leafTexture);
        curr[0] = next[0];
        curr[1] = next[1];
    }
    glPopMatrix();
}