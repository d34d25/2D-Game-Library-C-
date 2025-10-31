#pragma once
#include "collisions.h"
#include "mainfold.h"

struct PhysWorldParams
{
	float dt;
	int iterations = 10;
	
	bool useFriction = true;

	bool directionalFriction = false;
	float angleTolerance = 0.75f;
};

class PhysWorld
{
private:

	vector<RigidBody*> bodies;

	Vector2D gravity;

	vector<ContactInfo> contacts;

	vector<Vector2D> raList;
	vector<Vector2D> rbList;

	vector<Vector2D> impulseList;
	vector<Vector2D> frictionImpulseList;

	vector<float> jList;

	bool ShouldSkipFriction(const Vector2D& normal,
		bool directionalFriction, float angleTolerance,
		const RigidBody& bodyA,
		const RigidBody& bodyB);

	

public:

	PhysWorldParams params;

	PhysWorld() = default;

	void InitPhysWorld(
		vector<RigidBody*> bodies = {},
		const Vector2D& gravity = {0.0f,0.0f},
		PhysWorldParams params = {}
	);

	void AddBody(RigidBody* body);

	void PopBody();

	void Step();

	void CollisionStep(
		RigidBody* bodyA,
		RigidBody* bodyB
	);

	void SeparateBodies(
		RigidBody* bodyA,
		RigidBody* bodyB,
		CollisionResult& result
	);

	CollisionResult ResolveCollisions(
		RigidBody* bodyA,
		RigidBody* bodyB
	);

	void ResolveCollisionsWithRotationsAndFriction(const Mainfold& mainfold);
};