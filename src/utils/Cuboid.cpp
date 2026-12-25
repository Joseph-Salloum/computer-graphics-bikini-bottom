#include "../../include/utils/Cuboid.h"

Cuboid::Cuboid()
    : center(Vector3{0, 0, 0.5}), rotZ(0), width(2), height(2), depth(2) {}

Cuboid::Cuboid(float width, float height, float depth, Vector3 center)
    : center(center), rotZ(0), width(width), height(height), depth(depth) {}

Cuboid::Cuboid(float diameter, Vector3 center)
    : center(center), rotZ(0), width(diameter), height(diameter), depth(diameter) {}

void Cuboid::translate(float dx, float dy, float dz)
{
    center.x += dx;
    center.y += dy;
    center.z += dz;
}

void Cuboid::rotateZ(float degrees)
{
    const float radians = degrees * static_cast<float>(M_PI) / 180.0f;
    const float cosine = std::cos(radians);
    const float sine = std::sin(radians);

    const float oldX = center.x;
    const float oldY = center.y;

    center.x = oldX * cosine - oldY * sine;
    center.y = oldX * sine + oldY * cosine;
    rotZ += degrees;
}

void Cuboid::draw() const
{
    draw(Color());
}

void Cuboid::draw(const Color& color) const
{
    glDisable(GL_TEXTURE_2D);
    glColor3f(color.r, color.g, color.b);

    glPushMatrix();
    glTranslatef(center.x, center.y, center.z);
    glRotatef(rotZ, 0.0f, 0.0f, 1.0f);

    const float x0 = -width / 2, x1 = width / 2;
    const float y0 = -height / 2, y1 = height / 2;
    const float z0 = -depth / 2, z1 = depth / 2;

    glBegin(GL_QUADS);

    glNormal3f(0, 0, 1);
    glVertex3f(x0, y0, z1);
    glVertex3f(x1, y0, z1);
    glVertex3f(x1, y1, z1);
    glVertex3f(x0, y1, z1);

    glNormal3f(0, 0, -1);
    glVertex3f(x1, y0, z0);
    glVertex3f(x0, y0, z0);
    glVertex3f(x0, y1, z0);
    glVertex3f(x1, y1, z0);

    glNormal3f(-1, 0, 0);
    glVertex3f(x0, y0, z0);
    glVertex3f(x0, y0, z1);
    glVertex3f(x0, y1, z1);
    glVertex3f(x0, y1, z0);

    glNormal3f(1, 0, 0);
    glVertex3f(x1, y0, z1);
    glVertex3f(x1, y0, z0);
    glVertex3f(x1, y1, z0);
    glVertex3f(x1, y1, z1);

    glNormal3f(0, 1, 0);
    glVertex3f(x0, y1, z1);
    glVertex3f(x1, y1, z1);
    glVertex3f(x1, y1, z0);
    glVertex3f(x0, y1, z0);

    glNormal3f(0, -1, 0);
    glVertex3f(x0, y0, z0);
    glVertex3f(x1, y0, z0);
    glVertex3f(x1, y0, z1);
    glVertex3f(x0, y0, z1);

    glEnd();
    glPopMatrix();
}

void Cuboid::draw(unsigned int woodTexture, float scale) const
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, woodTexture);

    glPushMatrix();
    glTranslatef(center.x, center.y, center.z);
    glRotatef(rotZ, 0.0f, 0.0f, 1.0f);

    const float x0 = -width / 2, x1 = width / 2;
    const float y0 = -height / 2, y1 = height / 2;
    const float z0 = -depth / 2, z1 = depth / 2;

    glBegin(GL_QUADS);

    glNormal3f(0, 0, 1);
    glTexCoord2d(0, 0);
    glVertex3f(x0, y0, z1);
    glTexCoord2d(width/scale, 0);
    glVertex3f(x1, y0, z1);
    glTexCoord2d(width/scale, height/scale);
    glVertex3f(x1, y1, z1);
    glTexCoord2d(0, height/scale);
    glVertex3f(x0, y1, z1);

    glNormal3f(0, 0, -1);
    glTexCoord2d(0, 0);
    glVertex3f(x1, y0, z0);
    glTexCoord2d(width/scale, 0);
    glVertex3f(x0, y0, z0);
    glTexCoord2d(width/scale, height/scale);
    glVertex3f(x0, y1, z0);
    glTexCoord2d(0, height/scale);
    glVertex3f(x1, y1, z0);

    glNormal3f(-1, 0, 0);
    glTexCoord2d(0, 0);
    glVertex3f(x0, y0, z0);
    glTexCoord2d(depth/scale, 0);
    glVertex3f(x0, y0, z1);
    glTexCoord2d(depth/scale, height/scale);
    glVertex3f(x0, y1, z1);
    glTexCoord2d(0, height/scale);
    glVertex3f(x0, y1, z0);

    glNormal3f(1, 0, 0);
    glTexCoord2d(0, 0);
    glVertex3f(x1, y0, z1);
    glTexCoord2d(depth/scale, 0);
    glVertex3f(x1, y0, z0);
    glTexCoord2d(depth/scale, height/scale);
    glVertex3f(x1, y1, z0);
    glTexCoord2d(0, height/scale);
    glVertex3f(x1, y1, z1);

    glNormal3f(0, 1, 0);
    glTexCoord2d(0, 0);
    glVertex3f(x0, y1, z1);
    glTexCoord2d(width/scale, 0);
    glVertex3f(x1, y1, z1);
    glTexCoord2d(width/scale, depth/scale);
    glVertex3f(x1, y1, z0);
    glTexCoord2d(0, depth/scale);
    glVertex3f(x0, y1, z0);

    glNormal3f(0, -1, 0);
    glTexCoord2d(0, 0);
    glVertex3f(x0, y0, z0);
    glTexCoord2d(width/scale, 0);
    glVertex3f(x1, y0, z0);
    glTexCoord2d(width/scale, depth/scale);
    glVertex3f(x1, y0, z1);
    glTexCoord2d(0, depth/scale);
    glVertex3f(x0, y0, z1);

    glEnd();
    glPopMatrix();
    glDisable(GL_TEXTURE_2D);
}


static Vector3 getRotatedPoint(const Cuboid &cuboid, float localX, float localY)
{
    const float radians = cuboid.rotZ * static_cast<float>(M_PI) / 180.0f;
    const float cosine = std::cos(radians);
    const float sine = std::sin(radians);

    return Vector3{
        cuboid.center.x + localX * cosine - localY * sine,
        cuboid.center.y + localX * sine + localY * cosine,
        cuboid.center.z + cuboid.depth / 2};
}

Vector3 Cuboid::getTopLeftFacingVer()
{
    return getRotatedPoint(*this, -width / 2, height / 2);
}

Vector3 Cuboid::getTopRightFacingVer()
{
    return getRotatedPoint(*this, width / 2, height / 2);
}

Vector3 Cuboid::getMidLeftFacingVer(float ratio)
{
    ratio = std::max(std::min(ratio, 1.0f), 0.0f);
    return getRotatedPoint(*this, -width / 2, -height / 2 + height * ratio);
}

Vector3 Cuboid::getMidRightFacingVer(float ratio)
{
    ratio = std::max(std::min(ratio, 1.0f), 0.0f);
    return getRotatedPoint(*this, width / 2, -height / 2 + height * ratio);
}

void Cuboid::drawSkybox(unsigned int front, unsigned int back, unsigned int left, unsigned int right, unsigned int top, unsigned int bottom) const {
    // Save the current OpenGL settings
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

    // FRONT (+Z)
    glBindTexture(GL_TEXTURE_2D, front);

    glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(x0, y0, z1);
        glTexCoord2f(1, 0); glVertex3f(x1, y0, z1);
        glTexCoord2f(1, 1); glVertex3f(x1, y1, z1);
        glTexCoord2f(0, 1); glVertex3f(x0, y1, z1);
    glEnd();

    // BACK (-Z)
    glBindTexture(GL_TEXTURE_2D, back);

    glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(x1, y0, z0);
        glTexCoord2f(1, 0); glVertex3f(x0, y0, z0);
        glTexCoord2f(1, 1); glVertex3f(x0, y1, z0);
        glTexCoord2f(0, 1); glVertex3f(x1, y1, z0);
    glEnd();

    // LEFT (-X)
    glBindTexture(GL_TEXTURE_2D, left);

    glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(x0, y0, z0);
        glTexCoord2f(1, 0); glVertex3f(x0, y0, z1);
        glTexCoord2f(1, 1); glVertex3f(x0, y1, z1);
        glTexCoord2f(0, 1); glVertex3f(x0, y1, z0);
    glEnd();

    // RIGHT (+X)
    glBindTexture(GL_TEXTURE_2D, right);

    glBegin(GL_QUADS);
        glTexCoord2f(0, 0); glVertex3f(x1, y0, z1);
        glTexCoord2f(1, 0); glVertex3f(x1, y0, z0);
        glTexCoord2f(1, 1); glVertex3f(x1, y1, z0);
        glTexCoord2f(0, 1); glVertex3f(x1, y1, z1);
    glEnd();

    // TOP (+Y)
    glBindTexture(GL_TEXTURE_2D, top);

    glBegin(GL_QUADS);
        glTexCoord2f(1, 0); glVertex3f(x0, y1, z1);
        glTexCoord2f(1, 1); glVertex3f(x1, y1, z1);
        glTexCoord2f(0, 1); glVertex3f(x1, y1, z0);
        glTexCoord2f(0, 0); glVertex3f(x0, y1, z0);
    glEnd();

    // BOTTOM (-Y)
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