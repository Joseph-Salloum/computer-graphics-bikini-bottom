#include "objects/port/Submarine.h"

Submarine::Submarine(double width, double radius, bool wfins = true, bool wportholes = true, bool wpropellers = true)
    : width(width), radius(radius), propellerAngle(0.0), texture(0), wfins(wfins), wportholes(wportholes), wpropellers(wpropellers)
{
    calculatePoints();
}

void Submarine::update(double deltaTime)
{
    propellerAngle = std::fmod(propellerAngle + SPIN_SPEED * deltaTime, 360.0);
}

void Submarine::loadTextures()
{
    texture = LoadTexture("assets/textures/brick 2.jpg");
}

void Submarine::passTextures(unsigned int t)
{
    texture = t;
}

void Submarine::renderModel()
{
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);

    glEnable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f);

    renderSurface(hull);
    renderSurface(tower);
    renderSurface(mast);
    renderSurface(head);
        if(wfins)
    renderFins();

    glDisable(GL_TEXTURE_2D);
        if(wportholes)
    renderPortholes();
        if(wpropellers)
    renderPropeller();

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}

void Submarine::renderSurface(const Surface& surface)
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

void Submarine::renderFins()
{
    for (const std::vector<Vector3>& face : finFaces)
    {
        std::vector<std::pair<float, float>> textureCoords;

        for (const Vector3& point : face)
        {
            double u = (point.x / width - FIN_BACK_X) / (FIN_FRONT_X - FIN_BACK_X);
            double v = (std::abs(point.y) + std::abs(point.z)) / (FIN_TOP * radius);

            textureCoords.push_back({static_cast<float>(u), static_cast<float>(v)});
        }

        Helper::fillFace(face, textureCoords, texture);
    }
}

void Submarine::renderPortholes()
{
    renderFaces(frameFaces, FRAME_COLOR);
    renderFaces(glassFaces, GLASS_COLOR);
    renderFaces(shineFaces, SHINE_COLOR);
}

void Submarine::renderPropeller()
{
    glPushMatrix();
    glRotated(propellerAngle, 1.0, 0.0, 0.0);

    for (const std::vector<Vector3>& ring : hub.rings)
    {
        glColor3fv(FRAME_COLOR);
        Helper::fillFace(ring);
    }

    for (int j = 0; j < SEGMENTS; j++)
        Helper::fillFace({hub.rings[0][j], hub.rings[0][j + 1],
                          hub.rings[1][j + 1], hub.rings[1][j]});

    renderFaces(bladeFaces, FRAME_COLOR);

    glPopMatrix();
}

void Submarine::renderFaces(const std::vector<std::vector<Vector3>>& faces, const float* color)
{
    glColor3fv(color);

    for (const std::vector<Vector3>& face : faces)
        Helper::fillFace(face);
}

void Submarine::calculatePoints()
{
    calculateHull();
    calculateTower();
    calculatePeriscope();
    calculateFins();
    calculatePortholes();
    calculatePropeller();
}

void Submarine::calculateHull()
{
    for (const auto& station : HULL_PROFILE)
        hull.rings.push_back(createRingX(station[0] * width, 0.0, station[1] * radius));

    calculateTextureCoords(hull);
}

void Submarine::calculateTower()
{
    for (const auto& level : TOWER_PROFILE)
        tower.rings.push_back(createRingY(TOWER_X * width, level[0] * radius,
                                          level[1] * TOWER_HALF_LENGTH * width,
                                          level[1] * TOWER_HALF_DEPTH * radius));

    calculateTextureCoords(tower);
}

void Submarine::calculatePeriscope()
{
    double x = TOWER_X * width;
    double mastRadius = MAST_RADIUS * radius;

    mast.rings = {
        createRingY(x, MAST_BOTTOM * radius, mastRadius, mastRadius),
        createRingY(x, MAST_TOP * radius, mastRadius, mastRadius)
    };

    double back = x - HEAD_RADIUS * radius;
    double front = x + HEAD_LENGTH * radius;
    double y = MAST_TOP * radius;

    head.rings = {
        createRingX(back, y, 0.0),
        createRingX(back, y, HEAD_RADIUS * radius),
        createRingX(front, y, HEAD_RADIUS * radius),
        createRingX(front, y, 0.0)
    };

    calculateTextureCoords(mast);
    calculateTextureCoords(head);

    glassFaces.push_back(createDisc(0.0, 0.0, 0.0, HEAD_RADIUS * radius * 0.7));

    for (Vector3& point : glassFaces.back())
        point = {front + LAYER_GAP * radius, y + point.y, point.x};
}

void Submarine::calculateFins()
{
    double back = FIN_BACK_X * width;
    double front = FIN_FRONT_X * width;
    double tip = FIN_TIP_X * width;

    for (double side : {-1.0, 1.0})
    {
        double root = side * FIN_ROOT * radius;
        double shoulder = side * FIN_SHOULDER * radius;
        double top = side * FIN_TOP * radius;

        finFaces.push_back({{back, root, 0.0}, {front, shoulder, 0.0}, {tip, top, 0.0}, {back, top, 0.0}});
        finFaces.push_back({{back, 0.0, root}, {front, 0.0, shoulder}, {tip, 0.0, top}, {back, 0.0, top}});
    }
}

void Submarine::calculatePortholes()
{
    for (double ratio : PORTHOLE_XS)
    {
        double x = ratio * width;
        double surfaceZ = hullRadiusAt(ratio);

        for (double side : {-1.0, 1.0})
        {
            double inner = side * surfaceZ * PORTHOLE_INNER;
            double outer = side * surfaceZ * PORTHOLE_OUTER;
            double gap = side * LAYER_GAP * radius;

            std::vector<Vector3> back = createDisc(x, 0.0, inner, PORTHOLE_RADIUS * radius);
            std::vector<Vector3> front = createDisc(x, 0.0, outer, PORTHOLE_RADIUS * radius);

            for (int j = 0; j < SEGMENTS; j++)
            {
                int next = (j + 1) % SEGMENTS;
                frameFaces.push_back({back[j], back[next], front[next], front[j]});
            }

            frameFaces.push_back(front);
            glassFaces.push_back(createDisc(x, 0.0, outer + gap, GLASS_RADIUS * radius));
            shineFaces.push_back(createDisc(x - side * SHINE_OFFSET * radius, SHINE_OFFSET * radius,
                                            outer + 2.0 * gap, SHINE_RADIUS * radius));
        }
    }
}

void Submarine::calculatePropeller()
{
    double tail = -width / 2.0;

    hub.rings = {
        createRingX(tail - HUB_BACK * radius, 0.0, HUB_RADIUS * radius),
        createRingX(tail + HUB_FRONT * radius, 0.0, HUB_RADIUS * radius)
    };

    for (int i = 0; i < BLADE_COUNT; i++)
    {
        double turn = 2.0 * PI * i / BLADE_COUNT;
        std::vector<Vector3> blade;

        for (int j = 0; j < SEGMENTS; j++)
        {
            double angle = 2.0 * PI * j / SEGMENTS;
            double along = (BLADE_CENTER + BLADE_HALF_LENGTH * std::cos(angle)) * radius;
            double across = BLADE_HALF_WIDTH * std::sin(angle) * radius;

            blade.push_back({tail - PROPELLER_OFFSET * radius,
                             along * std::cos(turn) - across * std::sin(turn),
                             along * std::sin(turn) + across * std::cos(turn)});
        }

        bladeFaces.push_back(blade);
    }
}

std::vector<Vector3> Submarine::createRingX(double x, double y, double ringRadius) const
{
    std::vector<Vector3> ring;

    for (int j = 0; j <= SEGMENTS; j++)
    {
        double angle = 2.0 * PI * j / SEGMENTS;
        ring.push_back({x, y + ringRadius * std::cos(angle), ringRadius * std::sin(angle)});
    }

    return ring;
}

std::vector<Vector3> Submarine::createRingY(double x, double y, double radiusX, double radiusZ) const
{
    std::vector<Vector3> ring;

    for (int j = 0; j <= SEGMENTS; j++)
    {
        double angle = 2.0 * PI * j / SEGMENTS;
        ring.push_back({x + radiusX * std::cos(angle), y, radiusZ * std::sin(angle)});
    }

    return ring;
}

std::vector<Vector3> Submarine::createDisc(double x, double y, double z, double discRadius) const
{
    std::vector<Vector3> disc;

    for (int j = 0; j < SEGMENTS; j++)
    {
        double angle = 2.0 * PI * j / SEGMENTS;
        disc.push_back({x + discRadius * std::cos(angle), y + discRadius * std::sin(angle), z});
    }

    return disc;
}

void Submarine::calculateTextureCoords(Surface& surface) const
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

double Submarine::hullRadiusAt(double x) const
{
    for (int i = 1; i < HULL_COUNT; i++)
    {
        if (x <= HULL_PROFILE[i][0])
        {
            double t = (x - HULL_PROFILE[i - 1][0]) / (HULL_PROFILE[i][0] - HULL_PROFILE[i - 1][0]);

            return radius * (HULL_PROFILE[i - 1][1] + t * (HULL_PROFILE[i][1] - HULL_PROFILE[i - 1][1]));
        }
    }

    return 0.0;
}