#pragma once
#include <string>
#include <functional>
#include "canvas2d.h"

using namespace std;

class Window
{
protected:

	bool isFocused = false;
	bool shouldClose = false;

	Canvas2D* canvas = nullptr;

	void* handle;

public:

	string title;

	virtual void InitWindow(int width, int height, const string& title, float proportion) = 0;

	virtual ~Window() = default;

	virtual void ProcessMessages() = 0;

	virtual Canvas2D* GetCanvas() = 0;

	virtual void* GetHandle() = 0;

	bool ShouldClose() const { return shouldClose; };
	bool IsFocused() const { return isFocused; };
};


