#include "objects/driving school/BoatingSchoolLighthouse.h"

BoatingSchoolLighthouse::BoatingSchoolLighthouse()
{
    calculatePoints();
}

void BoatingSchoolLighthouse::loadTextures()
{
}

void BoatingSchoolLighthouse::renderModel()
{
    renderTower();
    renderLampRoom();
    renderRoof();
}

void BoatingSchoolLighthouse::drawBox(const Vector3& mn, const Vector3& mx, float r, float g, float b)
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

void BoatingSchoolLighthouse::renderTower()
{
    // Rocky base flare
    drawBox({-RADIUS_BOTTOM - 0.3, 0, -RADIUS_BOTTOM - 0.3},
            {RADIUS_BOTTOM + 0.3, 0.35, RADIUS_BOTTOM + 0.3}, 0.5f, 0.48f, 0.45f);

    // Red lower half
    glColor3f(0.8f, 0.2f, 0.18f);
    for (int i = 0; i < SEGMENTS; ++i) {
        int j = (i + 1) % SEGMENTS;
        Helper::fillFace({bottomRing_[i], bottomRing_[j], redTopRing_[j], redTopRing_[i]});
    }
    // White upper half
    glColor3f(0.95f, 0.95f, 0.93f);
    for (int i = 0; i < SEGMENTS; ++i) {
        int j = (i + 1) % SEGMENTS;
        Helper::fillFace({redTopRing_[i], redTopRing_[j], whiteTopRing_[j], whiteTopRing_[i]});
    }
    glColor3f(1.0f, 1.0f, 1.0f);
}

void BoatingSchoolLighthouse::renderLampRoom()
{
    double lampY = RED_HEIGHT + WHITE_HEIGHT;

    // Gallery platform under the lamp room
    drawBox({-RADIUS_TOP - 0.25, lampY - 0.15, -RADIUS_TOP - 0.25},
            {RADIUS_TOP + 0.25, lampY, RADIUS_TOP + 0.25}, 0.25f, 0.25f, 0.28f);

    // Glass lamp room: blended, texture-capable state saved and restored
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.65f, 0.9f, 0.95f, 0.35f);
    for (int i = 0; i < SEGMENTS; ++i) {
        int j = (i + 1) % SEGMENTS;
        Helper::fillFace({lampRing_[i], lampRing_[j],
                          lampRing_[j].copyWithY(lampY + LAMP_HEIGHT),
                          lampRing_[i].copyWithY(lampY + LAMP_HEIGHT)});
    }
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glDisable(GL_BLEND);
    if (oldTexture) glEnable(GL_TEXTURE_2D); else glDisable(GL_TEXTURE_2D);

    // Warm lamp bulb disc inside
    glColor3f(1.0f, 0.9f, 0.55f);
    Helper::fillFace(lampRing_);
    glColor3f(1.0f, 1.0f, 1.0f);
}

void BoatingSchoolLighthouse::renderRoof()
{
    double roofBaseY = RED_HEIGHT + WHITE_HEIGHT + LAMP_HEIGHT;
    double roofTopY = roofBaseY + 1.1;
    Vector3 apex{0, roofTopY, 0};

    glColor3f(0.45f, 0.3f, 0.2f);
    for (int i = 0; i < SEGMENTS; ++i) {
        int j = (i + 1) % SEGMENTS;
        Vector3 a = roofRing_[i];
        Vector3 b = roofRing_[j];
        Helper::fillFace({a, b, apex});
    }
    glColor3f(1.0f, 1.0f, 1.0f);

    // Gold finial
    drawBox({-0.18, roofTopY, -0.18}, {0.18, roofTopY + 0.35, 0.18}, 0.8f, 0.65f, 0.2f);
}

void BoatingSchoolLighthouse::calculatePoints()
{
    bottomRing_.clear();
    redTopRing_.clear();
    whiteTopRing_.clear();
    lampRing_.clear();
    roofRing_.clear();

    double rMid = (RADIUS_BOTTOM + RADIUS_TOP) / 2.0;

    for (int i = 0; i < SEGMENTS; ++i) {
        double a = i * 2.0 * PI / SEGMENTS;
        double c = std::cos(a);
        double s = std::sin(a);

        bottomRing_.push_back({c * RADIUS_BOTTOM, 0, s * RADIUS_BOTTOM});
        redTopRing_.push_back({c * rMid, RED_HEIGHT, s * rMid});
        whiteTopRing_.push_back({c * RADIUS_TOP, RED_HEIGHT + WHITE_HEIGHT, s * RADIUS_TOP});
        lampRing_.push_back({c * (RADIUS_TOP - 0.25), RED_HEIGHT + WHITE_HEIGHT, s * (RADIUS_TOP - 0.25)});
        roofRing_.push_back({c * (RADIUS_TOP + 0.15),
                             RED_HEIGHT + WHITE_HEIGHT + LAMP_HEIGHT,
                             s * (RADIUS_TOP + 0.15)});
    }
}
