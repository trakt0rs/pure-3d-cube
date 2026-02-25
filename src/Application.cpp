#include <SDL3/SDL.h>
#include <stdio.h>
#include <vector>

#include "Application.h"
#include "utils/mat4.h"
#include "debug.h"

const std::vector<vec3> cubeVertices = {
    { 1.0f,  1.0f,  1.0f},
    {-1.0f,  1.0f,  1.0f},
    {-1.0f, -1.0f,  1.0f},
    { 1.0f, -1.0f,  1.0f},
    { 1.0f,  1.0f,  1.0f},
    { 1.0f,  1.0f, -1.0f},
    {-1.0f,  1.0f, -1.0f},
    {-1.0f, -1.0f, -1.0f},
    { 1.0f, -1.0f, -1.0f},
    { 1.0f,  1.0f, -1.0f},
    {-1.0f,  1.0f, -1.0f},
    {-1.0f,  1.0f,  1.0f},
    {-1.0f, -1.0f,  1.0f},
    {-1.0f, -1.0f, -1.0f},
    { 1.0f, -1.0f, -1.0f},
    { 1.0f, -1.0f,  1.0f},
};

Application::Application(const char* title, uint32_t width, uint32_t height)
{
    if(!SDL_CALL(SDL_Init(SDL_INIT_VIDEO))) {
        m_shouldQuit = true;
        return;
    }

    m_window = SDL_CALL(SDL_CreateWindow(title, width, height, SDL_WINDOW_HIDDEN));
    if(m_window == nullptr) {
        m_shouldQuit = true;
        return;
    }

    m_renderer = new Renderer(m_window);

    SDL_CALL(SDL_ShowWindow(m_window));
}

void Application::Run()
{
    uint64_t lastTime = SDL_CALL(SDL_GetPerformanceCounter());
    uint64_t frequency = SDL_GetPerformanceFrequency();
    const double targetFrameTime = 1.0 / 60.0;

    SDL_Event evt;
    while(!m_shouldQuit) {
        uint64_t currentTime = SDL_CALL(SDL_GetPerformanceCounter());
        double deltaTime = static_cast<double>(currentTime - lastTime) / static_cast<double>(frequency);
        lastTime = currentTime;

        m_eventManager.PollEvents();
        m_renderer->Clear();

        {
            m_rotation += 0.3f * deltaTime;
            mat4 transform = mat4::transform({0.0f, 0.0f, 5.0f}, {m_rotation, m_rotation, 0.0f}, {1.0f, 1.0f, 1.0f});
            
            std::vector<vec3> transformedVertices;
            transformedVertices.reserve(cubeVertices.size());
            for(const auto& v : cubeVertices) {
                transformedVertices.push_back(transform * v);
            }
            m_renderer->DrawLines(transformedVertices);
        }

        m_renderer->Present();
        m_shouldQuit = m_eventManager.GetShouldQuit();

        uint64_t endTime = SDL_CALL(SDL_GetPerformanceCounter());
        double frameTime = static_cast<double>(endTime - currentTime) / static_cast<double>(frequency);
        if(frameTime < targetFrameTime) {
            SDL_CALL_VOID(SDL_Delay(static_cast<uint32_t>((targetFrameTime - frameTime) * 1000.0)));
        }
    }
}

Application::~Application()
{
    SDL_CALL_VOID(SDL_DestroyWindow(m_window));
    delete m_renderer;
    SDL_CALL_VOID(SDL_Quit());
}