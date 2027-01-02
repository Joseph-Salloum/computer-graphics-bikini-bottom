#include "objects/rocket station/custom elements/Rocket.h"
#include "physics/AABBCollider.h"

Rocket::Rocket(double height, double radius)
    : height(height), radius(radius), texture(0)
{
    setCollider(std::make_unique<AABBCollider>(
        Vector3{1.60 * radius, height * 0.5, 1.60 * radius},
        Vector3{0.0, height * 0.5, 0.0}
    ));

    calculatePoints();
}

void Rocket::loadTextures()
{
    texture = LoadTexture("assets/textures/brick 2.jpg");
}

void Rocket::renderModel()
{
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);

    glEnable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f);

    renderSurface(hull);
    renderFins();

    glDisable(GL_TEXTURE_2D);

    renderPortholes();

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}

void Rocket::renderSurface(const Surface& surface)
{
    for (size_t i = 0; i + 1 < surface.rings.size(); i++)
    {
        for (int j = 0; j < SEGMENTS; j++)
        {
            Helper::fillFace(
                {surface.rings[i][j], surface.rings[i][j + 1],
                 surface.rings[i + 1][j + 1], surface.rings[i + 1][j]},
                {{surface.uCoords[j], surface.vCoords[i]},
                 {surface.uCoords[j + 1], surface.vCoords[i]},
                 {surface.uCoords[j + 1], surface.vCoords[i + 1]},
                 {surface.uCoords[j], surface.vCoords[i + 1]}},
                texture);
        }
    }
}

void Rocket::renderFins()
{
    for (const std::vector<Vector3>& face : finFaces)
    {
        std::vector<std::pair<float, float>> textureCoords;

        for (const Vector3& point : face)
        {
            double u = (std::abs(point.x) + std::abs(point.z)) / (FIN_TIP * radius);
            double v = point.y / (FIN_TOP * height);

            textureCoords.push_back({static_cast<float>(u), static_cast<float>(v)});
        }

        Helper::fillFace(face, textureCoords, texture);
    }
}

void Rocket::renderPortholes()
{
    renderFaces(frameFaces, FRAME_COLOR);
    renderFaces(glassFaces, GLASS_COLOR);
    renderFaces(shineFaces, SHINE_COLOR);
}

void Rocket::renderFaces(const std::vector<std::vector<Vector3>>& faces, const float* color)
{
    glColor3fv(color);

    for (const std::vector<Vector3>& face : faces)
        Helper::fillFace(face);
}

void Rocket::calculatePoints()
{
    calculateHull();
    calculateFins();
    calculatePortholes();
}

void Rocket::calculateHull()
{
    for (const auto& station : HULL_PROFILE)
        hull.rings.push_back(createRingY(0.0, station[0] * height,
                                         station[1] * radius, station[1] * radius));

    calculateTextureCoords(hull);
}

void Rocket::calculateFins()
{
    double root = FIN_ROOT * radius;
    double shoulder = FIN_SHOULDER * radius;
    double tip = FIN_TIP * radius;
    double rootY = FIN_ROOT_Y * height;
    double tipY = FIN_TIP_Y * height;
    double top = FIN_TOP * height;

    for (double side : {-1.0, 1.0})
    {
        finFaces.push_back({{side * root, rootY, 0.0}, {side * tip, 0.0, 0.0},
                            {side * tip, tipY, 0.0}, {side * shoulder, top, 0.0}});
        finFaces.push_back({{0.0, rootY, side * root}, {0.0, 0.0, side * tip},
                            {0.0, tipY, side * tip}, {0.0, top, side * shoulder}});
    }
}

void Rocket::calculatePortholes()
{
    double y = PORTHOLE_Y * height;
    double surfaceZ = hullRadiusAt(PORTHOLE_Y);
    double inner = surfaceZ * PORTHOLE_INNER;
    double outer = surfaceZ * PORTHOLE_OUTER;
    double gap = LAYER_GAP * radius;

    std::vector<Vector3> back = createDisc(0.0, y, inner, PORTHOLE_RADIUS * radius);
    std::vector<Vector3> front = createDisc(0.0, y, outer, PORTHOLE_RADIUS * radius);

    for (int j = 0; j < SEGMENTS; j++)
    {
        int next = (j + 1) % SEGMENTS;
        frameFaces.push_back({back[j], back[next], front[next], front[j]});
    }

    frameFaces.push_back(front);
    glassFaces.push_back(createDisc(0.0, y, outer + gap, GLASS_RADIUS * radius));
    shineFaces.push_back(createDisc(-SHINE_OFFSET * radius, y + SHINE_OFFSET * radius,
                                    outer + 2.0 * gap, SHINE_RADIUS * radius));
}

std::vector<Vector3> Rocket::createRingY(double x, double y, double radiusX, double radiusZ) const
{
    std::vector<Vector3> ring;

    for (int j = 0; j <= SEGMENTS; j++)
    {
        double angle = 2.0 * PI * j / SEGMENTS;
        ring.push_back({x + radiusX * std::cos(angle), y, radiusZ * std::sin(angle)});
    }

    return ring;
}

std::vector<Vector3> Rocket::createDisc(double x, double y, double z, double discRadius) const
{
    std::vector<Vector3> disc;

    for (int j = 0; j < SEGMENTS; j++)
    {
        double angle = 2.0 * PI * j / SEGMENTS;
        disc.push_back({x + discRadius * std::cos(angle), y + discRadius * std::sin(angle), z});
    }

    return disc;
}

void Rocket::calculateTextureCoords(Surface& surface) const
{
    auto distance = [](const Vector3& a, const Vector3& b)
    {
        return std::hypot(b.x - a.x, b.y - a.y, b.z - a.z);
    };

    std::vector<double> circumference(1, 0.0);

    for (const std::vector<Vector3>& ring : surface.rings)
    {
        std::vector<double> arc(1, 0.0);

        for (int j = 1; j <= SEGMENTS; j++)
            arc.push_back(arc.back() + distance(ring[j - 1], ring[j]));

        if (arc.back() > circumference.back())
            circumference = arc;
    }

    for (double arc : circumference)
        surface.uCoords.push_back(static_cast<float>(arc / circumference.back()));

    std::vector<double> lengths(1, 0.0);

    for (size_t i = 1; i < surface.rings.size(); i++)
        lengths.push_back(lengths.back() + distance(surface.rings[i - 1][0], surface.rings[i][0]));

    for (double length : lengths)
        surface.vCoords.push_back(static_cast<float>(length / lengths.back()));
}

double Rocket::hullRadiusAt(double y) const
{
    for (int i = 1; i < HULL_COUNT; i++)
    {
        if (y <= HULL_PROFILE[i][0])
        {
            double t = (y - HULL_PROFILE[i - 1][0]) / (HULL_PROFILE[i][0] - HULL_PROFILE[i - 1][0]);

            return radius * (HULL_PROFILE[i - 1][1] + t * (HULL_PROFILE[i][1] - HULL_PROFILE[i - 1][1]));
        }
    }

    return 0.0;
}