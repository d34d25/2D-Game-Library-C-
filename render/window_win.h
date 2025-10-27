#pragma once
#include <Windows.h>
#include "window.h"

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

	void InitWindow(int width, int height, const string& title, const Render& render, DrawCallback callback) override;

	~Window_Win();

	void ProcessMessages() override;

	void Draw() override;

	Canvas2D* GetCanvas() override;

	void* GetHandle() override;
};