#include "../../../../include/objects/houses/rock house/RockHouse.h"


RockHouse::RockHouse()
{
}

void RockHouse::loadTextures()
{
    rockTexture = LoadTexture("assets/textures/houses/rock.jpeg");
}

void RockHouse::update(double deltaTime)
{
    (void)deltaTime;
}

void RockHouse::renderModel()
{
    GLUquadric* sphere = gluNewQuadric();

    gluQuadricNormals(sphere, GLU_SMOOTH);
    gluQuadricTexture(sphere, GL_TRUE);

    if (rockTexture != 0)
    {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, rockTexture);
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    else
    {
        glDisable(GL_TEXTURE_2D);
        glColor3f(0.45f, 0.25f, 0.12f);
    }

    gluSphere(sphere, 15.0, 30, 30);

    gluDeleteQuadric(sphere);

    glDisable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f);

    renderAntenna();
}

void RockHouse::renderAntenna()
{
    glColor3f(0.6f, 0.48f, 0.1f);

    const double antennaBase = 15.0;
    const double antennaTop = 20.0;
    const double poleLength = 6.0;
    const double thickness = 0.2;

    // Vertical pole
    drawTriangularPrism(
        {0, antennaBase, 0},
        {0, antennaTop, 0},
        thickness
    );

    // Main horizontal pole
    drawTriangularPrism(
        {-poleLength / 2.0, antennaTop , 0},
        {poleLength / 2.0, antennaTop , 0},
        thickness
    );

    // Four additional parallel horizontal poles
    for (int i = 0; i < 4; i++)
    {
        drawTriangularPrism(
            {(poleLength)*(i/3.0-1.0/2) , antennaTop + 0.5, -poleLength / 2.0 },
            {(poleLength)*(i/3.0-1.0/2) , antennaTop - 0.5, poleLength / 2.0},
            thickness
        );
    }
}

void RockHouse::drawTriangularPrism(
    const Vector3& start,
    const Vector3& end,
    double thickness
)
{
    // Direction of the pole
    double dx = end.x - start.x;
    double dy = end.y - start.y;
    double dz = end.z - start.z;

    double length = sqrt(dx * dx + dy * dy + dz * dz);

    if (length == 0)
        return;

    dx /= length;
    dy /= length;
    dz /= length;

    // Two perpendicular vectors for the triangular cross-section
    Vector3 u = {-dy, dx, 0};

    double uLength = sqrt(u.x * u.x + u.y * u.y + u.z * u.z);

    if (uLength < 0.0001)
        u = {1, 0, 0};
    else
    {
        u.x /= uLength;
        u.y /= uLength;
        u.z /= uLength;
    }

    Vector3 v = {
        dy * u.z - dz * u.y,
        dz * u.x - dx * u.z,
        dx * u.y - dy * u.x
    };

    // Three vertices at each end
    Vector3 startPoints[3];
    Vector3 endPoints[3];

    for (int i = 0; i < 3; i++)
    {
        double angle = 2.0 * 3.14159265358979323846 * i / 3.0;

        double offsetU = thickness * cos(angle);
        double offsetV = thickness * sin(angle);

        startPoints[i] = {
            start.x + offsetU * u.x + offsetV * v.x,
            start.y + offsetU * u.y + offsetV * v.y,
            start.z + offsetU * u.z + offsetV * v.z
        };

        endPoints[i] = {
            end.x + offsetU * u.x + offsetV * v.x,
            end.y + offsetU * u.y + offsetV * v.y,
            end.z + offsetU * u.z + offsetV * v.z
        };
    }

    // Triangular end faces
    Helper::fillFace({
        startPoints[0],
        startPoints[1],
        startPoints[2]
    });

    Helper::fillFace({
        endPoints[2],
        endPoints[1],
        endPoints[0]
    });

    // Three rectangular side faces
    for (int i = 0; i < 3; i++)
    {
        int next = (i + 1) % 3;

        Helper::fillFace({
            startPoints[i],
            startPoints[next],
            endPoints[next],
            endPoints[i]
        });
    }
}
