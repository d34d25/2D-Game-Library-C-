#pragma once

#include "my_types.h"
#include <unordered_map>

#ifdef _WIN32

#include <Windows.h>

#endif // _WIN32


using namespace std;

class Input
{
protected:

	unordered_map<int, bool> currentKeyState;
	unordered_map<int, bool> previousKeyState;

	bool currentLeftButton = false;
	bool previousLeftButton = false;

	bool currentRightButton = false;
	bool previousRightButton = false;

	bool currentMiddleButton = false;
	bool previousMiddleButton = false;

	Vector2D mousePosition = { 0,0 };

public:

	virtual void Init_Input(void* handle) = 0;

	Vector2D GetMousePosition() const;

	virtual void Update() = 0;

	virtual bool IskeyPressed(int keyCode) const = 0;
	virtual bool IskeyReleased(int keyCode) const = 0;
	virtual bool IskeyHeld(int keyCode) const = 0;

	virtual bool IsLeftMousePressed() const = 0;
	virtual bool IsLeftMouseReleased() const = 0;
	virtual bool IsLeftMouseHeld() const = 0;

	virtual bool IsRightMousePressed() const = 0;
	virtual bool IsRightMouseReleased() const = 0;
	virtual bool IsRightMouseHeld() const = 0;

	virtual bool IsMiddleMousePressed() const = 0;
	virtual bool IsMiddleMouseReleased() const = 0;
	virtual bool IsMiddleMouseHeld() const = 0;
};