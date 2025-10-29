#define _CRT_SECURE_NO_WARNINGS
#include "canvas2d.h"
#include "my_math.h"
#include <iostream>



vector<Shapes::Rectangle> CropImage(const Image& img, int frameWidth, int frameHeight)
{
    vector<Shapes::Rectangle> frames;

    int cols = img.width / frameWidth;
    int rows = img.height / frameHeight;

    for (int y = 0; y < rows; ++y)
    {
        for (int x = 0; x < cols; ++x)
        {
            Shapes::Rectangle rect;
            rect.x = x * frameWidth;
            rect.y = y * frameHeight;
            rect.width = frameWidth;
            rect.height = frameHeight;

            frames.push_back(rect);
        }
    }

    return frames;
}


Shapes::Rectangle* PlayAnimation(Image& spriteSheet, vector<Shapes::Rectangle>& frames, int startFrame, int endFrame, float animationSpeed, float elapsedTime, const Vector2D& position)
{
    if (frames.empty() || startFrame < 0 || endFrame >= static_cast<int>(frames.size())) return {};

    int frameCount = endFrame - startFrame + 1;

    int currentFrameIndex = startFrame + static_cast<int>(elapsedTime / animationSpeed) % frameCount;

    return &frames[currentFrameIndex];
}





OPGL_Color Canvas2D::ToOpenGLColor(Color color)
{
	OPGL_Color glColor;

	glColor.red = color.r / 255.0f;
	glColor.green = color.g / 255.0f;
	glColor.blue = color.b / 255.0f;
	glColor.alpha = color.a / 255.0f;

	return glColor;
}

void Canvas2D::ApplyCameraTransform()
{
	glTranslatef(0, 0, 0.0f);

	glRotatef(camera.angleDEG, 0.0f, 0.0f, 1.0f);

	glScalef(camera.scale.x, camera.scale.y, 1.0f);

	glTranslatef(-camera.position.x, -camera.position.y, 0.0f);
}

GLuint Canvas2D::CreateTextureFromImage(const Image& image)
{
	GLuint textureID;

	vector<unsigned char> tempData = image.data;

	for (size_t i = 0; i < tempData.size(); i += 4)
	{
		tempData[i + 3] = static_cast<unsigned char>(tempData[i + 3] * (image.alpha / 255.0f));
	}

	glGenTextures(1, &textureID);
	glBindTexture(GL_TEXTURE_2D, textureID);

	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, image.width, image.height, 0,
		GL_RGBA, GL_UNSIGNED_BYTE, tempData.data());

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

	glBindTexture(GL_TEXTURE_2D, 0);

	return textureID;
}


void Canvas2D::CenterCamera()
{

#ifdef  _WIN32

	RECT rect;
	GetClientRect(hwnd, &rect);

	glViewport(0, 0, rect.right, rect.bottom);

	float halfWidth = rect.right * 0.5f / camera.scale.x;
	float halfHeight = rect.bottom * 0.5f / camera.scale.y;

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glOrtho(
		camera.position.x - halfWidth, camera.position.x + halfWidth,
		camera.position.y + halfHeight, camera.position.y - halfHeight,
		-1.0, 1.0
	);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

#endif //  _WIN32
	
}

void Canvas2D::RestoreCameraTransform()
{
	glPopMatrix();
}

void Canvas2D::BeginCameraTransform()
{
	glPushMatrix();
	ApplyCameraTransform();
}

void Canvas2D::Init_OpenGL_Win(HWND hwnd)
{
	RECT rect;
	GetClientRect(hwnd, &rect);

	this->hwnd = hwnd;

	hdc = GetDC(hwnd);

	PIXELFORMATDESCRIPTOR pfd = { 0 };
	pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
	pfd.nVersion = 1;
	pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;

	pfd.iPixelType = PFD_TYPE_RGBA;

	pfd.cColorBits = 32;
	pfd.cRedBits = 8;
	pfd.cGreenBits = 8;
	pfd.cBlueBits = 8;
	pfd.cAlphaBits = 8;

	int pf = ChoosePixelFormat(hdc, &pfd);
	SetPixelFormat(hdc, pf, &pfd);

	hrc = wglCreateContext(hdc);
	wglMakeCurrent(hdc, hrc);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	CenterCamera();
}

void Canvas2D::Destroy_OpenGL_Win()
{
	wglMakeCurrent(NULL, NULL);
	wglDeleteContext(hrc);
}


void Canvas2D::ClearCanvas(Color color)
{
	OPGL_Color glColor = ToOpenGLColor(color);

	glClearColor(glColor.red, glColor.green, glColor.blue, glColor.alpha);
	glClear(GL_COLOR_BUFFER_BIT);
}


void Canvas2D::Present()
{
#ifdef  _WIN32

	SwapBuffers(hdc);

#endif //  _WIN32
}

void Canvas2D::Resize()
{
#ifdef  _WIN32
	RECT rect;
	GetClientRect(hwnd, &rect);
	glViewport(0, 0, rect.right, rect.bottom);

#endif //  _WIN32
}

void Canvas2D::DrawLine(const Vector2D& startPos, const Vector2D& endPos, const Color& color, int thickness)
{
	if (thickness <= 0) thickness = 1;

	OPGL_Color glColor = ToOpenGLColor(color);

	glColor4f(glColor.red, glColor.green, glColor.blue, glColor.alpha);

	glLineWidth(static_cast<GLfloat>(thickness));

	glBegin(GL_LINES);
	glVertex2f(startPos.x, startPos.y);
	glVertex2f(endPos.x, endPos.y);
	glEnd();

	glLineWidth(1.0f);
}

void Canvas2D::DrawPolygon(const vector<Vector2D*> vertices, const Color& color)
{
	if (vertices.size() < 3) return;

	OPGL_Color glColor = ToOpenGLColor(color);

	glColor4f(glColor.red, glColor.green, glColor.blue, glColor.alpha);

	glBegin(GL_POLYGON);
	
	for (size_t i = 0; i < vertices.size(); i++)
	{
		glVertex2f(vertices[i]->x, vertices[i]->y);
	}

	glEnd();
}

void Canvas2D::DrawRect(const Shapes::Rectangle& rect, const Color color, float angle, const Vector2D& scale)
{
	OPGL_Color glColor = ToOpenGLColor(color);

	glColor4f(glColor.red, glColor.green, glColor.blue, glColor.alpha);

	glPushMatrix();

	glTranslatef(rect.x + rect.width * 0.5f,
		rect.y + rect.height * 0.5f, 0.0f);

	glScalef(scale.x, scale.y, 1.0f);

	glRotatef(angle, 0.0f, 0.0f, 1.0f);

	glBegin(GL_QUADS);

	glVertex2f(-rect.width * 0.5f, -rect.height * 0.5f);
	glVertex2f(rect.width * 0.5f, -rect.height * 0.5f);
	glVertex2f(rect.width * 0.5f, rect.height * 0.5f);
	glVertex2f(-rect.width * 0.5f, rect.height * 0.5f);

	glEnd();

	glPopMatrix();
}

void Canvas2D::DrawCircle(const Shapes::Circle& circle, const Color color, float angle, const Vector2D& scale)
{
	OPGL_Color glColor = ToOpenGLColor(color);

	glColor4f(glColor.red, glColor.green, glColor.blue, glColor.alpha);

	glPushMatrix();

	glTranslatef(circle.x + circle.radius * 0.5f,
		circle.y + circle.radius * 0.5f, 0.0f);

	glScalef(scale.x, scale.y, 1.0f);

	glRotatef(angle, 0.0f, 0.0f, 1.0f);

	glBegin(GL_TRIANGLE_FAN);
	glVertex2f(0.0f, 0.0f);

	int segments = 32;

	for (int i = 0; i <= segments; ++i)
	{
		float cAngle = 2.0f * PI * i / segments;
		float x = cosf(cAngle) * circle.radius;
		float y = sinf(cAngle) * circle.radius;
		glVertex2f(x, y);
	}

	glEnd();

	glPopMatrix();
}

void Canvas2D::DrawTriangle(const Shapes::Triangle& triangle, const Color color, float angle, const Vector2D& scale)
{
	OPGL_Color glColor = ToOpenGLColor(color);

	glColor4f(glColor.red, glColor.green, glColor.blue, glColor.alpha);

	glPushMatrix();

	glTranslatef(triangle.x,
		triangle.y, 0.0f);

	glScalef(scale.x, scale.y, 1.0f);

	glRotatef(angle, 0.0f, 0.0f, 1.0f);

	glBegin(GL_TRIANGLES);

	float halfBase = triangle.base * 0.5f;
	
	glVertex2f(-halfBase, 0.0f);
	glVertex2f(halfBase, 0.0f);
	glVertex2f(0.0f, -triangle.height);

	glEnd();

	glPopMatrix();
}

void Canvas2D::DrawPolygonOutline(const vector<Vector2D*> vertices, const Color& color)
{
	if (vertices.size() < 3) return;

	OPGL_Color glColor = ToOpenGLColor(color);

	glColor4f(glColor.red, glColor.green, glColor.blue, glColor.alpha);

	glBegin(GL_LINE_LOOP);

	for (size_t i = 0; i < vertices.size(); i++)
	{
		glVertex2f(vertices[i]->x, vertices[i]->y);
	}

	glEnd();
}

void Canvas2D::DrawRectOutline(const Shapes::Rectangle& rect, const Color color, float angle, const Vector2D& scale)
{
	OPGL_Color glColor = ToOpenGLColor(color);

	glColor4f(glColor.red, glColor.green, glColor.blue, glColor.alpha);

	glPushMatrix();

	glTranslatef(rect.x + rect.width * 0.5f,
		rect.y + rect.height * 0.5f, 0.0f);

	glScalef(scale.x, scale.y, 1.0f);

	glRotatef(angle, 0.0f, 0.0f, 1.0f);

	glBegin(GL_LINE_LOOP);

	glVertex2f(-rect.width * 0.5f, -rect.height * 0.5f);
	glVertex2f(rect.width * 0.5f, -rect.height * 0.5f);
	glVertex2f(rect.width * 0.5f, rect.height * 0.5f);
	glVertex2f(-rect.width * 0.5f, rect.height * 0.5f);

	glEnd();

	glPopMatrix();
}

void Canvas2D::DrawCircleOutline(const Shapes::Circle& circle, const Color color, float angle, const Vector2D& scale)
{
	OPGL_Color glColor = ToOpenGLColor(color);

	glColor4f(glColor.red, glColor.green, glColor.blue, glColor.alpha);

	glPushMatrix();

	glTranslatef(circle.x + circle.radius * 0.5f,
		circle.y + circle.radius * 0.5f, 0.0f);

	glScalef(scale.x, scale.y, 1.0f);

	glRotatef(angle, 0.0f, 0.0f, 1.0f);

	glBegin(GL_LINE_LOOP);
	glVertex2f(0.0f, 0.0f);

	int segments = 32;

	for (int i = 0; i <= segments; ++i)
	{
		float cAngle = 2.0f * PI * i / segments;
		float x = cosf(cAngle) * circle.radius;
		float y = sinf(cAngle) * circle.radius;
		glVertex2f(x, y);
	}

	glEnd();

	glPopMatrix();
}

void Canvas2D::DrawTriangleOutline(const Shapes::Triangle& triangle, const Color color, float angle, const Vector2D& scale)
{
	OPGL_Color glColor = ToOpenGLColor(color);

	glColor4f(glColor.red, glColor.green, glColor.blue, glColor.alpha);

	glPushMatrix();

	glTranslatef(triangle.x,
		triangle.y, 0.0f);

	glScalef(scale.x, scale.y, 1.0f);

	glRotatef(angle, 0.0f, 0.0f, 1.0f);

	glBegin(GL_LINE_LOOP);

	float halfBase = triangle.base * 0.5f;

	glVertex2f(-halfBase, 0.0f);
	glVertex2f(halfBase, 0.0f);
	glVertex2f(0.0f, -triangle.height);

	glEnd();

	glPopMatrix();
}

Image Canvas2D::LoadImg(const string& filepath)
{
	FILE* file = fopen(filepath.c_str(), "rb");

	if (!file)
	{
		cerr << " Could not open file :( " << " Location: " << filepath << endl;
		return {};
	}

	unsigned char header[18];

	fread(header, 1, 18, file);

	int width = header[12] | (header[13] << 8);
	int height = header[14] | (header[15] << 8);

	int bpp = header[16];

	int imageType = header[2];

	if ((imageType != 2 && imageType != 10) || (bpp != 24 && bpp != 32))
	{
		fclose(file);
		return {};
	}

	int pixelSize = bpp / 8;
	int pixelCount = width * height;

	Image img;
	img.width = width;
	img.height = height;
	img.alpha = 1.0f;

	img.data.resize(pixelCount * Image::CHANNELS);

	if (imageType == 2)
	{
		vector<unsigned char> raw(pixelCount * pixelSize);
		fread(raw.data(), 1, raw.size(), file);

		for (int i = 0; i < pixelCount; ++i)
		{
			int src = i * pixelSize;
			int dst = ((height - 1 - (i / width)) * width + (i % width)) * Image::CHANNELS;

			img.data[dst + 0] = raw[src + 2]; //R
			img.data[dst + 1] = raw[src + 1]; //G
			img.data[dst + 2] = raw[src + 0]; //B
			img.data[dst + 3] = (pixelSize == 4) ? raw[src + 3] : 255; //A

		}
	}
	else if (imageType == 10)
	{
		int currentPixel = 0;

		while (currentPixel < pixelCount)
		{
			unsigned char packetHeader;
			fread(&packetHeader, 1, 1, file);
			int count = (packetHeader & 0x7F) + 1;

			if (packetHeader & 0x80)
			{
				unsigned char pixel[4] = { 255,255,255,255 };

				fread(pixel, 1, pixelSize, file);

				for (int i = 0; i < count && currentPixel < pixelCount; ++i, ++currentPixel)
				{
					int dst = ((height - 1 - (currentPixel / width)) * width + (currentPixel % width)) * Image::CHANNELS;

					img.data[dst + 0] = pixel[2];
					img.data[dst + 1] = pixel[1];
					img.data[dst + 2] = pixel[0];
					img.data[dst + 3] = (pixelSize == 4) ? pixel[3] : 255;
				}
			}
			else
			{
				

				for (int i = 0; i < count && currentPixel < pixelCount; ++i, ++currentPixel)
				{
					unsigned char pixel[4] = { 255,255,255,255 };

					fread(pixel, 1, pixelSize, file);

					int dst = ((height - 1 - (currentPixel / width)) * width + (currentPixel % width)) * Image::CHANNELS;

					img.data[dst + 0] = pixel[2];
					img.data[dst + 1] = pixel[1];
					img.data[dst + 2] = pixel[0];
					img.data[dst + 3] = (pixelSize == 4) ? pixel[3] : 255;
				}
			}
		}
	}

	fclose(file);

	return img;
}

void Canvas2D::DrawImage(const Image& image, const Vector2D& position, const Shapes::Rectangle* sourceRect, float angle, const Vector2D& scale)
{
	GLuint textureID = CreateTextureFromImage(image);

	glEnable(GL_TEXTURE_2D);
	glBindTexture(GL_TEXTURE_2D, textureID);

	glPushMatrix();
	glTranslatef(position.x, position.y, 0.0f);
	glRotatef(angle, 0.0f, 0.0f, 0.0f);
	glScalef(scale.x, scale.y, 1.0f);

	float texX = 0.0f, texY = 0.0f;
	float texW = 1.0f, texH = 1.0f;

	float quadW = image.width;
	float quadH = image.height;

	if (sourceRect)
	{
		texX = sourceRect->x / (float)image.width;
		texY = sourceRect->y / (float)image.height;
		texW = sourceRect->width / (float)image.width;
		texH = sourceRect->height / (float)image.height;

		quadW = sourceRect->width;
		quadH = sourceRect->height;
	}

	glColor4f(1, 1, 1, 1);

	glBegin(GL_QUADS);
	glTexCoord2f(texX, texY + texH); glVertex2f(0, 0);
	glTexCoord2f(texX + texW, texY + texH); glVertex2f(quadW, 0);
	glTexCoord2f(texX + texW, texY); glVertex2f(quadW, quadH);
	glTexCoord2f(texX, texY); glVertex2f(0, quadH);
	glEnd();

	glPopMatrix();

	glDisable(GL_TEXTURE_2D);
	glDeleteTextures(1, &textureID);
}

void Canvas2D::DrawTxt(const string& text, const Shapes::Rectangle textArea, const Color& color, float angle, const Vector2D& scale)
{
}

Vector2D Canvas2D::ScreenToWorld()
{
#ifdef  _WIN32

	RECT rect;

	GetClientRect(hwnd, &rect);

	

#endif //  _WIN32


	return Vector2D();
}

Vector2D Canvas2D::WorldToScreen()
{
#ifdef  _WIN32

	RECT rect;

	GetClientRect(hwnd, &rect);

#endif //  _WIN32
	return Vector2D();
}
