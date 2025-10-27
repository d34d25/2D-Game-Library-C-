#pragma once
#include<vector>
#include <functional>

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
private:

	float m11, m12;
	float m21, m22;

public:

	float dx, dy;

	Matrix32() : m11(1), m12(0), m21(0), m22(1), dx(0), dy(0) {}

	static Matrix32 Translation(float tx, float ty);

	static Matrix32 Scale(float sx, float sy);

	static Matrix32 Rotation(float angleRad);

	Matrix32 operator*(const Matrix32& other) const;

	Vector2D transformVector(const Vector2D& vec) const;
};





//calculate AABBs should go to a helper file as plain functions


class Transform
{
private:

	const float LOCAL_PI = 3.1415927f; //to avoid circular dependency

	Matrix32 matrix32;

	float angleRAD;

public:

	Transform(
		Vector2D position = { 0.0f,0.0f },
		Vector2D scale = { 1.0f,1.0f },
		float angleDEG = 0.0f
	);

	Vector2D position;
	Vector2D scale;

	vector<Vector2D> TransformVertices(const vector<Vector2D>& localVertices);

	void SetAngleDEG(float angle);

	float GetAngleDEG();

	Matrix32 GetMatrix() const;
};







class Image
{
public:

	static constexpr int CHANNELS = 4;

	int width = 0, height = 0;

	float alpha = 1.0f;

	void* handle;

	vector<unsigned char> data;

	function<void(void*&)> cleanup;

	Image() = default;

	Image(int w, int h, int a) : width(w), height(h),
		data(w* h* CHANNELS), alpha(a), handle(nullptr) {
	}

	Image(Image&& other) noexcept;

	Image& operator=(Image&& other) noexcept;

	~Image();

	bool isValid() const;

	unsigned char* GetPixel(int x, int y);

};