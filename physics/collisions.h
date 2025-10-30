#pragma once
#include "my_types.h"
#include "my_math.h"
#include "rigidbody.h"

using namespace std;

struct CollisionResult
{
	bool collision;
	Vector2D normal;
	float depth;
};

struct ContactInfo
{
	Vector2D contact1;
	Vector2D contact2;

	int contactCount;
};

struct Projection
{
	float min;
	float max;
};

struct ClosestPointInfo
{
	float distanceSq;
	Vector2D closestPoint;
};

bool AABBvsAABB(const Shapes::Rectangle& boxA, const Shapes::Rectangle& boxB);

bool PointVsRect(const Vector2D& point, const Shapes::Rectangle& box);

CollisionResult SAT(const Rigidbody& bodyA, const Rigidbody& bodyB);

CollisionResult CircleVsPolygon(const Rigidbody& bodyA, const Rigidbody& bodyB);

CollisionResult CircleVsCircle(const Rigidbody& bodyA, const Rigidbody& bodyB);


ContactInfo FindContactPoints(const Rigidbody& bodyA, const Rigidbody& bodyB);

ContactInfo ContactPointsPolygon(const Rigidbody& bodyA, const Rigidbody& bodyB);

ContactInfo ContactPointsPolygonCircle(const Rigidbody& bodyA, const Rigidbody& bodyB);

ContactInfo ContactPointsCircle(const Rigidbody& bodyA, const Rigidbody& bodyB);


Projection ProjectVertices(const vector<Vector2D>& transformedVertices, const Vector2D& axis);

Projection ProjectCircle(const Vector2D& center, float radius, const Vector2D& axis);

int ClosestPointOnPolygon(const Vector2D& circleCenter, const vector<Vector2D>& transformedVertices);

ClosestPointInfo PointSegmentDistance(const Vector2D& p, const Vector2D& a, const Vector2D& b);

bool AreContactsAligned(const Vector2D& contact1, const Vector2D& contact2, const Vector2D& normal);


