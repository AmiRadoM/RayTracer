#pragma once

#include "vec3.h"

struct Sphere
{
    Vec3 center;
    float radius;

    Sphere() : center(Vec3(0, 0, 0)), radius(1) {}
    Sphere(Vec3 center, float radius) : center(center), radius(radius) {}
};