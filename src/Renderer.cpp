#include <SDL3/SDL.h>

#include <iostream>

#include "Renderer.h"
#include "debug.h"

Renderer::Renderer(SDL_Window* window)
{
    m_renderer = SDL_CALL(SDL_CreateRenderer(window, NULL));

    SDL_CALL(SDL_GetRenderOutputSize(m_renderer, &m_width, &m_height));
}

void Renderer::Present()
{
    SDL_CALL(SDL_RenderPresent(m_renderer));
}

void Renderer::Clear()
{
    SDL_CALL(SDL_SetRenderDrawColor(m_renderer, 15, 15, 15, 255));
    SDL_CALL(SDL_RenderClear(m_renderer));
}

Renderer::~Renderer()
{
    SDL_CALL_VOID(SDL_DestroyRenderer(m_renderer));
}

void Renderer::PointToScreen(float &x, float& y)
{
    x =  x * (m_width  / 2.0f) + (m_width  / 2.0f);
    y = -y * (m_height / 2.0f) + (m_height / 2.0f);
}

void Renderer::DrawPoints(const std::vector<vec3>& vertices)
{    
    std::vector<SDL_FRect> rects(vertices.size());
    for(uint32_t i = 0; i < vertices.size(); i++) {
        float x = vertices[i].x / vertices[i].z;
        float y = vertices[i].y / vertices[i].z;
        
        PointToScreen(x, y);
        
        // 10x10 rect centered on the point
        rects[i] = {x - 2.5f, y - 2.5f, 5.0f, 5.0f};
    }
    SDL_CALL(SDL_SetRenderDrawColor(m_renderer, 255, 255, 255, 255));
    SDL_CALL(SDL_RenderFillRects(m_renderer, rects.data(), rects.size()));
}

void Renderer::DrawLines(const std::vector<vec3>& vertices)
{
    std::vector<SDL_FPoint> points(vertices.size() + 1);
    for(uint32_t i = 0; i < vertices.size(); i++) {
        float x = vertices[i].x / vertices[i].z;
        float y = vertices[i].y / vertices[i].z;
        
        PointToScreen(x, y);
        
        points[i] = {x, y};
    }
    SDL_CALL(SDL_SetRenderDrawColor(m_renderer, 255, 255, 255, 255));
    SDL_CALL(SDL_RenderLines(m_renderer, points.data(), points.size() - 1));
}