#include "objects/shared/Car.h"

Car::Car(bool hasWheels)
    : hasWheels(hasWheels)
{
    calculatePoints();
    addTag("movable");
}

void Car::update(double deltatime){
}
void Car::loadTextures(){
}

void Car::renderModel()
{
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);

    renderSection(frontPoints, frontMiddlePoints);
    renderSection(frontMiddlePoints, backMiddlePoints);
    renderSection(backMiddlePoints, backPoints);
    renderBack();

    if (hasWheels)
    {
        renderWheel(FRONT_WHEEL_X, FRONT_WHEEL_Z);
        renderWheel(FRONT_WHEEL_X, -FRONT_WHEEL_Z);
        renderWheel(BACK_WHEEL_X, BACK_WHEEL_Z);
        renderWheel(BACK_WHEEL_X, -BACK_WHEEL_Z);
    }

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}

void Car::renderSection(const std::vector<Vector3>& a, const std::vector<Vector3>& b)
{
    int size = std::min(a.size(),b.size()) - 1;
    for (int i = 0; i < size; i++)
    {

        glColor3fv(i < 1 ? WHITE : RED);
        Helper::fillFace({a[i + 1], b[i + 1], b[i], a[i]});
        Helper::fillFace({
            a[i + 1].copyWithZ(-a[i + 1].z),
            b[i + 1].copyWithZ(-b[i + 1].z),
            b[i].copyWithZ(-b[i].z),
            a[i].copyWithZ(-a[i].z),
        });
    }
}

void Car::renderBack()
{
    Vector3 top = backPoints[TOP];
    Vector3 line = backPoints[LINE];
    Vector3 keel = backPoints[KEEL];

    glColor3fv(WHITE);
    Helper::fillFace({line, line.copyWithZ(-line.z), top.copyWithZ(-top.z), top});

    glColor3fv(RED);
    Helper::fillFace({keel, line.copyWithZ(-line.z), line});
}

void Car::renderWheel(double x, double z)
{
    double nearZ = z - WHEEL_WIDTH / 2.0;
    double farZ = z + WHEEL_WIDTH / 2.0;

    std::vector<Vector3> nearFace;
    std::vector<Vector3> farFace;

    for (int i = 0; i < WHEEL_SEGMENTS; i++)
    {
        Vector3 point = wheelPoints[i];
        Vector3 next = wheelPoints[(i + 1) % WHEEL_SEGMENTS];
        Vector3 reversed = wheelPoints[WHEEL_SEGMENTS - 1 - i];

        glColor3fv(TIRE);
        Helper::fillFace({
            {x + point.x, WHEEL_Y + point.y, nearZ},
            {x + next.x, WHEEL_Y + next.y, nearZ},
            {x + next.x, WHEEL_Y + next.y, farZ},
            {x + point.x, WHEEL_Y + point.y, farZ}
        });

        farFace.push_back({x + point.x, WHEEL_Y + point.y, farZ});
        nearFace.push_back({x + reversed.x, WHEEL_Y + reversed.y, nearZ});
    }

    glColor3fv(HUB);
    Helper::fillFace(farFace);
    Helper::fillFace(nearFace);
}

void Car::calculatePoints()
{
    frontPoints = {{-3.50, 1.46, 0.00}, {-2.70, 0.44, 0.00}, {-2.30, 0.20, 0.00}};
    frontMiddlePoints = {{-1.66, 1.23, 0.95}, {-1.66, 0.35, 0.80}, {-1.66, 0.02, 0.00}};
    backMiddlePoints = {{0.88, 0.98, 1.20}, {0.88, 0.29, 1.08}, {0.88, 0.00, 0.00}};
    backPoints = {{3.50, 0.88, 1.10}, {3.50, 0.29, 1.00}, {3.50, 0.11, 0.00}};

    for (int i = 0; i < WHEEL_SEGMENTS; i++)
    {
        double angle = 2.0 * PI * i / WHEEL_SEGMENTS;
        wheelPoints.push_back({WHEEL_RADIUS * std::cos(angle), WHEEL_RADIUS * std::sin(angle), 0.0});
    }
}