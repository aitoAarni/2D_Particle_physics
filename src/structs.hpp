#pragma once
#include <iostream>

struct WindowSize
{
    int width = 1920;
    int height = 1080;
};

enum class Direction
{
    Top,
    Right,
    Bottom,
    Left,
    Undefined
};

struct Vector
{
    float x;
    float y;

    Vector operator-(const Vector &other) const
    {
        return {x - other.x, y - other.y};
    }

    Vector operator+(const Vector &other) const
    {
        return {x + other.x, y + other.y};
    }

    float operator*(const Vector &other) const
    {
        return x * other.x + y * other.y;
    }

    Vector operator*(const float scalar) const
    {
        return {x * scalar, y * scalar};
    }

    Vector operator-() const
    {
        return {-x, -y};
    }
};

std::ostream &operator<<(std::ostream &os, Vector vec)
{
    return os << "x: " << vec.x << ", y: " << vec.y;
}

struct Args {
    long max_ticks {0};
    long tick_rate {144};
};