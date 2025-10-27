#pragma once
#include<vector>

using namespace std;

struct Color
{
	uint8_t r;
	uint8_t g;
	uint8_t b;
	uint8_t a;
};


struct Vector2D
{
	float x, y;
};

namespace Shapes
{
	struct Rectangle
	{
		float x, y, widht, height;
	};

	struct Circle
	{
		float x, y, radius;
	};

	struct Triangle
	{
		float x, y, height, base;
	};

	struct Polygon
	{
		vector<Vector2D> vertices;
	};
}

class Matrix32
{
	float m11, m12;
	float m21, m22;

	float dx, dy;

	Matrix32() : m11(1), m12(0), m21(0), m22(1), dx(0), dy(0) {}

	static Matrix32 Translation(float tx, float ty);

	static Matrix32 Scale(float sx, float sy);

	static Matrix32 Rotation(float angleRad);

	Matrix32 operator*(const Matrix32& other) const;

	Vector2D transformVector(const Vector2D& vec) const;
};

class Image
{

};