#pragma once

#include "vec3.h"

struct Camera
{
    Vec3 position;
    Vec3 direction;

    Camera() : position(Vec3(0, 0, 0)), direction(Vec3(0, 0, 1)) {}
};