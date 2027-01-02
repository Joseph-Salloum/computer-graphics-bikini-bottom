#include "objects/driving school/BoatingSchoolFence.h"

BoatingSchoolFence::BoatingSchoolFence()
{
    calculatePoints();
}

void BoatingSchoolFence::loadTextures()
{
    signTexture_ = LoadTexture("assets/textures/driving school/BSsign.png");
}

void BoatingSchoolFence::renderModel()
{
    renderFencePanels();
    renderPosts();
    renderSign();
}

void BoatingSchoolFence::drawBox(const Vector3 &mn, const Vector3 &mx, float r, float g, float b)
{
    std::vector<Vector3> c = {
        {mn.x, mn.y, mn.z}, {mx.x, mn.y, mn.z}, {mx.x, mn.y, mx.z}, {mn.x, mn.y, mx.z}, {mn.x, mx.y, mn.z}, {mx.x, mx.y, mn.z}, {mx.x, mx.y, mx.z}, {mn.x, mx.y, mx.z}};

    glColor3f(r, g, b);
    Helper::fillFace({c[4], c[5], c[6], c[7]});
    Helper::fillFace({c[0], c[3], c[2], c[1]});
    Helper::fillFace({c[0], c[1], c[5], c[4]});
    Helper::fillFace({c[2], c[3], c[7], c[6]});
    Helper::fillFace({c[0], c[4], c[7], c[3]});
    Helper::fillFace({c[1], c[2], c[6], c[5]});
    glColor3f(1.0f, 1.0f, 1.0f);
}

void BoatingSchoolFence::renderPanel(const Vector3 &a, const Vector3 &b, const Vector3 &c, const Vector3 &d)
{
    std::vector<Vector3> face = {a, b, c, d};
    // Diamond chain-link: subdivided grid drawn as thin solid lines of quads.
    // Keeps the panel reading as mesh without needing a texture at all.
    const int COLS = 22;
    const int ROWS = 4;

    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);
    glColor3f(0.55f, 0.58f, 0.6f);

    auto lerp = [](const Vector3 &from, const Vector3 &to, double t)
    {
        return Vector3{from.x + (to.x - from.x) * t,
                       from.y + (to.y - from.y) * t,
                       from.z + (to.z - from.z) * t};
    };

    for (int i = 0; i < COLS; ++i)
    {
        double t0 = static_cast<double>(i) / COLS;
        double t1 = static_cast<double>(i + 1) / COLS;
        Vector3 bottom0 = lerp(a, b, t0);
        Vector3 bottom1 = lerp(a, b, t1);
        Vector3 top0 = lerp(d, c, t0);
        Vector3 top1 = lerp(d, c, t1);
        for (int j = 0; j < ROWS; ++j)
        {
            double s0 = static_cast<double>(j) / ROWS;
            double s1 = static_cast<double>(j + 1) / ROWS;
            Vector3 p00 = lerp(bottom0, top0, s0);
            Vector3 p10 = lerp(bottom1, top1, s0);
            Vector3 p11 = lerp(bottom1, top1, s1);
            Vector3 p01 = lerp(bottom0, top0, s1);
            if ((i + j) % 2 == 0)
                Helper::fillFace({p00, p10, p11, p01});
        }
    }

    glColor3f(1.0f, 1.0f, 1.0f);
    if (oldTexture)
        glEnable(GL_TEXTURE_2D);
    else
        glDisable(GL_TEXTURE_2D);
    (void)face;
}

void BoatingSchoolFence::renderFencePanels()
{
    double hw = FENCE_WIDTH / 2.0;
    double hd = FENCE_DEPTH / 2.0;
    double gateHalf = SIGN_WIDTH / 2.0 + 0.6;
    double h = FENCE_HEIGHT;

    // Front (+Z) with entrance gap, back, left, right
    renderPanel({-hw, 0, hd}, {-gateHalf, 0, hd}, {-gateHalf, h, hd}, {-hw, h, hd});
    renderPanel({gateHalf, 0, hd}, {hw, 0, hd}, {hw, h, hd}, {gateHalf, h, hd});
    renderPanel({hw, 0, -hd}, {-hw, 0, -hd}, {-hw, h, -hd}, {hw, h, -hd});
    renderPanel({-hw, 0, -hd}, {-hw, 0, hd}, {-hw, h, hd}, {-hw, h, -hd});
    renderPanel({hw, 0, hd}, {hw, 0, -hd}, {hw, h, -hd}, {hw, h, hd});
}

void BoatingSchoolFence::renderPosts()
{
    double hw = FENCE_WIDTH / 2.0;
    double hd = FENCE_DEPTH / 2.0;

    for (double x : {-hw, hw})
        for (double z : {-hd, hd})
            drawBox({x - 0.12, 0, z - 0.12}, {x + 0.12, FENCE_HEIGHT + 0.2, z + 0.12}, 0.35f, 0.35f, 0.38f);

    double gx = SIGN_WIDTH / 2.0 + 0.6;
    for (double sx : {-gx, gx})
    {
        drawBox({sx - 0.45, 0, hd - 0.45}, {sx + 0.45, POST_HEIGHT, hd + 0.45}, 0.45f, 0.32f, 0.2f);
        drawBox({sx - 0.55, POST_HEIGHT, hd - 0.55}, {sx + 0.55, POST_HEIGHT + 0.25, hd + 0.55}, 0.45f, 0.32f, 0.2f);
        renderAnchor(sx, POST_HEIGHT + 0.25, hd, 1.0);
    }
}

void BoatingSchoolFence::renderSign()
{
    double z = FENCE_DEPTH / 2.0 + 0.15;
    double backZ = z - 0.18;

    // Front surface
    glColor3f(1.0f, 1.0f, 1.0f);

    for (size_t i = 0; i < signPoints_.size(); ++i)
    {
        size_t next = (i + 1) % signPoints_.size();

        Vector3 center = signCenter_;
        Vector3 a = signPoints_[i];
        Vector3 b = signPoints_[next];

        center.z = z;
        a.z = z;
        b.z = z;

        std::vector<Vector3> face = {center, a, b};

        std::vector<std::pair<float, float>> textureCoords = {
            signCenterUV_,
            signTextureCoords_[i],
            signTextureCoords_[next]};

        Helper::fillFace(face, textureCoords, signTexture_);
    }

    // Back surface
    glColor3f(0.4f, 0.68f, 0.27f);

    for (size_t i = 0; i < signPoints_.size(); ++i)
    {
        size_t next = (i + 1) % signPoints_.size();

        Vector3 center = signCenter_;
        Vector3 a = signPoints_[i];
        Vector3 b = signPoints_[next];

        center.z = backZ;
        a.z = backZ;
        b.z = backZ;

        Helper::fillFace({center, b, a});
    }

    // Side thickness
    glColor3f(0.35f, 0.60f, 0.23f);

    for (size_t i = 0; i < signPoints_.size(); ++i)
    {
        size_t next = (i + 1) % signPoints_.size();

        Vector3 frontA = signPoints_[i];
        Vector3 frontB = signPoints_[next];

        Vector3 backA = frontA;
        Vector3 backB = frontB;

        frontA.z = z;
        frontB.z = z;
        backA.z = backZ;
        backB.z = backZ;

        Helper::fillFace({frontA, frontB, backB, backA});
    }

    glColor3f(1.0f, 1.0f, 1.0f);
}

void BoatingSchoolFence::renderAnchor(double x, double y, double z, double s)
{
    float r = 0.2f, g = 0.22f, b = 0.28f;
    double w = 0.09 * s;

    drawBox({x - w, y, z - w}, {x + w, y + 1.5 * s, z + w}, r, g, b);                           // shaft
    drawBox({x - 0.65 * s, y + 1.15 * s, z - w}, {x + 0.65 * s, y + 1.31 * s, z + w}, r, g, b); // crossbar
    drawBox({x - 0.22 * s, y + 1.5 * s, z - w}, {x + 0.22 * s, y + 1.9 * s, z + w}, r, g, b);   // top ring
    drawBox({x - 0.85 * s, y + 0.05 * s, z - w}, {x - 0.1 * s, y + 0.55 * s, z + w}, r, g, b);  // left arm
    drawBox({x + 0.1 * s, y + 0.05 * s, z - w}, {x + 0.85 * s, y + 0.55 * s, z + w}, r, g, b);  // right arm
    drawBox({x - 1.05 * s, y + 0.45 * s, z - w}, {x - 0.6 * s, y + 0.75 * s, z + w}, r, g, b);  // left fluke
    drawBox({x + 0.6 * s, y + 0.45 * s, z - w}, {x + 1.05 * s, y + 0.75 * s, z + w}, r, g, b);  // right fluke
}

void BoatingSchoolFence::calculatePoints()
{
    double yBottom = POST_HEIGHT - SIGN_HEIGHT;

    signPoints_ = {
        {-2.50, 0.15, 0.0},
        {-2.30, 0.05, 0.0},
        {-1.85, 0.00, 0.0},
        {-1.30, -0.02, 0.0},
        {-0.75, -0.04, 0.0},
        {0.00, -0.06, 0.0},
        {0.75, -0.04, 0.0},
        {1.30, -0.02, 0.0},
        {1.85, 0.00, 0.0},
        {2.30, 0.05, 0.0},
        {2.50, 0.15, 0.0},
        {2.50, 1.90, 0.0},
        {2.35, 2.25, 0.0},
        {2.05, 2.50, 0.0},
        {1.65, 2.75, 0.0},
        {1.15, 2.98, 0.0},
        {0.65, 3.15, 0.0},
        {0.50, 3.35, 0.0},
        {0.35, 3.40, 0.0},
        {0.20, 3.35, 0.0},
        {0.15, 3.15, 0.0},
        {0.05, 3.02, 0.0},
        {-0.15, 2.98, 0.0},
        {-0.35, 3.02, 0.0},
        {-0.45, 3.15, 0.0},
        {-0.50, 3.35, 0.0},
        {-0.65, 3.40, 0.0},
        {-1.15, 3.20, 0.0},
        {-1.65, 2.95, 0.0},
        {-2.05, 2.65, 0.0},
        {-2.35, 2.30, 0.0},
        {-2.50, 1.90, 0.0}};

    // Position the sign above the posts
    for (Vector3 &point : signPoints_)
    {
        point.y += yBottom;
    }

    signTextureCoords_.clear();

    for (const Vector3 &point : signPoints_)
    {
        signTextureCoords_.push_back({static_cast<float>((point.x + SIGN_WIDTH / 2.0) / SIGN_WIDTH),
                                      static_cast<float>(1.0 - (point.y - yBottom) / SIGN_HEIGHT)-0.07});
    }

    signCenter_ = {0.0, yBottom + 1.65, 0.0};

    signCenterUV_ = {
        0.5f,
        static_cast<float>(1.0 - (signCenter_.y - yBottom) / SIGN_HEIGHT -0.07)};
}
