#pragma once
#include <string>

#ifdef _WIN32

#include <windows.h>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")

#include <gl/GL.h>
#include <gl/GLU.h>

#endif //_WIN32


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


class Canvas2D
{

protected:

	OPGL_Color ToOpenGLColor(Color color);

	void ApplyCameraTransform();

	GLuint CreateTextureFromImage(const Image& image);

	float renderW, renderH;

public:

	Camera camera = {};

	void RestoreCameraTransform();

	void BeginCameraTransform();

	void ClearCanvas(Color color);

	//shapes
	void DrawLine(const Vector2D& startPos, const Vector2D& endPos, const Color& color, int thickness = 1);

	void DrawPolygon(const Vector2D* vertices, size_t arraySize, const Color& color);

	void DrawRect(const Shapes::Rectangle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	void DrawCircle(const Shapes::Circle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	void DrawTriangle(const Shapes::Triangle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	void DrawPolygonOutline(const Vector2D* vertices, size_t arraySize, const Color& color);

	void DrawRectOutline(const Shapes::Rectangle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	void DrawCircleOutline(const Shapes::Circle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	void DrawTriangleOutline(const Shapes::Triangle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	//image
	Image LoadImg(const string& fliepath);

	void DrawImage(const Image& image, const Vector2D& position, const Shapes::Rectangle* sourceRect = nullptr, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	//text

	void DrawTxt(const string& text, const Shapes::Rectangle textArea, const Color& color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f });

	//virtual functions

	virtual void CenterCamera() = 0;

	virtual void Present() = 0;

	virtual void Resize() = 0;

	virtual Vector2D ScreenToWorld(const Vector2D& screenPos) = 0;

 	virtual Vector2D WorldToScreen() = 0;
};

vector<Shapes::Rectangle> CropImage(const Image& img, int frameWidth, int frameHeight);

Shapes::Rectangle* PlayAnimation(
	Image& spriteSheet,
	vector<Shapes::Rectangle>& frames,
	int startFrame, int endFrame,
	float animationSpeed, float elapsedTime,
	const Vector2D& position
);