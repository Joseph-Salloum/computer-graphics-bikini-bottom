#include "objects/rocket station/custom elements/LaunchTowerArm.h"

LaunchTowerArm::LaunchTowerArm(double distance, double gripRadius, int side)
    : distance(distance), gripRadius(gripRadius), side(side)
{
    calculateNodes();
    calculateArm();
}

void LaunchTowerArm::calculateNodes()
{
    double straightLength = distance + STRAIGHT_EXTRA * gripRadius;
    double x = 0.0;
    double z = side * gripRadius;

    for (int i = 0; i <= STRAIGHT_SECTIONS; i++)
    {
        x = straightLength * i / STRAIGHT_SECTIONS;
        nodes.push_back({x, 0.0, z});
    }

    for (int i = 0; i < BENT_SECTIONS; i++)
    {
        double angle = BEND_ANGLES[i] * PI / 180.0;
        double length = BEND_LENGTHS[i] * gripRadius;

        x += length * std::cos(angle);
        z -= side * length * std::sin(angle);
        nodes.push_back({x, 0.0, z});
    }
}

void LaunchTowerArm::calculateArm()
{
    double half = ARM_HEIGHT / 2.0;

    for (size_t i = 0; i < nodes.size(); i++)
    {
        Vector3 bottom = nodes[i].copyWithY(-half);
        Vector3 top = nodes[i].copyWithY(half);

        addPole(bottom, top, BRACE_THICKNESS);

        if (i + 1 == nodes.size())
            break;

        Vector3 nextBottom = nodes[i + 1].copyWithY(-half);
        Vector3 nextTop = nodes[i + 1].copyWithY(half);

        addPole(bottom, nextBottom, RING_THICKNESS);
        addPole(top, nextTop, RING_THICKNESS);
        addPole(bottom, nextTop, BRACE_THICKNESS);
        addPole(top, nextBottom, BRACE_THICKNESS);
    }
}