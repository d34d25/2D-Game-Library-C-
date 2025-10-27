#pragma once
#include "my_types.h"

const float PI = 3.1415927f;
const float EPSILON = 0.0005f;

using namespace std;

template<typename T1, typename T2>
constexpr auto m_max(const T1& a, const T2& b)
{
	using CommonType = typename common_type<T1, T2>::type;

	return static_cast<CommonType>(a) > static_cast<CommonType>(b) ?
		static_cast<CommonType>(a) : static_cast<CommonType>(b);
}

template<typename T1, typename T2>
constexpr auto m_min(const T1& a, const T2& b)
{
	using CommonType = typename common_type<T1, T2>::type;

	return static_cast<CommonType>(a) < static_cast<CommonType>(b) ?
		static_cast<CommonType>(a) : static_cast<CommonType>(b);
}

float DotProduct(const Vector2D& a, const Vector2D& b);

float CrossProduct(const Vector2D& a, const Vector2D& b);

Vector2D AddVectors(const Vector2D& a, const Vector2D& b);

Vector2D SubtractVectors(const Vector2D& a, const Vector2D& b);

Vector2D MultiplyVectors(const Vector2D& a, const Vector2D& b);

Vector2D ScaleVector(const Vector2D& a, float scalar);

float MagnitudeVector(const Vector2D& a);

Vector2D NormalizeVector(const Vector2D& a);

float Clamp(float value, float min, float max);

bool AlmostEqualNumber(float a, float b);

bool AlmostEqualVector(const Vector2D& a, const Vector2D& b);

float DistanceSquaredVector(const Vector2D& a, const Vector2D& b);

float DistanceVector(const Vector2D& a, const Vector2D& b);

float LengthSquaredVector(const Vector2D& a);

float LengthVector(const Vector2D& a);

