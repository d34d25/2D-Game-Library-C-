#include "input_win.h"

void Input_Win::Init_Input(void* handle)
{
	this->hwnd = reinterpret_cast<HWND>(handle);

	for (int key = 0; key <= 255; ++key)
	{
		currentKeyState[key] = false;
		previousKeyState[key] = false;
	}

	currentLeftButton = false;
	previousLeftButton = false;

	currentRightButton = false;
	previousRightButton = false;

	currentMiddleButton = false;
	previousMiddleButton = false;

	mousePosition.x = 0.0f;
	mousePosition.y = 0.0f;
}

void Input_Win::Destroy_Input_Win()
{
	if (hwnd)
	{
		hwnd = nullptr;
	}
}

void Input_Win::Update()
{
	previousKeyState = currentKeyState;

	for (int key = 0; key <= 255; ++key)
	{
		currentKeyState[key] = (GetAsyncKeyState(key) & 0x8000) != 0;
	}

	previousLeftButton = currentLeftButton;

	previousRightButton = currentRightButton;

	previousMiddleButton = currentMiddleButton;

	currentLeftButton = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;

	currentRightButton = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;

	currentMiddleButton = (GetAsyncKeyState(VK_MBUTTON) & 0x8000) != 0;

	POINT mousePos;

	GetCursorPos(&mousePos);

	ScreenToClient(hwnd, &mousePos);

	mousePosition = { static_cast<float>(mousePos.x),static_cast<float>(mousePos.y) };
}

bool Input_Win::IskeyPressed(int keyCode) const
{
	auto curr = currentKeyState.find(keyCode);
	auto prev = previousKeyState.find(keyCode);

	bool currState = (curr != currentKeyState.end()) ? curr->second : false;
	bool prevState = (prev != previousKeyState.end()) ? prev->second : false;

	return currState && !prevState;
}

bool Input_Win::IskeyReleased(int keyCode) const
{
	auto curr = currentKeyState.find(keyCode);
	auto prev = previousKeyState.find(keyCode);

	bool currState = (curr != currentKeyState.end()) ? curr->second : false;
	bool prevState = (prev != previousKeyState.end()) ? prev->second : false;

	return !currState && prevState;
}

bool Input_Win::IskeyHeld(int keyCode) const
{
	auto it = currentKeyState.find(keyCode);

	return (it != currentKeyState.end()) ? it->second : false;
}

bool Input_Win::IsLeftMousePressed() const
{
	return currentLeftButton && !previousLeftButton;
}

bool Input_Win::IsLeftMouseReleased() const
{
	return !currentLeftButton && previousLeftButton;
}

bool Input_Win::IsLeftMouseHeld() const
{
	return currentLeftButton;
}

bool Input_Win::IsRightMousePressed() const
{
	return currentRightButton && !previousRightButton;
}

bool Input_Win::IsRightMouseReleased() const
{
	return !currentRightButton && previousRightButton;
}

bool Input_Win::IsRightMouseHeld() const
{
	return currentRightButton;
}

bool Input_Win::IsMiddleMousePressed() const
{
	return currentMiddleButton && !previousMiddleButton;
}

bool Input_Win::IsMiddleMouseReleased() const
{
	return !currentMiddleButton && previousMiddleButton;
}

bool Input_Win::IsMiddleMouseHeld() const
{
	return currentMiddleButton;
}
