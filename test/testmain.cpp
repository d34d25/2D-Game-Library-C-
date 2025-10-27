#include "window_win.h"

void mDraw(Canvas2D* canvas)
{

}

int main()
{

	Window* pWindow = new Window_Win();

	pWindow->InitWindow(600, 600, "title text", Render::OPGL, mDraw);

	while (!pWindow->ShouldClose())
	{
		pWindow->ProcessMessages();


		Sleep(20);
	}


	delete pWindow;

	return 0;
}