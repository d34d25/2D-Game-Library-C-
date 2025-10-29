#include "window_win.h"
#include <iostream>

using namespace std;

Shapes::Rectangle testRect;

Image testImg;

void Draw(Canvas2D* canvas)
{
	canvas->ClearCanvas({ 0,0,0,255});

	canvas->BeginCameraTransform();
	
	Shapes::Circle testCircle;
	testCircle.x = 30;
	testCircle.y = 30;
	testCircle.radius = 30;
	canvas->DrawCircle(testCircle, { 0,0,255,255 });

	canvas->DrawRect(testRect, { 0,255,0,100 }, 0);

	Shapes::Triangle testTriangle;
	testTriangle.x = 60;
	testTriangle.y = 60;
	testTriangle.base = 20;
	testTriangle.height = 20;

	canvas->DrawTriangle(testTriangle, { 255,255,0,150 }, 45);

	canvas->DrawImage(testImg, { -100,-100 }, nullptr);

	canvas->RestoreCameraTransform();

	

	canvas->Present();
}

void Update(Canvas2D* canvas)
{
	//testRect.x += 2.0f;


	canvas->camera.position.x = 0;
	canvas->camera.position.y = 0;

	//canvas->camera.angleDEG += 1.0f;
}

int main()
{

	Window* pWindow = new Window_Win();

	pWindow->InitWindow(200, 200, 720, 480, "title text");

	Canvas2D* windowCanvas = pWindow->GetCanvas();

	testRect.x = 0;
	testRect.y = 0;
	testRect.width = 60;
	testRect.height = 60;

	testImg = windowCanvas->LoadImg("D:\\Sprite-0001.tga");
	testImg.alpha = 255;

	while (!pWindow->ShouldClose())
	{
		pWindow->ProcessMessages();

		Update(windowCanvas);

		Draw(windowCanvas);

		Sleep(17);
	}


	delete pWindow;

	return 0;
}