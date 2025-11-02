#include "entry.h"

Window* mCreateWindow(int width, int height, string title, float proportion = 0.0f)
{
    Window* pWindow = nullptr;


#ifdef _WIN32

    pWindow = new Window_Win();

    pWindow->InitWindow(width, height, title, proportion);

//#elif __linux__

    //Window_Linux

#endif // _WIN32


    return pWindow;
}

void mDestroyWindow(Window* window)
{
    if (window)
    {
        delete window;
    }
}

Input* mCreateInput(void* handle)
{
    Input* pInput = nullptr;

#ifdef _WIN32

    pInput = new Input_Win();

    pInput->Init_Input(handle);

#endif // _WIN32


    return pInput;
}

void mDestroyInput(Input* input)
{
    if (input)
    {
        delete input;
    }
}
