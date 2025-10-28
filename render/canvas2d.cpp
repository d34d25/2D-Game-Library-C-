#include "canvas2d.h"

vector<Shapes::Rectangle> CropImage(const Image& img, int frameWidth, int frameHeight)
{
    vector<Shapes::Rectangle> frames;

    int cols = img.width / frameWidth;
    int rows = img.height / frameHeight;

    for (int y = 0; y < rows; ++y)
    {
        for (int x = 0; x < cols; ++x)
        {
            Shapes::Rectangle rect; //maybe this can be outside the loop
            rect.x = x * frameWidth;
            rect.y = y * frameHeight;
            rect.widht = frameWidth;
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
