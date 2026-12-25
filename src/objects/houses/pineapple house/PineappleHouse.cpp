#include "../../../../include/objects/houses/pineapple house/PineappleHouse.h"
#include <cmath>
#include <algorithm>
#include <utility>

namespace
{
    constexpr double PI = 3.14159265358979323846;

    constexpr double X_MIN = 0;
    constexpr double X_MAX = 19.278973;

    constexpr int LOOKUP_STEPS = 5000;
}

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
    texture = LoadTexture("assets/textures/lot marble.jpg");
}

double PineappleHouse::interpolation(double x) const
{
    return -0.0001053 * std::pow(x, 5) +
           0.004416 * std::pow(x, 4) -
           0.06814 * std::pow(x, 3) +
           0.4152 * std::pow(x, 2) -
           0.5621 * x +
           3.052;
    return -0.0000018341421566 * std::pow(x, 6) +
           0.0000846264929389 * std::pow(x, 5) -
           0.0016261158987924 * std::pow(x, 4) +
           0.0189642417246160 * std::pow(x, 3) -
           0.17921739930900 * std::pow(x, 2) +
           1.0505968848637 * x +
           3.8967136830322;
}

void PineappleHouse::calculateSidePoints()
{
    sidePoints.clear();

    std::vector<Vector3> lookupPoints;
    std::vector<double> cumulativeDistances;

    lookupPoints.reserve(LOOKUP_STEPS + 1);
    cumulativeDistances.reserve(LOOKUP_STEPS + 1);

    double totalDistance = 0.0;

    for (int i = 0; i <= LOOKUP_STEPS; i++)
    {
        double t = static_cast<double>(i) / LOOKUP_STEPS;
        double x = X_MIN + t * (X_MAX - X_MIN);
        double radius = std::max(0.0, interpolation(x));

        Vector3 p{radius, 0.0, x - X_MIN};

        if (i > 0)
        {
            const Vector3 &previous = lookupPoints.back();

            double dx = p.x - previous.x;
            double dz = p.z - previous.z;

            totalDistance += std::sqrt(dx * dx + dz * dz);
        }

        lookupPoints.push_back(p);
        cumulativeDistances.push_back(totalDistance);
    }

    sidePoints.reserve(numOfPointsPerSide);

    for (int i = 0; i < numOfPointsPerSide; i++)
    {
        double targetDistance =
            totalDistance * i / (numOfPointsPerSide - 1);

        auto it = std::lower_bound(
            cumulativeDistances.begin(),
            cumulativeDistances.end(),
            targetDistance);

        int index = static_cast<int>(
            it - cumulativeDistances.begin());

        if (index == 0)
        {
            sidePoints.push_back(lookupPoints.front());
            continue;
        }

        if (index >= LOOKUP_STEPS + 1)
        {
            sidePoints.push_back(lookupPoints.back());
            continue;
        }

        double previousDistance = cumulativeDistances[index - 1];
        double nextDistance = cumulativeDistances[index];

        double segmentLength = nextDistance - previousDistance;

        double ratio = segmentLength > 0.0
                           ? (targetDistance - previousDistance) / segmentLength
                           : 0.0;

        const Vector3 &a = lookupPoints[index - 1];
        const Vector3 &b = lookupPoints[index];

        sidePoints.push_back({
            a.x + (b.x - a.x) * ratio,
            0.0,
            a.z + (b.z - a.z) * ratio});
    }
}

Vector3 PineappleHouse::rotatePoint(
    const Vector3 &Vector3,
    double angle) const
{
    double radians = angle * PI / 180.0;

    double cosA = std::cos(radians);
    double sinA = std::sin(radians);

    return {
        Vector3.x * cosA,
        Vector3.x * sinA,
        Vector3.z};
}

void PineappleHouse::renderModel()
{
    if (sidePoints.size() < 2)
        return;

    std::vector<Vector3> currentSide;
    std::vector<Vector3> nextSide;

    currentSide.reserve(numOfPointsPerSide);
    nextSide.reserve(numOfPointsPerSide);

    const double angleStep = 360.0 / numOfAngles;
    const double height = X_MAX - X_MIN;

    for (const Vector3 &Vector3 : sidePoints)
        currentSide.push_back(rotatePoint(Vector3, 0.0));

    for (int angleCounter = 0;
         angleCounter < numOfAngles;
         angleCounter++)
    {
        double nextAngle = (angleCounter + 1) * angleStep;

        nextSide.clear();

        for (const Vector3 &Vector3 : sidePoints)
            nextSide.push_back(rotatePoint(Vector3, nextAngle));

        float u1 = static_cast<float>(angleCounter) / numOfAngles;
        float u2 = static_cast<float>(angleCounter + 1) / numOfAngles;

        for (int i = 0; i < numOfPointsPerSide - 1; i++)
        {
            float v1 = static_cast<float>(sidePoints[i].z / height);
            float v2 = static_cast<float>(sidePoints[i + 1].z / height);

            std::vector<Vector3> face = {
                currentSide[i],
                nextSide[i],
                nextSide[i + 1],
                currentSide[i + 1]};

            std::vector<std::pair<float, float>> texCoords = {
                {u1, v1},
                {u2, v1},
                {u2, v2},
                {u1, v2}};

            Helper::fillFace(face, texCoords, texture);
        }

        currentSide = nextSide;
    }
}
