#include<cmath>
#include<algorithm>
#include "my_math.h"

float DotProduct(const Vector2D& a, const Vector2D& b)
{
    return a.x * b.x + a.y * b.y;
}

float CrossProduct(const Vector2D& a, const Vector2D& b)
{
    return a.x * b.y - a.y * b.x;
}

Vector2D AddVectors(const Vector2D& a, const Vector2D& b)
{
    return { a.x + b.x, a.y + b.y };
}

Vector2D SubtractVectors(const Vector2D& a, const Vector2D& b)
{
    return { a.x - b.x, a.y - b.y };
}

Vector2D MultiplyVectors(const Vector2D& a, const Vector2D& b)
{
    return { a.x * b.x, a.y * b.y };
}

Vector2D ScaleVector(const Vector2D& a, float scalar)
{
    return { a.x * scalar, a.y * scalar };
}

float MagnitudeVector(const Vector2D& a)
{
    return std::sqrtf(a.x * a.x + a.y * a.y);
}


Vector2D NormalizeVector(const Vector2D& a)
{
    const float length = MagnitudeVector(a);
    if (length == 0) return { 0,0 };

    return { a.x / length, a.y / length };
}

float Clamp(float value, float min, float max)
{
    return m_min(m_max(value, min), max);
}

bool AlmostEqualNumber(float a, float b)
{
    return std::abs(a - b) < EPSILON;
}

bool AlmostEqualVector(const Vector2D& a, const Vector2D& b)
{
    return DistanceSquaredVector(a, b) < EPSILON * EPSILON;
}

float DistanceSquaredVector(const Vector2D& a, const Vector2D& b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;

    return dx * dx + dy * dy;
}

float DistanceVector(const Vector2D& a, const Vector2D& b)
{
    return std::sqrtf(DistanceSquaredVector(a, b));
}

float LengthSquaredVector(const Vector2D& a)
{
    return a.x * a.x + a.y * a.y;
}

float LengthVector(const Vector2D& a)
{
    return std::sqrtf(LengthSquaredVector(a));
}

Vector2D LerpVec(const Vector2D& a, const Vector2D& b, float t)
{
    return {
        a.x * (1.0f - t) + b.x * t,
        a.y * (1.0f - t) + b.y * t
    };
}
