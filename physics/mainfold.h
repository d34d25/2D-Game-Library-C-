#pragma once
#include "rigidbody.h"

struct Mainfold
{
	RigidBody* bodyA;
	RigidBody* bodyB;

	Vector2D normal;
	float depth;

	Vector2D contact1;
	Vector2D contact2;

	int contactCount;
};