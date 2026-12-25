#include "../../include/utils/Helper.h"

void Helper::drawCircleFacing(Vector3 pivot, float radius, int face){

    glPushMatrix();
    glTranslated(pivot.x,pivot.y,pivot.z);
    glPointSize(5);
    glBegin(GL_POLYGON);
    glNormal3f(0,0,face);
        for(float i = 0 ; i < 2*M_PI ; i += 2*M_PI/20 ){
            glVertex3d(radius*cos(i),radius*sin(i),0);
        }

    glEnd();
    glPopMatrix();
}

void Helper::drawCircleFanFacing(Vector3 pivot, float radius, float height){
    glPushMatrix();
    glTranslated(pivot.x,pivot.y,pivot.z);
    glBegin(GL_TRIANGLE_FAN);

    glVertex3d(0,0,height);
        for(float i = 0 ; i <= 2*M_PI + 2*M_PI/20 ; i += 2*M_PI/20 ){
            glNormal3f(radius*cos(i),radius*sin(i),0);
            glVertex3d(radius*cos(i),radius*sin(i),0);
        }


    glEnd();
    glPopMatrix();
}

void Helper::fillFace(const std::vector<Vector3>& points)
{
    if (points.size() < 3)
        return;

    float nx = 0.0f;
    float ny = 0.0f;
    float nz = 0.0f;

    for (std::size_t i = 0; i < points.size(); ++i)
    {
        const Vector3& current = points[i];
        const Vector3& next = points[(i + 1) % points.size()];

        nx += (current.y - next.y) * (current.z + next.z);
        ny += (current.z - next.z) * (current.x + next.x);
        nz += (current.x - next.x) * (current.y + next.y);
    }

    const float normalLength = std::sqrt(nx * nx + ny * ny + nz * nz);
    if (normalLength <= std::numeric_limits<float>::epsilon())
        return;

    nx /= normalLength;
    ny /= normalLength;
    nz /= normalLength;

    glNormal3f(nx, ny, nz);
    glBegin(GL_POLYGON);
    for (const Vector3& Vector3 : points)
        glVertex3f(Vector3.x, Vector3.y, Vector3.z);
    glEnd();
}

void Helper::fillFace(const std::vector<Vector3>& points,
                      const std::vector<std::pair<float, float>>& textureCoords,
                      unsigned int texture)
{
    if (points.size() < 3 || points.size() != textureCoords.size())
        return;

    float nx = 0.0f;
    float ny = 0.0f;
    float nz = 0.0f;

    for (std::size_t i = 0; i < points.size(); ++i)
    {
        const Vector3& current = points[i];
        const Vector3& next = points[(i + 1) % points.size()];

        nx += (current.y - next.y) * (current.z + next.z);
        ny += (current.z - next.z) * (current.x + next.x);
        nz += (current.x - next.x) * (current.y + next.y);
    }

    const float normalLength = std::sqrt(nx * nx + ny * ny + nz * nz);
    if (normalLength <= std::numeric_limits<float>::epsilon())
        return;

    nx /= normalLength;
    ny /= normalLength;
    nz /= normalLength;

    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    glColor3f(1.0f, 1.0f, 1.0f);
    glNormal3f(nx, ny, nz);
    glBegin(GL_POLYGON);
    for (std::size_t i = 0; i < points.size(); ++i)
    {
        glTexCoord2f(textureCoords[i].first, textureCoords[i].second);
        glVertex3f(points[i].x, points[i].y, points[i].z);
    }
    glEnd();
    glPopAttrib();
}