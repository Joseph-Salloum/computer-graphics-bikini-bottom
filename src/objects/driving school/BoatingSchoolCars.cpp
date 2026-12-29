#include "objects/driving school/BoatingSchoolCars.h"

BoatingSchoolCars::BoatingSchoolCars()
{
    calculatePoints();
}

void BoatingSchoolCars::update(double deltaTime)
{
    if (driving_)
        wheelAngle_ += deltaTime * 6.0;
}

void BoatingSchoolCars::loadTextures()
{
}

void BoatingSchoolCars::renderModel()
{
    renderOneCar(0.0, 0.8f, 0.25f, 0.2f);
    renderOneCar(5.2, 0.25f, 0.45f, 0.8f);
}

void BoatingSchoolCars::drawBox(const Vector3& mn, const Vector3& mx, float r, float g, float b)
{
    std::vector<Vector3> c = {
        {mn.x, mn.y, mn.z}, {mx.x, mn.y, mn.z}, {mx.x, mn.y, mx.z}, {mn.x, mn.y, mx.z},
        {mn.x, mx.y, mn.z}, {mx.x, mx.y, mn.z}, {mx.x, mx.y, mx.z}, {mn.x, mx.y, mx.z}};

    glColor3f(r, g, b);
    Helper::fillFace({c[4], c[5], c[6], c[7]});
    Helper::fillFace({c[0], c[3], c[2], c[1]});
    Helper::fillFace({c[0], c[1], c[5], c[4]});
    Helper::fillFace({c[2], c[3], c[7], c[6]});
    Helper::fillFace({c[0], c[4], c[7], c[3]});
    Helper::fillFace({c[1], c[2], c[6], c[5]});
    glColor3f(1.0f, 1.0f, 1.0f);
}

void BoatingSchoolCars::renderOneCar(double offsetX, float r, float g, float b)
{
    renderHull(offsetX, r, g, b);
    renderCabin(offsetX);
    renderWheels(offsetX);
}

void BoatingSchoolCars::renderHull(double offsetX, float r, float g, float b)
{
    // Solid hull walls from the stored boat outline down to the keel line
    glColor3f(r, g, b);
    for (size_t i = 0; i < hullPoints_.size(); ++i) {
        Vector3 a = hullPoints_[i];
        Vector3 bb = hullPoints_[(i + 1) % hullPoints_.size()];
        Vector3 aLow = a.copyWithY(0.35);
        Vector3 bLow = bb.copyWithY(0.35);
        a.x += offsetX; bb.x += offsetX; aLow.x += offsetX; bLow.x += offsetX;
        Helper::fillFace({aLow, bLow, bb, a});
    }
    glColor3f(1.0f, 1.0f, 1.0f);

    // Deck
    std::vector<Vector3> deck;
    for (auto& p : hullPoints_) {
        Vector3 q = p.copyWithY(1.02);
        q.x += offsetX;
        deck.push_back(q);
    }
    glColor3f(0.45f, 0.32f, 0.2f);
    Helper::fillFace(deck);
    glColor3f(1.0f, 1.0f, 1.0f);
}

void BoatingSchoolCars::renderCabin(double offsetX)
{
    drawBox({offsetX - 0.8, 1.25, -1.3}, {offsetX + 0.8, 2.35, 0.55}, 0.55f, 0.42f, 0.28f);

    // Windshield (glass, state saved/restored)
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.65f, 0.9f, 0.95f, 0.4f);
    Helper::fillFace({{offsetX - 0.75, 1.65, 0.57}, {offsetX + 0.75, 1.65, 0.57},
                      {offsetX + 0.75, 2.3, 0.57}, {offsetX - 0.75, 2.3, 0.57}});
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(GL_BLEND);
    if (oldTexture) glEnable(GL_TEXTURE_2D); else glDisable(GL_TEXTURE_2D);

    drawBox({offsetX - 0.95, 2.35, -1.45}, {offsetX + 0.95, 2.5, 0.7}, 0.75f, 0.7f, 0.65f);
}

void BoatingSchoolCars::renderWheels(double offsetX)
{
    renderWheel(offsetX - 1.05, 1.45);
    renderWheel(offsetX + 1.05, 1.45);
    renderWheel(offsetX - 1.05, -1.45);
    renderWheel(offsetX + 1.05, -1.45);
}

void BoatingSchoolCars::renderWheel(double x, double z)
{
    glPushMatrix();
    glTranslated(x, WHEEL_R, z);
    glRotated(wheelAngle_ * 57.2958, 1, 0, 0);

    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.08f, 0.08f, 0.08f);
    Helper::fillFace(wheelRing_);
    std::vector<Vector3> reversed(wheelRing_.rbegin(), wheelRing_.rend());
    for (auto& p : reversed) p.z = -0.14;
    Helper::fillFace(reversed);
    glColor3f(1.0f, 1.0f, 1.0f);
    if (oldTexture) glEnable(GL_TEXTURE_2D); else glDisable(GL_TEXTURE_2D);

    glPopMatrix();
}

void BoatingSchoolCars::calculatePoints()
{
    hullPoints_ = {
        {-1.1, 0.4, 2.2}, {1.1, 0.4, 2.2}, {1.25, 1.05, 1.2}, {1.25, 1.3, -1.8},
        {0.9, 1.4, -2.4}, {-0.9, 1.4, -2.4}, {-1.25, 1.3, -1.8}, {-1.25, 1.05, 1.2}};

    wheelRing_.clear();
    for (int i = 0; i < WHEEL_SEGMENTS; ++i) {
        double a = i * 2.0 * PI / WHEEL_SEGMENTS;
        wheelRing_.push_back({std::cos(a) * WHEEL_R, std::sin(a) * WHEEL_R, 0.14});
    }
}
