#include <codecvt>
#include "window_win.h"
#include <iostream>

LRESULT WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_SIZE:
        break;
    case WM_PAINT:
    {
        Window_Win* windowWin = reinterpret_cast<Window_Win*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));

        PAINTSTRUCT ps;
        BeginPaint(hwnd, &ps);

        if (windowWin)
        {
            if (windowWin->GetCanvas())
            {
                windowWin->Draw();
            }
        }

        EndPaint(hwnd, &ps);
        return 0;
    }
    break;

    case WM_CLOSE:
        DestroyWindow(hwnd);
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
        break;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}


wstring Window_Win::ConvertStringToWString(const string& className)
{
    try
    {
        return wstring_convert<codecvt_utf8_utf16<wchar_t>>().from_bytes(className);
    }
    catch (const exception& e)
    {
        cout << "exception at string convert" << endl;
    }
}

void Window_Win::InitWindow(int width, int height, const string& title, const Render& render, DrawCallback callback)
{
    classNamew = ConvertStringToWString(title);

    CLASS_NAME = classNamew.c_str();

    userDrawCallback = callback;

    WNDCLASS wndClass = {};
    wndClass.lpszClassName = CLASS_NAME;

    wndClass.hInstance = m_hInstance;

    wndClass.hIcon = LoadIcon(NULL, IDI_WINLOGO);

    wndClass.hCursor = LoadCursor(NULL, IDC_ARROW);

    wndClass.lpfnWndProc = WindowProc;

    RegisterClass(&wndClass);

    DWORD style = WS_OVERLAPPEDWINDOW;

    DWORD exStyle = WS_EX_NOREDIRECTIONBITMAP | WS_EX_LAYERED;

    RECT rect;

    rect.left = 200;
    rect.top = 200;

    this->width = width;
    this->height = height;

    rect.right = this->width;
    rect.bottom = this->height;

    AdjustWindowRect(&rect, style, false);

    m_hwnd = CreateWindowEx(
        exStyle,
        CLASS_NAME,
        L"",
        style,
        rect.left,
        rect.top,
        rect.right - rect.left,
        rect.bottom - rect.top,
        NULL,
        NULL,
        m_hInstance,
        NULL
    );

    SetWindowLongPtr(m_hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));

    switch (render)
    {
    case Render::OPGL:
        canvas = nullptr;
        break;
    case Render::DIRECTX:
        canvas = nullptr;
        break;
    }

    ShowWindow(m_hwnd, SW_SHOW);
}

Window_Win::~Window_Win()
{

    if (canvas)
    {
        delete canvas;
        canvas = nullptr;
    }

    UnregisterClass(CLASS_NAME, m_hInstance);
}

void Window_Win::ProcessMessages()
{
    MSG msg = {};
    shouldClose = false;

    while (PeekMessage(&msg, nullptr, 0u, 0u, PM_REMOVE))
    {
        if (msg.message == WM_QUIT)
        {
            shouldClose = true;
            return;
        }

        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

void Window_Win::Draw()
{
    if (canvas && userDrawCallback)
    {
        userDrawCallback(canvas);
    }
}

Canvas2D* Window_Win::GetCanvas()
{
    return canvas;
}

void* Window_Win::GetHandle()
{
    return reinterpret_cast<void*>(m_hwnd);
}


