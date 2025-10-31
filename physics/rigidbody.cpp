#include "rigidbody.h"
#include "my_math.h"



RigidBody& RigidBody::operator=(const RigidBody& other)
{
	if (this != &other)
	{
		this->transform = other.transform;
		this->shape = other.shape;

		this->width = other.width;
		this->height = other.height;
		this->radius = other.radius;

		this->density = other.density;

		this->restitution = other.restitution;

		this->linearDamping = other.linearDamping;
		this->angularDamping = other.angularDamping;

		this->isStatic = other.isStatic;
		this->noRotation = other.noRotation;
		this->hasGravity = other.hasGravity;
		this->hasCollisions = other.hasCollisions;
		this->hasPhysics = other.hasPhysics;

		this->dynamicFriction = other.dynamicFriction;
		this->staticFriction = other.staticFriction;

		this->mass = other.mass;
		this->inertia = other.inertia;

		this->aabb = other.aabb;

		this->type = other.type;

		for (int i = 0; i < 3; i++)
		{
			this->types[i] = other.types[i];
		}

		return *this;
	}
}

RigidBody::RigidBody(RigidBodyParams params)
{
	transform = params.transform;

	width = params.width;
	height = params.height;
	radius = params.radius;

	density = params.density;

	restitution = params.restitution;

	linearDamping = params.linearDamping;
	angularDamping = params.angularDamping;

	isStatic = params.isStatic;

	noRotation = params.noRotation;

	hasGravity = params.hasGravity;

	hasCollisions = params.hasCollisions;

	hasPhysics = params.hasPhysics;

	dynamicFriction = params.dynamicFriction;
	staticFriction = params.staticFriction;

	type = "";

	types[0] = "Box";
	types[1] = "Triangle";
	types[2] = "Circle";

	aabb = { 0.0f,0.0f,10.0f,10.0f };
}

RigidBody::~RigidBody()
{
	if (this->transform)
	{
		this->transform = nullptr;
	}
}

bool RigidBody::IsBox() const
{
	return type == types[0];
}

bool RigidBody::IsTriangle() const
{
	return type == types[1];
}

bool RigidBody::IsCircle() const
{
	return type == types[2];
}

bool RigidBody::HasInfiniteMass() const
{
	return mass == INFINITY;
}

bool RigidBody::HasZeroMass() const
{
	return mass == 0.0f;
}

bool RigidBody::HasInfiniteInertia() const
{
	return inertia == INFINITY;
}

bool RigidBody::HasZeroInertia() const
{
	return inertia == 0.0f;
}

float RigidBody::GetInverseMass() const
{
	if (HasInfiniteMass() || HasZeroMass()) return 0.0f;

	return 1.0f / mass;
}

float RigidBody::GetInverseInertia() const
{
	if (HasInfiniteInertia() || HasZeroInertia()) return 0.0f;

	return 1.0f / inertia;
}

vector<Vector2D> RigidBody::GetTransformedVertices() const
{
	if ((shape.vertices.size() < 2) || shape.vertices.empty())
	{
		return {};
	}

	return transform->TransformVertices(shape.vertices);
}

Vector2D* RigidBody::GetPosition()
{
	return &transform->position;
}

void RigidBody::Move(const Vector2D& amount)
{
	transform->position.x += amount.x;
	transform->position.y += amount.y;
}

void RigidBody::CreateBox()
{
	float halfW = width * 0.5f;
	float halfH = height * 0.5f;

	shape.vertices = {
		{-halfW, -halfH},
		{halfW, -halfH},
		{halfW, halfH},
		{-halfW, halfH}
	};

	type = types[0];
}

void RigidBody::CreateTriangle()
{
	float halfW = width * 0.5f;
	
	shape.vertices = {
		{-halfW,0.0f},
		{halfW,0.0f},
		{0.0f,-height}
	};

	type = types[1];
}

void RigidBody::CreateCircle()
{
	type = types[2];
}

void RigidBody::CalculateAABB()
{
	if (IsCircle())
	{
		aabb = CalculateAABB_Circle(transform->position, radius);
	}
	else
	{
		aabb = CalculateAABB_Polygon(GetTransformedVertices());
	}
}

void RigidBody::UpdateBody(float time, const Vector2D& gravity, float iterations)
{
	if (isStatic) return;

	time /= iterations;

	Vector2D linearAcceleration = { 0.0f,0.0f };
	float anglularAcceleration = 0.0f;

	//position
	if (!HasZeroMass())
	{
		linearAcceleration.x = force.x / mass;
		linearAcceleration.y = force.y / mass;
	}

	if (hasGravity)
	{
		linearAcceleration.x += gravity.x;
		linearAcceleration.y += gravity.y;
	}

	linearVelocity.x += linearAcceleration.x * time;
	linearVelocity.y += linearAcceleration.y * time;

	transform->position.x += linearVelocity.x * time;
	transform->position.y += linearVelocity.y * time;

	linearVelocity.x *= 1 - linearDamping.x * time;
	linearVelocity.y *= 1 - linearDamping.y * time;

	if (abs(linearVelocity.x) <= 0.0001) linearVelocity.x = 0.0f;
	if (abs(linearVelocity.y) <= 0.0001) linearVelocity.y = 0.0f;

	//angle
	if (!HasZeroInertia())
	{
		anglularAcceleration += torque / inertia;
	}

	angularVelocity += anglularAcceleration * time;
	transform->angleRAD += angularVelocity * time;

	angularVelocity *= 1 - angularDamping * time;

	if (abs(angularVelocity) <= 0.0001) angularVelocity = 0.0f;

	CalculateAABB();

	force.x = 0.0f;
	force.y = 0.0f;

	torque = 0.0f;
}

RigidBody CreateBodyBox(const RigidBodyParams& params)
{
	RigidBody body = RigidBody(params);

	float area = body.width * body.height;

	body.CreateBox();

	body.mass = INFINITY;
	body.inertia = INFINITY;

	body.CalculateAABB();

	if (!body.isStatic)
	{
		body.mass = area * body.density;
		body.inertia = 0.5f * body.mass * (body.width * body.width + body.height * body.height);
	}

	return body;
}

RigidBody CreateBodyTriangle(const RigidBodyParams& params)
{
	RigidBody body = RigidBody(params);

	float area = 0.5f * body.width * body.height;

	body.CreateTriangle();

	body.mass = INFINITY;
	body.inertia = INFINITY;

	body.CalculateAABB();

	if (!body.isStatic)
	{
		body.mass = area * body.density;
		body.inertia = (body.mass * (body.width * body.width + body.height * body.height)) / 36.0f;
	}

	return body;
}

RigidBody CreateBodyCircle(const RigidBodyParams& params)
{
	RigidBody body = RigidBody(params);

	float area = PI * body.radius * body.radius;

	body.CreateCircle();

	body.mass = INFINITY;
	body.inertia = INFINITY;

	body.CalculateAABB();

	if (!body.isStatic)
	{
		body.mass = area * body.density;
		body.inertia = 0.5f * body.mass * body.radius * body.radius;
	}

	return body;
}



Shapes::Rectangle CalculateAABB_Polygon(const vector<Vector2D>& transformedVertices)
{
	Shapes::Rectangle aabb = {};

	if (transformedVertices.empty())
	{
		aabb.x = aabb.y = aabb.width = aabb.height = 0.0f;
		return aabb;
	}

	float minX = INFINITY;
	float minY = INFINITY;
	float maxX = -INFINITY;
	float maxY = -INFINITY;

	for (int i = 0; i < transformedVertices.size(); i++)
	{
		Vector2D v = transformedVertices[i];

		if (v.x < minX) minX = v.x;
		if (v.x > maxX) maxX = v.x;
		if (v.y < minY) minY = v.y;
		if (v.y > maxY) maxY = v.y;
	}

	aabb.x = minX;
	aabb.width = maxX - minX;
	aabb.y = minY;
	aabb.height = maxY - minY;

	return aabb;
}

Shapes::Rectangle CalculateAABB_Circle(const Vector2D& position, float radius)
{
	Shapes::Rectangle aabb = {};

	aabb.x = position.x - radius;
	aabb.y = position.y - radius;

	aabb.width = radius * 2.0f;
	aabb.height = radius * 2.0f;

	return aabb;
}
