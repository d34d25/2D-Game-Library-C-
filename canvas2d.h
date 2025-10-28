#pragma once
#include "camera.h"
#include <string>

using namespace std;

class Canvas2D
{
protected:
public:

	Camera camera;

	virtual void InitCanvas() = 0;

	virtual void BeginDrawing() = 0;

	virtual void ClearCanvas(Color color) = 0;

	virtual void EndDrawing() = 0;

	virtual void Present() = 0;


	//shapes
	virtual void DrawLine(const Vector2D& startPos, const Vector2D& endPos,const Color& color, int thickness = 1) = 0;

	virtual void DrawPolygon(const vector<Vector2D*> vertices, const Color& color) = 0;

	virtual void DrawRect(const Shapes::Rectangle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = {1.0f,1.0f}) = 0;

	virtual void DrawCircle(const Shapes::Circle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f }) = 0;

	virtual void DrawTriangle(const Shapes::Triangle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f }) = 0;


	virtual void DrawLineOutline(const Vector2D& startPos, const Vector2D& endPos, const Color& color, int thickness = 1) = 0;

	virtual void DrawPolygonOutline(const vector<Vector2D*> vertices, const Color& color) = 0;

	virtual void DrawRectOutline(const Shapes::Rectangle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f }) = 0;

	virtual void DrawCircleOutline(const Shapes::Circle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f }) = 0;

	virtual void DrawTriangleOutline(const Shapes::Triangle& rect, const Color color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f }) = 0;

	//image
	virtual Image LoadImg(const string& fliepath) = 0;

	virtual void DrawImage(const Image& image, const Vector2D& position, const Shapes::Rectangle* sourceRect = nullptr, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f }) = 0;

	//text

	virtual void DrawTxt(const string& text, const Shapes::Rectangle textArea, const Color& color, float angle = 0.0f, const Vector2D& scale = { 1.0f,1.0f }) = 0;

	//camera
	virtual void SetCameraSpace() = 0;

	virtual void SetScreenSpace() = 0;

	virtual void GetScreenRectangle() = 0;

	virtual void GetWorldViewRectangle() = 0;

	virtual Vector2D ScreenToWorld() = 0;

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