#include "objects/shared/Cylinder.h"

Cylinder::Cylinder(double radius, double height, int numPoints)
    : radius(radius),
      height(height),
      numPoints(std::max(3, numPoints))
{
    calculateRings();
}

void Cylinder::loadTextures()
{
}

void Cylinder::passtexture(unsigned int aroundTexture, unsigned int faceTexture)
{
    this->aroundTexture = aroundTexture;
    this->faceTexture = faceTexture;
}

void Cylinder::update(double deltaTime)
{
    (void)deltaTime;
}

void Cylinder::calculateRings()
{
    topRing.clear();
    bottomRing.clear();
    topRing.reserve(numPoints);
    bottomRing.reserve(numPoints);

    for (int i = 0; i < numPoints; i++)
    {
        double angle = 2.0 * PI * i / numPoints;
        double x = radius * std::cos(angle);
        double z = radius * std::sin(angle);

        bottomRing.push_back({x, 0.0, z});
        topRing.push_back({x, height, z});
    }
}

void Cylinder::renderModel()
{
    GLboolean textureWasDisbled = glIsEnabled(GL_TEXTURE_2D);
    glEnable(GL_TEXTURE_2D);

    renderSide();
    renderFace(true);
    renderFace(false);

    if (textureWasDisbled)
        glDisable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}

void Cylinder::renderSide()
{
    if (topRing.size() < 2)
        return;

    glBindTexture(GL_TEXTURE_2D, aroundTexture);
    glEnable(GL_TEXTURE_2D);

    for (int i = 0; i < numPoints; i++)
    {
        int next = (i + 1) % numPoints;

        float u1 = static_cast<float>(i) / (numPoints)+0.08;
        float u2 = static_cast<float>(i+1) / (numPoints)+0.08;

        std::vector<Vector3> face = {
            bottomRing[i],
            bottomRing[next],
            topRing[next],
            topRing[i]};

        std::vector<std::pair<float, float>> textureCoords = {
            {u1, 0.0f},
            {u2, 0.0f},
            {u2, 1.0f},
            {u1, 1.0f}};

        Helper::fillFace(face, textureCoords, aroundTexture);
    }
}

void Cylinder::renderFace(bool top)
{
    const std::vector<Vector3>& ring = top ? topRing : bottomRing;
    if (ring.size() < 3)
        return;

    Vector3 center = top ? Vector3{0.0, height, 0.0} : Vector3{0.0, 0.0, 0.0};

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, faceTexture);

    for (int i = 0; i < numPoints; i++)
    {
        int next = (i + 1) % numPoints;

        float uCenter = 0.5f;
        float vCenter = 0.5f;

        float u1 = 0.5f + static_cast<float>(ring[i].x) / (2.0f * static_cast<float>(radius));
        float v1 = 0.5f + static_cast<float>(ring[i].z) / (2.0f * static_cast<float>(radius));
        float u2 = 0.5f + static_cast<float>(ring[next].x) / (2.0f * static_cast<float>(radius));
        float v2 = 0.5f + static_cast<float>(ring[next].z) / (2.0f * static_cast<float>(radius));

        std::vector<Vector3> face = {center, ring[i], ring[next]};

        std::vector<std::pair<float, float>> textureCoords = {
            {uCenter, vCenter},
            {u1, v1},
            {u2, v2}};

        Helper::fillFace(face, textureCoords, faceTexture);
    }
}
