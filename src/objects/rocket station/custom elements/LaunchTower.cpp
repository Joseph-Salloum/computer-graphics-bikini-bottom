#include "objects/rocket station/custom elements/LaunchTower.h"

LaunchTower::LaunchTower()
    : height(0), sections(0), width(0), depth(0)
{
}

LaunchTower::LaunchTower(double height, int sections, double width, double depth)
    : height(height), sections(sections), width(width), depth(depth)
{
    calculatePoints();
}

void LaunchTower::renderModel()
{
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);

    renderPoles();

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}

void LaunchTower::renderPoles()
{
    for (int i = 0; i < POLE_SIDES; i++)
    {
        glColor3f(POLE_COLOR[0] * SHADES[i], POLE_COLOR[1] * SHADES[i], POLE_COLOR[2] * SHADES[i]);

        for (const std::vector<Vector3>& face : poleFaces[i])
            Helper::fillFace(face);
    }
}

void LaunchTower::calculatePoints()
{
    double x = width / 2.0;
    double z = depth / 2.0;
    double corners[CORNERS][2] = {{-x, z}, {x, z}, {x, -z}, {-x, -z}};

    for (const auto& corner : corners)
        addPole({corner[0], 0.0, corner[1]}, {corner[0], height, corner[1]}, LEG_THICKNESS);

    double sectionHeight = height / sections;

    for (int i = 0; i < sections; i++)
    {
        double bottom = i * sectionHeight;
        double top = bottom + sectionHeight;

        for (int j = 0; j < CORNERS; j++)
        {
            int next = (j + 1) % CORNERS;

            Vector3 bottomA = {corners[j][0], bottom, corners[j][1]};
            Vector3 bottomB = {corners[next][0], bottom, corners[next][1]};
            Vector3 topA = {corners[j][0], top, corners[j][1]};
            Vector3 topB = {corners[next][0], top, corners[next][1]};

            addPole(topA, topB, RING_THICKNESS);
            addPole(bottomA, topB, BRACE_THICKNESS);
            addPole(bottomB, topA, BRACE_THICKNESS);
        }
    }
}

void LaunchTower::addPole(const Vector3& a, const Vector3& b, double thickness)
{
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    double dz = b.z - a.z;
    double length = std::hypot(dx, dy, dz);
    dx /= length;
    dy /= length;
    dz /= length;

    bool vertical = std::abs(dy) > 0.99;
    double sx = vertical ? 0.0 : -dz;
    double sy = vertical ? dz : 0.0;
    double sz = vertical ? -dy : dx;
    double sideLength = std::hypot(sx, sy, sz);
    sx /= sideLength;
    sy /= sideLength;
    sz /= sideLength;

    double tx = dy * sz - dz * sy;
    double ty = dz * sx - dx * sz;
    double tz = dx * sy - dy * sx;

    Vector3 offsets[POLE_SIDES];

    for (int i = 0; i < POLE_SIDES; i++)
    {
        double angle = 2.0 * PI * i / POLE_SIDES;
        double c = std::cos(angle) * thickness / 2.0;
        double s = std::sin(angle) * thickness / 2.0;

        offsets[i] = {sx * c + tx * s, sy * c + ty * s, sz * c + tz * s};
    }

    for (int i = 0; i < POLE_SIDES; i++)
    {
        const Vector3& first = offsets[i];
        const Vector3& second = offsets[(i + 1) % POLE_SIDES];

        poleFaces[i].push_back({
            {a.x + first.x, a.y + first.y, a.z + first.z},
            {a.x + second.x, a.y + second.y, a.z + second.z},
            {b.x + second.x, b.y + second.y, b.z + second.z},
            {b.x + first.x, b.y + first.y, b.z + first.z}
        });
    }
}