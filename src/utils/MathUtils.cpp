#include <cmath>
#include <GL/gl.h>
#include <cstdlib>
#include "utils/MathUtils.h"

Vector3 Vector3::copyWithX(GLdouble nx) const
{
    return Vector3{nx,y,z};
}
Vector3 Vector3::copyWithY(GLdouble ny) const
{
    return Vector3{x,ny,z};
}
Vector3 Vector3::copyWithZ(GLdouble nz) const
{
    return Vector3{x,y,nz};
}

Vector3 Vector3::operator+(const Vector3 &other) const
{
    return {x + other.x, y + other.y, z + other.z};
}

bool Vector3::operator==(const Vector3& other) const {
    return (x == other.x && y == other.y && z == other.z);
}

Vector3 Vector3::operator*(GLdouble scalar) const {
    return {x * scalar, y * scalar, z * scalar};
}

Vector3 Vector3::operator-(const Vector3& other) const {
    return {x - other.x, y - other.y, z - other.z};
}

GLdouble Vector3::length() const {
    return std::sqrt((x * x) + (y * y) + (z * z));
}

Vector3 Vector3::normalized() const {
    GLdouble len = length();
    if (len == 0.0) return Vector3{0.0, 0.0, 0.0};
    return Vector3{x / len, y / len, z / len};
}

GLdouble Vector3::dot(const Vector3& other) const {
    return (x * other.x) + (y * other.y) + (z * other.z);
}

Vector3 Vector3::cross(const Vector3& other) const {
    return {
        (y * other.z) - (z * other.y),
        (z * other.x) - (x * other.z),
        (x * other.y) - (y * other.x)
    };
}

Vector3 Vector3::zero() {
    return {0.0, 0.0, 0.0};
}

Vector3 operator*(GLdouble scalar, const Vector3& v) {
    return v * scalar;
}

Vector3 constructVector3(const Vector3& a, const Vector3& b) {
    return {b.x - a.x, b.y - a.y, b.z - a.z};
}

GLdouble randomRange(GLdouble minVal, GLdouble maxVal) {
    GLdouble scale = static_cast<GLdouble>(std::rand()) / RAND_MAX;
    return minVal + (scale * (maxVal - minVal));
}

Vector3 getRandomWaypoint(const Vector3& tankMin, const Vector3& tankMax, GLdouble margin) {
    return Vector3{
        randomRange(tankMin.x + margin, tankMax.x - margin),
        randomRange(tankMin.y + margin, tankMax.y - margin),
        randomRange(tankMin.z + margin, tankMax.z - margin)
    };
}