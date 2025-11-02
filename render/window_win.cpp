#include <codecvt>
#include "window_win.h"
#include <iostream>
#include "my_math.h"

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

void Window_Win::InitWindow(int width, int height, const string& title, float proportion)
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

    DWORD style = WS_OVERLAPPED | WS_SYSMENU | WS_SYSMENU | WS_MINIMIZEBOX;

    float aspectRatio = width / height;

    HMONITOR monitor = MonitorFromWindow(NULL, MONITOR_DEFAULTTONEAREST);
    MONITORINFO mi = { sizeof(mi) };
    GetMonitorInfo(monitor, &mi);

    int screenWidth = mi.rcWork.right - mi.rcWork.left;
    int screenHeight = mi.rcWork.bottom - mi.rcWork.top;

    float scaleX = static_cast<float>(screenWidth) / width;
    float scaleY = static_cast<float>(screenHeight) / height;

    float scale;
    int scaledWidth, scaledHeight;

    if (proportion == 0.0f)
    {
        scaledWidth = width;
        scaledHeight = height;
    }
    else
    {
        float scaleX = static_cast<float>(screenWidth) / width;
        float scaleY = static_cast<float>(screenHeight) / height;
        scale = m_min(scaleX, scaleY) * proportion;

        scaledWidth = static_cast<int>(width * scale);
        scaledHeight = static_cast<int>(height * scale);
    }

    rect.left = 0;
    rect.top = 0;

    rect.right = scaledWidth;
    rect.bottom = scaledHeight;

    AdjustWindowRect(&rect, style, FALSE);

    int finalWidth = rect.right - rect.left;
    int finalHeight = rect.bottom - rect.top;

    int posX = mi.rcWork.left + (screenWidth - finalWidth) / 2;
    int posY = mi.rcWork.top + (screenHeight - finalHeight) / 2;

    m_hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        CLASS_NAME,
        style,
        posX,
        posY,
        finalWidth,
        finalHeight,
        NULL,
        NULL,
        m_hInstance,
        NULL
    );

    SetWindowLongPtr(m_hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
    
    canvas = new Canvas2D_Win();

    static_cast<Canvas2D_Win*>(canvas)->Init_OpenGL_Win(m_hwnd, width, height);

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



