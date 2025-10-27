#include "my_types.h"

//MATRIX32 CLASS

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



//TRANSFORM CLASS

Transform::Transform(Vector2D position, Vector2D scale, float angleDEG) :
    position(position), scale(scale)
{
    angleRAD = angleDEG * (LOCAL_PI / 180.0f);
}

vector<Vector2D> Transform::TransformVertices(const vector<Vector2D>& localVertices)
{
    vector<Vector2D> transformed;

    float cosA = cos(angleRAD);
    float sinA = sin(angleRAD);

    for (int i = 0; i < localVertices.size(); i++)
    {
        Vector2D rotated = {
            localVertices[i].x * cosA - localVertices[i].y * sinA,
            localVertices[i].x * sinA + localVertices[i].y * cosA
        };

        transformed.push_back({
            position.x + rotated.x,
            position.y + rotated.y
            });
    }

    return transformed;
}

void Transform::SetAngleDEG(float angle)
{
    angleRAD = angle * (LOCAL_PI / 180.0f);
}

float Transform::GetAngleDEG()
{
    return angleRAD * (180.0f / LOCAL_PI);
}

Matrix32 Transform::GetMatrix() const
{
    Matrix32 scaleMat = Matrix32::Scale(scale.x, scale.y);
    Matrix32 rotationMat = Matrix32::Rotation(angleRAD);
    Matrix32 translationMat = Matrix32::Translation(-position.x, -position.y);

    return translationMat * rotationMat * scaleMat;
}





//IMAGE CLASS

Image::Image(Image&& other) noexcept
{
    *this = move(other);
}

Image& Image::operator=(Image&& other) noexcept
{
    if (this != &other)
    {
        if (handle && cleanup)
        {
            cleanup(handle);
        }

        width = other.width, height = other.height;
        alpha = other.alpha;

        data = move(other.data);

        handle = other.handle;

        cleanup = move(other.cleanup);

        other.handle = nullptr;
        other.cleanup = nullptr;
    }

    return *this;
}

Image::~Image()
{
    if (handle && cleanup)
    {
        cleanup(handle);
        handle = nullptr;
    }
}

bool Image::isValid() const
{
    return !data.empty() && width > 0 && height > 0;
}

unsigned char* Image::GetPixel(int x, int y)
{
    if (x < 0 || y < 0 || x >= width || y >= height) return nullptr;

    return &data[(y * width + x) * CHANNELS];
}

