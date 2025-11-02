#pragma once
#include <Windows.h>
#include "window.h"
#include "canvas2d_win.h"

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

class Window_Win : public Window
{
private:

	wstring classNamew;
	const wchar_t* CLASS_NAME = nullptr;

	HINSTANCE m_hInstance = nullptr;

	HWND m_hwnd = nullptr;

	wstring ConvertStringToWString(const string& className);

public:

	RECT rect = {};

	void InitWindow(int width, int height, const string& title, float proportion) override;

	~Window_Win();

	void ProcessMessages() override;

	Canvas2D* GetCanvas() override;

	RECT* GetRect();

	void* GetHandle() override;
};