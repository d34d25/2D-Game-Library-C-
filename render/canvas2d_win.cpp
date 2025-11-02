#include "canvas2d_win.h"

void Canvas2D_Win::Init_OpenGL_Win(HWND hwnd, float width, float height)
{
	RECT rect;
	GetClientRect(hwnd, &rect);

	this->hwnd = hwnd;

	this->renderW = width;
	this->renderH = height;

	hdc = GetDC(hwnd);

	PIXELFORMATDESCRIPTOR pfd = { 0 };
	pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	pfd.nVersion = 1;
	pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;

	pfd.iPixelType = PFD_TYPE_RGBA;

	pfd.cColorBits = 32;
	pfd.cRedBits = 8;
	pfd.cGreenBits = 8;
	pfd.cBlueBits = 8;
	pfd.cAlphaBits = 8;

	int pf = ChoosePixelFormat(hdc, &pfd);
	SetPixelFormat(hdc, pf, &pfd);

	hrc = wglCreateContext(hdc);
	wglMakeCurrent(hdc, hrc);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	CenterCamera();
}

void Canvas2D_Win::Destroy_OpenGL_Win()
{
	wglMakeCurrent(NULL, NULL);
	wglDeleteContext(hrc);
}

void Canvas2D_Win::Present()
{
	SwapBuffers(hdc);
}

void Canvas2D_Win::Resize()
{
	RECT rect;
	GetClientRect(hwnd, &rect);
	int windowW = rect.right - rect.left;
	int windowH = rect.bottom - rect.top;

	glViewport(0, 0, windowW, windowH);
}

void Canvas2D_Win::CenterCamera()
{
	RECT rect;
	GetClientRect(hwnd, &rect);
	int windowW = rect.right - rect.left;
	int windowH = rect.bottom - rect.top;

	glViewport(0, 0, windowW, windowH);


	float halfWidth = renderW * 0.5f / camera.scale.x;
	float halfHeight = renderH * 0.5f / camera.scale.y;

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glOrtho(
		camera.position.x - halfWidth, camera.position.x + halfWidth,
		camera.position.y + halfHeight, camera.position.y - halfHeight,
		-1.0, 1.0
	);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

Vector2D Canvas2D_Win::ScreenToWorld(const Vector2D& screenPos)
{
	RECT rect;

	Vector2D worldPos;

	GetClientRect(hwnd, &rect);

	float offsetX = ((rect.right - rect.left) * 0.5f) / camera.scale.x;
	float offsetY = ((rect.bottom - rect.top) * 0.5f) / camera.scale.y;

	worldPos.x = screenPos.x / camera.scale.x + camera.position.x - offsetX;
	worldPos.y = screenPos.y / camera.scale.y + camera.position.y - offsetY;

	return worldPos;
}

Vector2D Canvas2D_Win::WorldToScreen()
{
	RECT rect;

	GetClientRect(hwnd, &rect);

	return Vector2D();
}
