#pragma once

#include "Gfx.h"

constexpr double PI = 3.14159265358979323846;
constexpr double DEG2RAD = PI / 180.0;

struct Vector3 {
    GLdouble 
        x = 0.0,
        y = 0.0,
        z = 0.0;

    Vector3 copyWithX(GLdouble nx) const;
    Vector3 copyWithY(GLdouble ny) const;
    Vector3 copyWithZ(GLdouble nz) const;
    Vector3 operator+(const Vector3& other) const;
    bool operator==(const Vector3& other) const;
    Vector3 operator*(GLdouble scalar) const;
    Vector3 operator-(const Vector3& other) const;

    GLdouble length() const;
    Vector3 normalized() const;
    GLdouble dot(const Vector3& other) const;
    Vector3 cross(const Vector3& other) const;

    static Vector3 zero();
};

Vector3 operator*(GLdouble scalar, const Vector3& v);
Vector3 constructVector3(const Vector3& a, const Vector3& b);

GLdouble randomRange(GLdouble minVal, GLdouble maxVal);
Vector3 getRandomWaypoint(const Vector3& tankMin, const Vector3& tankMax, GLdouble margin = 0.5);


