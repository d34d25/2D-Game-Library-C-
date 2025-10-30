#pragma once
#include "my_types.h"
#include <string>

struct RigidbodyParams
{
	Transform* transform = nullptr;

	float width = 10.0f;
	float height = 10.0f;
	float radius = 10.0f;

	float density = 1.0f;

	float restitution = 0.5f;

	Vector2D linearDamping = { 0.0f,0.0f };

	float angularDamping = 0.0f;

	bool isStatic = false;
	bool hasGravity = true;
	bool noRotation = false;

	bool hasCollisions = true;
	bool hasPhysics = true;

	float dynamicFriction = 0.4f;
	float staticFriction = 0.6f;

	Vector2D scale = { 1.0f,1.0f };
};

class Rigidbody
{

private:

	Shapes::Polygon shape = {};

public:

	Rigidbody() = default;

	Rigidbody(const Rigidbody& other) = default;

	Rigidbody& operator=(const Rigidbody& other);

	Rigidbody(RigidbodyParams params);

	~Rigidbody();

	Transform* transform;

	float inertia = INFINITY, mass = INFINITY;

	float width = 10.0f, height = 10.0f, radius = 10.0f;

	Vector2D linearVelocity = { 0.0f,0.0f };
	Vector2D linearDamping = { 0.0f,0.0f };
	Vector2D force = { 0.0f,0.0f };

	float density = 1.0f;

	float angularVelocity = 0.0f, angularDamping = 0.0f, torque = 0.0f;

	float restitution = 0.5f;

	float staticFriction = 0.6f, dynamicFriction = 0.4f;

	bool isStatic = false, hasGravity = true, noRotation = false;

	bool hasCollisions = true, hasPhysics = true;

	Shapes::Rectangle aabb = { 0.0f,0.0f,10.0f,10.0f };

	string type = "";

	string types[3];

	
	bool IsBox() const;
	bool IsTriangle() const;
	bool IsCircle() const;

	bool HasInfiniteMass() const;
	bool HasZeroMass() const;

	bool HasInfiniteInertia() const;
	bool HasZeroInertia() const;

	float GetMass() const { return this->mass; };
	float GetInertia() const { return this->inertia; };

	float GetInverseMass() const;
	float GetInverseInertia() const;

	vector<Vector2D> GetTransformedVertices() const;

	Vector2D* GetPosition();

	void Move(const Vector2D& amount);

	void CreateBox();
	void CreateTriangle();
	void CreateCircle();

	void CalculateAABB();

	void UpdateBody(float time, const Vector2D& gravity, float iterations);
};

Rigidbody CreateBodyBox(const RigidbodyParams& params);

Rigidbody CreateBodyTriangle(const RigidbodyParams& params);

Rigidbody CreateBodyCircle(const RigidbodyParams& params);

Shapes::Rectangle CalculateAABB_Polygon(const vector<Vector2D>& transformedVertices);

Shapes::Rectangle CalculateAABB_Circle(const Vector2D& position, float radius);