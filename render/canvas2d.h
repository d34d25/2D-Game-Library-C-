#pragma once

class Canvas2D
{
protected:


public:

	virtual void InitCanvas() = 0;

	virtual void BeginDrawing() = 0;

	virtual void ClearCanvas() = 0;

	virtual void EndDrawing() = 0;

	virtual void Present() = 0;


	//shapes
	virtual void DrawLine() = 0;

	virtual void DrawPolygon() = 0;

	virtual void DrawRect() = 0;

	virtual void DrawCircle() = 0;


};