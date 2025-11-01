#pragma once
#include "window_win.h"
#include "input_win.h"


using namespace std;

Window* mCreateWindow(int x, int y, int width, int height, string title);

void mDestroyWindow(Window* window);

Input* mCreateInput(void* handle);

void mDestroyInput(Input* input);