#pragma once
#include "window_win.h"
#include "input_win.h"


using namespace std;

Window* mCreateWindow(int width, int height, string title, float proportion);

void mDestroyWindow(Window* window);

Input* mCreateInput(void* handle);

void mDestroyInput(Input* input);