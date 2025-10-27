#pragma once
#include <string>
#include <functional>
#include "canvas2d.h"

enum Render
{
	OPGL,
	DIRECTX
};

using namespace std;

using DrawCallback = function<void(Canvas2D*)>;

class Window
{
protected:

	bool isFocused = false;
	bool shouldClose = false;

	void* handle = nullptr; //hwnd in windows

	Canvas2D* canvas = nullptr;

	DrawCallback userDrawCallback;

public:

	int width = 0, height = 0;

	string title;

	virtual void InitWindow(int width, int height, const string& title, const Render& render, DrawCallback callback) = 0;

	virtual ~Window() = default;

	virtual void ProcessMessages() = 0;

	virtual void Draw() = 0;

	virtual Canvas2D* GetCanvas() = 0;

	virtual void* GetHandle() = 0;

	bool ShouldClose() const { return shouldClose; };
	bool IsFocused() const { return isFocused; };
};


