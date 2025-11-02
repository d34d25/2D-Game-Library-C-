#include <iostream>
#include <chrono>
#include <thread>
#include "entry.h"
#include "physworld.h"

using namespace std;

using Clock = chrono::high_resolution_clock;

PhysWorld* physworld;

RigidBodyParams bodyAParams;

RigidBody bodyA;

RigidBodyParams bodyBParams;

RigidBody bodyB;

RigidBodyParams bodyCParams;

RigidBody bodyC;

Input* testInput;


RigidBodyParams platformAParams;

RigidBody platformA;

PhysWorldParams physParams;

Image testImg;

void Setup(Canvas2D* canvas)
{
	testImg = canvas->LoadImg("D:\\Sprite-0001.tga");

	if (!testImg.isValid())
	{
		cerr << "failed to load image" << "\n";
	}
	
	canvas->camera.scale = { 1.0f,1.0f };

	bodyAParams.hasGravity = true;
	bodyAParams.width = 40.0f;
	bodyAParams.height = 40.0f;

	bodyAParams.linearDamping = { 0.0f,0.0f };
	bodyAParams.angularDamping = 0.5f;

	bodyAParams.transform = new Transform({0,0});

	bodyAParams.noRotation = false;

	bodyAParams.restitution = 0.0f;

	bodyAParams.dynamicFriction = 0.4f;
	bodyAParams.staticFriction = 0.6f;

	bodyA = CreateBodyBox(bodyAParams);

	bodyBParams.density = 2.0f;
	bodyBParams.hasGravity = false;
	bodyBParams.width = 40.0f;
	bodyBParams.height = 40.0f;

	bodyBParams.linearDamping = { 0.0f,0.0f };
	bodyBParams.angularDamping = 0.0f;

	bodyBParams.restitution = 0.0f;

	bodyBParams.transform = new Transform({-60.0f,0.0f});

	bodyB = CreateBodyTriangle(bodyBParams);

	bodyCParams.hasGravity = true;
	bodyCParams.radius = 40.0f;

	bodyCParams.linearDamping = { 0.5f,0.5f };
	bodyCParams.angularDamping = 0.5f;

	bodyCParams.isStatic = false;

	bodyCParams.transform = new Transform({0.0f,60.0f});

	bodyC = CreateBodyCircle(bodyCParams);

	platformAParams.hasGravity = false;

	platformAParams.width = 1200.0f;
	platformAParams.height = 40.0f;

	platformAParams.isStatic = true;

	platformAParams.transform = new Transform({0.0f,400.0f});

	platformAParams.noRotation = true;

	platformA = CreateBodyBox(platformAParams);

	vector<RigidBody*> bodies;

	bodies.push_back(&bodyC);
	bodies.push_back(&bodyA);
	bodies.push_back(&bodyB);
	bodies.push_back(&platformA);

	//physParams.useFriction = false;

	physworld = new PhysWorld();

	physworld->InitPhysWorld(bodies, {0.0f,90.0f}, physParams);
}

void Draw(Canvas2D* canvas)
{
	canvas->ClearCanvas({ 0,0,0,255});

	canvas->BeginCameraTransform();
	
	canvas->DrawPolygon(bodyA.GetTransformedVertices().data(), bodyA.GetTransformedVertices().size(), {0,255,0,255});

	canvas->DrawPolygon(bodyB.GetTransformedVertices().data(), bodyB.GetTransformedVertices().size(), {0,0,255,255});

	canvas->DrawPolygon(platformA.GetTransformedVertices().data(), platformA.GetTransformedVertices().size(), {255,0,255,255});

	Shapes::Circle bodyCircle;

	bodyCircle.radius = bodyC.radius;

	bodyCircle.x = bodyC.transform->position.x - bodyCircle.radius * 0.5f;
	bodyCircle.y = bodyC.transform->position.y - bodyCircle.radius * 0.5f;

	canvas->DrawCircle(bodyCircle, {255,0,0,255});
	canvas->DrawCircleOutline(bodyCircle, {255,255,0,255});

	canvas->DrawRectOutline(bodyA.aabb, { 255,255,255,255 });

	canvas->DrawRectOutline(bodyB.aabb, { 255,255,255,255 });

	canvas->DrawRectOutline(bodyC.aabb, { 255,255,255,255 });

	canvas->DrawImage(testImg, { 0,0 }, nullptr);

	for (float x = -1000.0f; x <= 1000.0f; x += 20.0f)
	{
		Vector2D startPos = { x, -1000.0f };
		Vector2D endPos = { x, 1000.0f };
		canvas->DrawLine(startPos, endPos, { 0,255,255,100 });
	}

	for (float y = -1000.0f; y <= 1000.0f; y += 20.0f)
	{
		Vector2D startPos = { -1000.0f, y };
		Vector2D endPos = { 1000.0f, y };
		canvas->DrawLine(startPos, endPos, { 0,255,255,100 });
	}

	canvas->RestoreCameraTransform();

	canvas->Present();
}

void Update(Canvas2D* canvas)
{
	//testRect.x += 2.0f;

	testInput->Update();

	canvas->camera.position.x = bodyA.transform->position.x;
	canvas->camera.position.y = bodyA.transform->position.y;

	Vector2D forceToApply = { 0.0f,0.0f };

	const float FORCE = 2000000;

	if (testInput->IskeyHeld(VK_W))
	{
		forceToApply.y = -FORCE * 1.5f;
	}
	else if (testInput->IskeyHeld(VK_S))
	{
		forceToApply.y = FORCE;
	}

	if (testInput->IskeyHeld(VK_A))
	{
		forceToApply.x = -FORCE;
	}
	else if (testInput->IskeyHeld(VK_D))
	{
		forceToApply.x = FORCE;
	}

	bodyA.force.x = forceToApply.x;
	bodyA.force.y = forceToApply.y;

	forceToApply.x = 0.0f;
	forceToApply.y = 0.0f;

	physworld->Step();

	//canvas->camera.angleDEG += 1.0f;
}

int main()
{

	Window* pWindow = mCreateWindow(1200, 200, "title text", 0.7f);

	testInput = mCreateInput(pWindow->GetHandle());

	Canvas2D* windowCanvas = pWindow->GetCanvas();
	
	auto previousTime = Clock::now();

	Setup(windowCanvas);

	const float FIXED_DT = 1.0f / 60.0f;
	float accumulator = 0.0f;

	physworld->params.dt = FIXED_DT;

	while (!pWindow->ShouldClose())
	{
		pWindow->ProcessMessages();

		auto currentTime = Clock::now();

		chrono::duration<float> elapsed = currentTime - previousTime;

		previousTime = currentTime;

		float frameTime = elapsed.count();

		accumulator += frameTime;

		while (accumulator >= FIXED_DT)
		{
			Update(windowCanvas);

			accumulator -= FIXED_DT;
		}

		Draw(windowCanvas);

		this_thread::sleep_for(chrono::milliseconds(10));
	}

	delete physworld;

	mDestroyInput(testInput);

	mDestroyWindow(pWindow);

	return 0;
}