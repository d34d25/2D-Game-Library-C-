#pragma once
#include <string>


#ifdef _WIN32

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")
#include <windows.h>
#include <gl/GL.h>
#include <gl/GLU.h>

#endif // _WIN32
#include "my_types.h"

using Camera = Transform;

struct OPGL_Color
{
	GLclampf red;
	GLclampf green;
	GLclampf blue;

	GLclampf alpha;
};

using namespace std;

/*
create a Canvas2D_Win and leave the rendering logic here, then stuff like 
windows specific variables or the initalization, or methods that requires
OS specific stuff goes to the child class

the idea is that #ifdef s are only used on window and input initalization
*/

class Canvas2D
{

private:

#ifdef _WIN32

	HDC hdc;
	HGLRC hrc;
	HWND hwnd;

#endif

	OPGL_Color ToOpenGLColor(Color color);

	//camera

	void ApplyCameraTransform();

	GLuint CreateTextureFromImage(const Image& image);

public:

	Camera camera = {};

	void RestoreCameraTransform();

	void BeginCameraTransform();

	void CenterCamera();

#ifdef _WIN32

	void Init_OpenGL_Win(HWND hwnd);

	void Destroy_OpenGL_Win();

#endif

	void ClearCanvas(Color color);

	void Present();

	void Resize();

	//shapes
	void DrawLine(const Vector2D& startPos, const Vector2D& endPos, const Color& color, int thickness = 1);

	void DrawPolygon(const vector<Vector2D*> vertices, const Color& color);

	void DrawRect(const Shapes::Rectangle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	void DrawCircle(const Shapes::Circle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	void DrawTriangle(const Shapes::Triangle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });


	void DrawPolygonOutline(const vector<Vector2D*> vertices, const Color& color);

	void DrawRectOutline(const Shapes::Rectangle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	void DrawCircleOutline(const Shapes::Circle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	void DrawTriangleOutline(const Shapes::Triangle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	//image
	Image LoadImg(const string& fliepath);

	void DrawImage(const Image& image, const Vector2D& position, const Shapes::Rectangle* sourceRect = nullptr, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	//text

	void DrawTxt(const string& text, const Shapes::Rectangle textArea, const Color& color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	//camera

	Vector2D ScreenToWorld();

	Vector2D WorldToScreen();
};

vector<Shapes::Rectangle> CropImage(const Image& img, int frameWidth, int frameHeight);

Shapes::Rectangle* PlayAnimation(
	Image& spriteSheet,
	vector<Shapes::Rectangle>& frames,
	int startFrame, int endFrame,
	float animationSpeed, float elapsedTime,
	const Vector2D& position
);