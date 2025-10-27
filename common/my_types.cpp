#include "my_types.h"

Matrix32 Matrix32::Translation(float tx, float ty)
{
    Matrix32 mat;

    mat.dx = tx;
    mat.dy = ty;

    return mat;
}

Matrix32 Matrix32::Scale(float sx, float sy)
{

    Matrix32 mat;

    mat.m11 = sx;
    mat.m22 = sy;

    return mat;
}

Matrix32 Matrix32::Rotation(float angleRad)
{
    Matrix32 mat;

    float cosA = cosf(angleRad);
    float sinA = sinf(angleRad);

    mat.m11 = cosA;
    mat.m12 = sinA;

    mat.m21 = -sinA;
    mat.m22 = cosA;

    return mat;
}

Matrix32 Matrix32::operator*(const Matrix32& other) const
{
    Matrix32 mat;

    mat.m11 = m11 * other.m11 + m12 * other.m21;
    mat.m12 = m11 * other.m12 + m12 * other.m22;

    mat.m21 = m21 * other.m11 + m22 * other.m21;
    mat.m22 = m21 * other.m12 + m22 * other.m22;

    mat.dx = dx * other.m11 + dy * other.m21 + other.dx;
    mat.dy = dx * other.m12 + dy * other.m22 + other.dy;

    return mat;
}

Vector2D Matrix32::transformVector(const Vector2D& vec) const
{
    return {
        vec.x * m11 + vec.y * m21 + dx,
        vec.x * m12 + vec.y * m22 + dy
    };
}
