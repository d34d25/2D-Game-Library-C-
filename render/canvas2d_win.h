#pragma once

#include "canvas2d.h"


class Canvas2D_Win : public Canvas2D
{
private:

	HDC hdc;

	HGLRC hrc;

	HWND hwnd;

public:

	void Init_OpenGL_Win(HWND hwnd, float width, float height);

	void Destroy_OpenGL_Win();

	void Present() override;

	void Resize() override;

	void CenterCamera() override;

	Vector2D ScreenToWorld(const Vector2D& screenPos) override;

	Vector2D WorldToScreen() override;
};