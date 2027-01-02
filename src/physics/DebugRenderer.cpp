#include "physics/DebugRenderer.h"

#include <GL/gl.h>
#include <algorithm>
#include <cmath>
#include <variant>

#include "physics/ColliderWorldGeometry.h"

namespace
{
constexpr int CIRCLE_SEGMENTS = 24;

void vertex(const Vector3& point)
{
    glVertex3d(point.x, point.y, point.z);
}

void drawBoxEdges(const Vector3 corners[8])
{
    static constexpr int edges[12][2] = {
        {0, 1}, {1, 2}, {2, 3}, {3, 0},
        {4, 5}, {5, 6}, {6, 7}, {7, 4},
        {0, 4}, {1, 5}, {2, 6}, {3, 7}
    };

    glBegin(GL_LINES);
    for (const auto& edge : edges)
    {
        vertex(corners[edge[0]]);
        vertex(corners[edge[1]]);
    }
    glEnd();
}

void drawAABB(const AABBGeometry& box)
{
    const Vector3& c = box.center;
    const Vector3& h = box.halfExtents;
    Vector3 corners[8] = {
        {c.x - h.x, c.y - h.y, c.z - h.z},
        {c.x + h.x, c.y - h.y, c.z - h.z},
        {c.x + h.x, c.y - h.y, c.z + h.z},
        {c.x - h.x, c.y - h.y, c.z + h.z},
        {c.x - h.x, c.y + h.y, c.z - h.z},
        {c.x + h.x, c.y + h.y, c.z - h.z},
        {c.x + h.x, c.y + h.y, c.z + h.z},
        {c.x - h.x, c.y + h.y, c.z + h.z}
    };
    drawBoxEdges(corners);
}

void drawOBB(const OBBGeometry& box)
{
    const Vector3 x = box.axisX * box.halfExtents.x;
    const Vector3 y = box.axisY * box.halfExtents.y;
    const Vector3 z = box.axisZ * box.halfExtents.z;
    Vector3 corners[8] = {
        box.center - x - y - z,
        box.center + x - y - z,
        box.center + x - y + z,
        box.center - x - y + z,
        box.center - x + y - z,
        box.center + x + y - z,
        box.center + x + y + z,
        box.center - x + y + z
    };
    drawBoxEdges(corners);
}

void drawCircle(const Vector3& center, const Vector3& axisU,
                const Vector3& axisV, double radius)
{
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < CIRCLE_SEGMENTS; ++i)
    {
        const double angle = 2.0 * PI * static_cast<double>(i) /
                             static_cast<double>(CIRCLE_SEGMENTS);
        vertex(center + axisU * (std::cos(angle) * radius) +
               axisV * (std::sin(angle) * radius));
    }
    glEnd();
}

void drawSphere(const SphereGeometry& sphere)
{
    const Vector3 x{1.0, 0.0, 0.0};
    const Vector3 y{0.0, 1.0, 0.0};
    const Vector3 z{0.0, 0.0, 1.0};
    drawCircle(sphere.center, x, y, sphere.radius);
    drawCircle(sphere.center, x, z, sphere.radius);
    drawCircle(sphere.center, y, z, sphere.radius);
}

void drawCapsule(const CapsuleGeometry& capsule)
{
    const Vector3 segment = capsule.pointB - capsule.pointA;
    const double segmentLength = segment.length();
    const Vector3 axis = segmentLength > 1e-8
        ? segment * (1.0 / segmentLength)
        : Vector3{0.0, 1.0, 0.0};

    const Vector3 reference = std::abs(axis.y) < 0.9
        ? Vector3{0.0, 1.0, 0.0}
        : Vector3{1.0, 0.0, 0.0};
    const Vector3 u = axis.cross(reference).normalized();
    const Vector3 v = axis.cross(u).normalized();

    // Circular boundaries at the ends of the cylindrical section.
    drawCircle(capsule.pointA, u, v, capsule.radius);
    drawCircle(capsule.pointB, u, v, capsule.radius);

    // Longitudinal lines around the cylindrical section.
    glBegin(GL_LINES);
    for (int i = 0; i < 8; ++i)
    {
        const double angle = 2.0 * PI * static_cast<double>(i) / 8.0;
        const Vector3 radial = u * std::cos(angle) + v * std::sin(angle);
        vertex(capsule.pointA + radial * capsule.radius);
        vertex(capsule.pointB + radial * capsule.radius);
    }
    glEnd();

    // Draw latitude rings over both hemispherical caps.
    for (int ring = 1; ring <= 4; ++ring)
    {
        const double angle = (PI * 0.5) * static_cast<double>(ring) / 4.0;
        const double ringRadius = capsule.radius * std::cos(angle);
        const double axialOffset = capsule.radius * std::sin(angle);
        drawCircle(capsule.pointA - axis * axialOffset, u, v, ringRadius);
        drawCircle(capsule.pointB + axis * axialOffset, u, v, ringRadius);
    }

    // Meridian curves make the hemispherical caps readable from any view.
    glBegin(GL_LINES);
    for (int i = 0; i < 8; ++i)
    {
        const double angle = 2.0 * PI * static_cast<double>(i) / 8.0;
        const Vector3 radial = u * std::cos(angle) + v * std::sin(angle);
        for (int step = 0; step < 4; ++step)
        {
            const double a0 = (PI * 0.5) * static_cast<double>(step) / 4.0;
            const double a1 = (PI * 0.5) * static_cast<double>(step + 1) / 4.0;
            vertex(capsule.pointA - axis * (capsule.radius * std::sin(a0)) +
                   radial * (capsule.radius * std::cos(a0)));
            vertex(capsule.pointA - axis * (capsule.radius * std::sin(a1)) +
                   radial * (capsule.radius * std::cos(a1)));
            vertex(capsule.pointB + axis * (capsule.radius * std::sin(a0)) +
                   radial * (capsule.radius * std::cos(a0)));
            vertex(capsule.pointB + axis * (capsule.radius * std::sin(a1)) +
                   radial * (capsule.radius * std::cos(a1)));
        }
    }
    glEnd();
}
}

void DebugRenderer::renderCollider(
    const Collider& collider,
    const ColliderTransform& transform,
    float red,
    float green,
    float blue)
{
    if (!collider.isEnabled())
        return;

    const ColliderWorldGeometry geometry = collider.calculateWorldGeometry(transform);

    const GLboolean lightingWasEnabled = glIsEnabled(GL_LIGHTING);
    const GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);
    const GLboolean blendWasEnabled = glIsEnabled(GL_BLEND);

    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
    glColor3f(red, green, blue);
    glLineWidth(2.0f);

    if (const auto* aabb = std::get_if<AABBGeometry>(&geometry))
        drawAABB(*aabb);
    else if (const auto* obb = std::get_if<OBBGeometry>(&geometry))
        drawOBB(*obb);
    else if (const auto* sphere = std::get_if<SphereGeometry>(&geometry))
        drawSphere(*sphere);
    else if (const auto* capsule = std::get_if<CapsuleGeometry>(&geometry))
        drawCapsule(*capsule);

    glLineWidth(1.0f);
    if (lightingWasEnabled) glEnable(GL_LIGHTING);
    if (textureWasEnabled) glEnable(GL_TEXTURE_2D);
    if (blendWasEnabled) glEnable(GL_BLEND);
}
