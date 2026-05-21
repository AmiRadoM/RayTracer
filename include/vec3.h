#pragma once

struct Vec3
{
    float x;
    float y;
    float z;

    Vec3() : x(0), y(0), z(0) {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    Vec3 operator+(const Vec3 &other) const
    {
        return {
            x + other.x,
            y + other.y,
            z + other.z};
    }

    Vec3 operator-(const Vec3 &other) const
    {
        return {
            x - other.x,
            y - other.y,
            z - other.z};
    }

    Vec3 operator*(float scalar) const
    {
        return {
            x * scalar,
            y * scalar,
            z * scalar};
    }

    float dot(const Vec3 &other)
    {
        return (x * other.x) + (y * other.y) + (z * other.z);
    }

    float mag()
    {
        return std::sqrtf(x * x + y * y + z * z);
    }

    Vec3 normalize()
    {
        const float magnitude = mag();
        return Vec3(x / magnitude, y / magnitude, z / magnitude);
    }
};