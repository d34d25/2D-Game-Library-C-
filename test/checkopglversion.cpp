#include<windows.h>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")

#include<gl/GL.h>
#include<gl/GLU.h>
#include<iostream>

int main2()
{
	HDC hdc = GetDC(GetConsoleWindow());
	PIXELFORMATDESCRIPTOR pfd = {};
	pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	pfd.nVersion = 1;
	pfd.dwFlags = PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER | PFD_DRAW_TO_WINDOW;
	pfd.iPixelType = PFD_TYPE_RGBA;
	pfd.cColorBits = 32;

	int pf = ChoosePixelFormat(hdc, &pfd);
	SetPixelFormat(hdc, pf, &pfd);
	HGLRC hrc = wglCreateContext(hdc);
	wglMakeCurrent(hdc, hrc);

	const char* version = (const char*)glGetString(GL_VERSION);
	std::cout << "open gl verison:  " << version << std::endl;

	wglDeleteContext(hrc);
	ReleaseDC(GetConsoleWindow(), hdc);

	return 0;
}