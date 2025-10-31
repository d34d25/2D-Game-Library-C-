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

CollisionResult SAT(const RigidBody& bodyA, const RigidBody& bodyB);

CollisionResult CircleVsPolygon(const RigidBody& bodyA, const RigidBody& bodyB);

CollisionResult CircleVsCircle(const RigidBody& bodyA, const RigidBody& bodyB);


ContactInfo FindContactPoints(const RigidBody& bodyA, const RigidBody& bodyB);

ContactInfo ContactPointsPolygon(const RigidBody& bodyA, const RigidBody& bodyB);

ContactInfo ContactPointsPolygonCircle(const RigidBody& bodyA, const RigidBody& bodyB);

ContactInfo ContactPointsCircle(const RigidBody& bodyA, const RigidBody& bodyB);


Projection ProjectVertices(const vector<Vector2D>& transformedVertices, const Vector2D& axis);

Projection ProjectCircle(const Vector2D& center, float radius, const Vector2D& axis);

int ClosestPointOnPolygon(const Vector2D& circleCenter, const vector<Vector2D>& transformedVertices);

ClosestPointInfo PointSegmentDistance(const Vector2D& p, const Vector2D& a, const Vector2D& b);

bool AreContactsAligned(const Vector2D& contact1, const Vector2D& contact2, const Vector2D& normal);


