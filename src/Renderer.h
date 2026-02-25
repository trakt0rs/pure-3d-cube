#pragma once

#include <vector>

#include "utils/vec3.h"

class SDL_Window;
class SDL_Renderer;

class Renderer
{
public:
    Renderer(SDL_Window* window);
    ~Renderer();

    void Clear();
    void Present();

    void DrawPoints(const std::vector<vec3>& vertices);
    void DrawLines (const std::vector<vec3>& vertices);

private:
    SDL_Renderer* m_renderer;
    int m_width;
    int m_height;

private:
    void PointToScreen(float& x, float& y);
};