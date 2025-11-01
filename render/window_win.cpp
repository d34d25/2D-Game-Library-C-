#include <codecvt>
#include "window_win.h"
#include <iostream>

LRESULT WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
    switch (uMsg)
    {
    case WM_SIZE:
    {
        Window_Win* windowWin = reinterpret_cast<Window_Win*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));

        if (windowWin)
        {
           
            if (windowWin->GetCanvas())
            {
                GetClientRect(hwnd, &windowWin->rect);
                windowWin->GetCanvas()->Resize();
            }
        }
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

void Window_Win::InitWindow(int x, int y, int width, int height, const string& title)
{

    classNamew = ConvertStringToWString(title);

    CLASS_NAME = classNamew.c_str();

    WNDCLASS wndClass = {};
    wndClass.lpszClassName = CLASS_NAME;

    wndClass.hInstance = m_hInstance;

    wndClass.hIcon = LoadIcon(NULL, IDI_WINLOGO);

    wndClass.hCursor = LoadCursor(NULL, IDC_ARROW);

    wndClass.lpfnWndProc = WindowProc;

    RegisterClass(&wndClass);

    DWORD style = WS_OVERLAPPEDWINDOW;

    
    DWORD exStyle = 0;

    rect.left = x;
    rect.top = y;

    rect.right = width;
    rect.bottom = height;

    AdjustWindowRect(&rect, style, false);

    m_hwnd = CreateWindowEx(
        exStyle,
        CLASS_NAME,
        CLASS_NAME,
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

    
    canvas = new Canvas2D_Win();

    static_cast<Canvas2D_Win*>(canvas)->Init_OpenGL_Win(m_hwnd);

    ShowWindow(m_hwnd, SW_SHOW);
}

Window_Win::~Window_Win()
{

    if (canvas)
    {
        static_cast<Canvas2D_Win*>(canvas)->Destroy_OpenGL_Win();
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

Canvas2D* Window_Win::GetCanvas()
{
    return canvas;
}

RECT* Window_Win::GetRect()
{
    return &rect;
}

void* Window_Win::GetHandle()
{
    return reinterpret_cast<void*>(m_hwnd);
}



