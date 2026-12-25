#include "PineappleHouse.h"

#include <GL/gl.h>
#include <cmath>
#include <algorithm>

#include "../../../include/helpers/Helper.h"

namespace
{
    constexpr float PI = 3.14159265358979323846f;

    constexpr float X_MIN = 0.1f;
    constexpr float X_MAX = 19.278973f;

    constexpr int LOOKUP_STEPS = 5000;
}

PineappleHouse::PineappleHouse(
    const Point& centerOfBase,
    float orientation,
    int numOfPointsPerSide,
    int numOfAngles,
    unsigned int texture
)
    : centerOfBase(centerOfBase),
      orientation(orientation),
      numOfPointsPerSide(std::max(2, numOfPointsPerSide)),
      numOfAngles(std::max(3, numOfAngles)),
      texture(texture)
{
    calculateSidePoints();
}

float PineappleHouse::interpolation(float x) const
{
    return
        -0.0000018341421566f * std::pow(x, 6) +
         0.0000846264929389f * std::pow(x, 5) -
         0.0016261158987924f * std::pow(x, 4) +
         0.0189642417246160f * std::pow(x, 3) -
         0.17921739930900f * std::pow(x, 2) +
         1.0505968848637f * x +
         3.8967136830322f;
}

void PineappleHouse::calculateSidePoints()
{
    sidePoints.clear();

    // Build a dense lookup table along the profile curve.
    std::vector<Point> lookupPoints;
    std::vector<float> cumulativeDistances;

    lookupPoints.reserve(LOOKUP_STEPS + 1);
    cumulativeDistances.reserve(LOOKUP_STEPS + 1);

    float totalDistance = 0.0f;

    for (int i = 0; i <= LOOKUP_STEPS; i++)
    {
        float t = static_cast<float>(i) / LOOKUP_STEPS;

        float x = X_MIN + t * (X_MAX - X_MIN);
        float radius = std::max(0.0f, interpolation(x));

        // Swap the original X and Y axes.
        // Radius becomes X, height becomes Z.
        Point p(radius, 0.0f, x - X_MIN);

        if (i > 0)
        {
            const Point& previous = lookupPoints.back();

            float dx = p.x - previous.x;
            float dz = p.z - previous.z;

            totalDistance += std::sqrt(dx * dx + dz * dz);
        }

        lookupPoints.push_back(p);
        cumulativeDistances.push_back(totalDistance);
    }

    // Sample points at equal distances along the profile.
    sidePoints.reserve(numOfPointsPerSide);

    for (int i = 0; i < numOfPointsPerSide; i++)
    {
        float targetDistance =
            totalDistance * i / (numOfPointsPerSide - 1);

        auto it = std::lower_bound(
            cumulativeDistances.begin(),
            cumulativeDistances.end(),
            targetDistance
        );

        int index = static_cast<int>(
            it - cumulativeDistances.begin()
        );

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

        float previousDistance = cumulativeDistances[index - 1];
        float nextDistance = cumulativeDistances[index];

        float segmentLength = nextDistance - previousDistance;

        float ratio = (segmentLength > 0.0f)
            ? (targetDistance - previousDistance) / segmentLength
            : 0.0f;

        const Point& a = lookupPoints[index - 1];
        const Point& b = lookupPoints[index];

        Point sampledPoint(
            a.x + (b.x - a.x) * ratio,
            0.0f,
            a.z + (b.z - a.z) * ratio
        );

        sidePoints.push_back(sampledPoint);
    }
}

Point PineappleHouse::rotatePoint(
    const Point& point,
    float angle
) const
{
    float radians = angle * PI / 180.0f;

    float cosA = std::cos(radians);
    float sinA = std::sin(radians);

    return Point(
        centerOfBase.x + point.x * cosA,
        centerOfBase.y + point.x * sinA,
        centerOfBase.z + point.z
    );
}

void PineappleHouse::loadTextures()
{
    // The texture ID is supplied to the constructor.
    // Connect your project's texture loader here when needed.
}

void PineappleHouse::render() const
{
    if (sidePoints.size() < 2)
        return;

    std::vector<Point> currentSide;
    std::vector<Point> nextSide;

    currentSide.reserve(numOfPointsPerSide);
    nextSide.reserve(numOfPointsPerSide);

    float angleStep = 360.0f / numOfAngles;

    // Start with the first side.
    for (const Point& point : sidePoints)
    {
        currentSide.push_back(
            rotatePoint(point, orientation)
        );
    }

    // Rotate around the Z axis.
    for (int angleCounter = 0;
         angleCounter < numOfAngles;
         angleCounter++)
    {
        float currentAngle =
            orientation + angleCounter * angleStep;

        float nextAngle =
            orientation + (angleCounter + 1) * angleStep;

        nextSide.clear();

        // Calculate the next side by rotating the stored profile.
        for (const Point& point : sidePoints)
        {
            nextSide.push_back(
                rotatePoint(point, nextAngle)
            );
        }

        float u1 = static_cast<float>(angleCounter) / numOfAngles;
        float u2 = static_cast<float>(angleCounter + 1) / numOfAngles;

        // Connect every two consecutive profile points.
        for (int i = 0; i < numOfPointsPerSide - 1; i++)
        {
            float v1 = sidePoints[i].z / (X_MAX - X_MIN);
            float v2 = sidePoints[i + 1].z / (X_MAX - X_MIN);

            std::vector<Point> face = {
                currentSide[i],
                nextSide[i],
                nextSide[i + 1],
                currentSide[i + 1]
            };

            std::vector<std::pair<float, float>> texCoords = {
                {u1, v1},
                {u2, v1},
                {u2, v2},
                {u1, v2}
            };

            Helper::fillFace(face, texCoords, texture);
        }

        // The next side becomes the current side.
        currentSide = nextSide;
    }
}