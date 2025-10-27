#include "my_math.h"

float DotProduct(const Vector2D& a, const Vector2D& b)
{
    return a.x * b.x + a.y * b.y;
}

float CrossProduct(const Vector2D& a, const Vector2D& b)
{
    return a.x * b.x - a.y * b.y;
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
    return sqrtf(a.x * a.x + a.y * a.y);
}

Vector2D NormalizeVector(const Vector2D& a)
{
    const float len = MagnitudeVector(a);

    if (len == 0) return { 0.0f, 0.0f };

    return { a.x / len, a.y / len};
}

float Clamp(float value, float min, float max)
{
    return m_min(m_max(value, min), max);
}

bool AlmostEqualNumber(float a, float b)
{
    return abs(a - b) < EPSILON;
}

bool AlmostEqualVector(const Vector2D& a, const Vector2D& b)
{
    return DistanceSquaredVector(a, b) < EPSILON * EPSILON;
}

float DistanceSquaredVector(const Vector2D& a, const Vector2D& b)
{
    return 0.0f;
}

float DistanceVector(const Vector2D& a, const Vector2D& b)
{
    return sqrtf(DistanceSquaredVector(a,b));
}

float LengthSquaredVector(const Vector2D& a)
{
    return a.x * a.x + a.y * a.y;
}

float LengthVector(const Vector2D& a)
{
    return sqrtf(LengthSquaredVector(a));
}
