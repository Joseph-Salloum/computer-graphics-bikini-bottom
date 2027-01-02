#include "../../include/utils/Cuboid.h"

namespace {
    using Face = std::vector<Vector3>;
    using UV = std::vector<std::pair<float, float>>;

    UV createUV(float width, float height) {
        (void)width; (void)height;
        return {
            {0, 1},
            {1, 1},
            {1, 0},
            {0, 0}
        };
    }

    Vector3 getRotatedPoint(const Cuboid& cuboid, float localX, float localY) {
        float radians = cuboid.rotZ * PI / 180.0f;
        float cosine = std::cos(radians);
        float sine = std::sin(radians);

        return {
            cuboid.center.x + localX * cosine - localY * sine,
            cuboid.center.y + localX * sine + localY * cosine,
            cuboid.center.z + cuboid.depth / 2.0f
        };
    }
}

Cuboid::Cuboid()
    : center(Vector3{0, 0, 0.5}), rotZ(0), width(2), height(2), depth(2) {}

Cuboid::Cuboid(float width, float height, float depth)
    : center(Vector3{0, 0, 0}), rotZ(0), width(width), height(height), depth(depth) {}

Cuboid::Cuboid(float width, float height, float depth, Vector3 center)
    : center(center), rotZ(0), width(width), height(height), depth(depth) {}

Cuboid::Cuboid(float diameter, Vector3 center)
    : center(center), rotZ(0), width(diameter), height(diameter), depth(diameter) {}

Cuboid::Cuboid(const Color& color)
    : center(Vector3{0, 0, 0}), rotZ(0), width(1), height(1), depth(1), color(color), hasColor(true) {}

Cuboid::Cuboid(float width, float height, float depth, const Color& color)
    : center(Vector3{0, 0, 0}), rotZ(0), width(width), height(height), depth(depth), color(color), hasColor(true) {}

Cuboid::Cuboid(float diameter, const Color& color)
    : center(Vector3{0, 0, 0}), rotZ(0), width(diameter), height(diameter), depth(diameter), color(color), hasColor(true) {}

Cuboid::Cuboid(float width, float height, float depth, Vector3 center, const Color& color)
    : center(center), rotZ(0), width(width), height(height), depth(depth), color(color), hasColor(true) {}

void Cuboid::passtexture(unsigned int tex)
{
    texture = tex;
    hasTexture = true;
}

void Cuboid::update(double deltaTime)
{
    (void)deltaTime;
}

void Cuboid::renderModel()
{
    if (hasTexture && texture != 0)
        draw(texture);
    else if (hasColor)
        draw(color);
    else
        draw();
}

void Cuboid::translate(float dx, float dy, float dz)
{
    center.x += dx;
    center.y += dy;
    center.z += dz;
}

void Cuboid::rotateZ(float degrees)
{
    const float radians = degrees * PI / 180.0f;
    const float cosine = std::cos(radians);
    const float sine = std::sin(radians);

    const float oldX = center.x;
    const float oldY = center.y;

    center.x = oldX * cosine - oldY * sine;
    center.y = oldX * sine + oldY * cosine;

    rotZ += degrees;
}

Vector3 Cuboid::getTopLeftFacingVer() {
    return getRotatedPoint(*this, -width / 2.0f, height / 2.0f);
}

Vector3 Cuboid::getTopRightFacingVer() {
    return getRotatedPoint(*this, width / 2.0f, height / 2.0f);
}

Vector3 Cuboid::getMidLeftFacingVer(float ratio) {
    ratio = std::clamp(ratio, 0.0f, 1.0f);

    return getRotatedPoint(
        *this,
        -width / 2.0f,
        -height / 2.0f + height * ratio
    );
}

Vector3 Cuboid::getMidRightFacingVer(float ratio) {
    ratio = std::clamp(ratio, 0.0f, 1.0f);

    return getRotatedPoint(
        *this,
        width / 2.0f,
        -height / 2.0f + height * ratio
    );
}

void Cuboid::draw() const {
    draw(Color());
}

void Cuboid::draw(const Color& color) const {
    float x0 = -width / 2.0f;
    float x1 =  width / 2.0f;

    float y0 = -height / 2.0f;
    float y1 =  height / 2.0f;

    float z0 = -depth / 2.0f;
    float z1 =  depth / 2.0f;

    std::vector<Face> faces = {
        {{x0, y0, z1}, {x1, y0, z1}, {x1, y1, z1}, {x0, y1, z1}},
        {{x1, y0, z0}, {x0, y0, z0}, {x0, y1, z0}, {x1, y1, z0}},
        {{x0, y0, z0}, {x0, y0, z1}, {x0, y1, z1}, {x0, y1, z0}},
        {{x1, y0, z1}, {x1, y0, z0}, {x1, y1, z0}, {x1, y1, z1}},
        {{x0, y1, z1}, {x1, y1, z1}, {x1, y1, z0}, {x0, y1, z0}},
        {{x0, y0, z0}, {x1, y0, z0}, {x1, y0, z1}, {x0, y0, z1}}
    };

    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);

    glDisable(GL_TEXTURE_2D);
    glColor3f(color.r, color.g, color.b);

    glPushMatrix();

    glTranslatef(center.x, center.y, center.z);
    glRotatef(rotZ, 0.0f, 0.0f, 1.0f);

    for (const Face& face : faces) {
        Helper::fillFace(face);
    }

    glPopMatrix();
    glPopAttrib();
}

void Cuboid::draw(unsigned int texture) const {
    float x0 = -width / 2.0f;
    float x1 =  width / 2.0f;

    float y0 = -height / 2.0f;
    float y1 =  height / 2.0f;

    float z0 = -depth / 2.0f;
    float z1 =  depth / 2.0f;

    std::vector<Face> faces = {
        {{x0, y0, z1}, {x1, y0, z1}, {x1, y1, z1}, {x0, y1, z1}},
        {{x1, y0, z0}, {x0, y0, z0}, {x0, y1, z0}, {x1, y1, z0}},
        {{x0, y0, z0}, {x0, y0, z1}, {x0, y1, z1}, {x0, y1, z0}},
        {{x1, y0, z1}, {x1, y0, z0}, {x1, y1, z0}, {x1, y1, z1}},
        {{x0, y1, z1}, {x1, y1, z1}, {x1, y1, z0}, {x0, y1, z0}},
        {{x0, y0, z0}, {x1, y0, z0}, {x1, y0, z1}, {x0, y0, z1}}
    };

    float frontMax = std::max(width, height);
    float sideMax = std::max(depth, height);
    float topMax = std::max(width, depth);

    std::vector<UV> textureCoords = {
        createUV(width / frontMax, height / frontMax),
        createUV(width / frontMax, height / frontMax),
        createUV(depth / sideMax, height / sideMax),
        createUV(depth / sideMax, height / sideMax),
        createUV(width / topMax, depth / topMax),
        createUV(width / topMax, depth / topMax)
    };

    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);

    glColor3f(1.0f, 1.0f, 1.0f);

    glPushMatrix();

    glTranslatef(center.x, center.y, center.z);
    glRotatef(rotZ, 0.0f, 0.0f, 1.0f);

    for (size_t i = 0; i < faces.size(); i++) {
        Helper::fillFace(faces[i], textureCoords[i], texture);
    }

    glPopMatrix();
    glPopAttrib();
}

void Cuboid::drawSkybox(unsigned int front, unsigned int back, unsigned int left, unsigned int right, unsigned int top, unsigned int bottom) const {
    glPushAttrib(GL_ALL_ATTRIB_BITS);

    glDisable(GL_LIGHTING);
    glDisable(GL_CULL_FACE);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LEQUAL);
    glColor3f(1.0f, 1.0f, 1.0f);

    glPushMatrix();

    glTranslatef(center.x, center.y, center.z);
    glRotatef(rotZ, 0.0f, 0.0f, 1.0f);

    const float x0 = -width / 2;
    const float x1 =  width / 2;

    const float y0 = -height / 2;
    const float y1 =  height / 2;

    const float z0 = -depth / 2;
    const float z1 =  depth / 2;

    glBindTexture(GL_TEXTURE_2D, front);
    glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(x0, y0, z1);
        glTexCoord2f(1, 0); glVertex3f(x1, y0, z1);
        glTexCoord2f(1, 1); glVertex3f(x1, y1, z1);
        glTexCoord2f(0, 1); glVertex3f(x0, y1, z1);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, back);
    glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(x1, y0, z0);
        glTexCoord2f(1, 0); glVertex3f(x0, y0, z0);
        glTexCoord2f(1, 1); glVertex3f(x0, y1, z0);
        glTexCoord2f(0, 1); glVertex3f(x1, y1, z0);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, left);
    glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(x0, y0, z0);
        glTexCoord2f(1, 0); glVertex3f(x0, y0, z1);
        glTexCoord2f(1, 1); glVertex3f(x0, y1, z1);
        glTexCoord2f(0, 1); glVertex3f(x0, y1, z0);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, right);
    glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(x1, y0, z1);
        glTexCoord2f(1, 0); glVertex3f(x1, y0, z0);
        glTexCoord2f(1, 1); glVertex3f(x1, y1, z0);
        glTexCoord2f(0, 1); glVertex3f(x1, y1, z1);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, top);
    glBegin(GL_QUADS);
        glTexCoord2f(1, 0); glVertex3f(x0, y1, z1);
        glTexCoord2f(1, 1); glVertex3f(x1, y1, z1);
        glTexCoord2f(0, 1); glVertex3f(x1, y1, z0);
        glTexCoord2f(0, 0); glVertex3f(x0, y1, z0);
    glEnd();

    glBindTexture(GL_TEXTURE_2D, bottom);
    glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(x0, y0, z0);
        glTexCoord2f(1, 0); glVertex3f(x1, y0, z0);
        glTexCoord2f(1, 1); glVertex3f(x1, y0, z1);
        glTexCoord2f(0, 1); glVertex3f(x0, y0, z1);
    glEnd();

    glPopMatrix();
    glPopAttrib();
}
