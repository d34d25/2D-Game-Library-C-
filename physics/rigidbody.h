#pragma once
#include "my_types.h"

class Rigidbody
{
public:

	float radius;

	Transform transform;

	vector<Vector2D> GetTransformedVertices() const;

	bool IsCircle() const;
};