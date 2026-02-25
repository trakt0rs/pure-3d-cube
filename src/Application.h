#pragma once

#include "inttypes.h"
#include "EventManager.h"
#include "Renderer.h"

class SDL_Window;

class Application
{
public:
    Application(const char* title, uint32_t width, uint32_t height);
    ~Application();

    void Run();

private:
    SDL_Window* m_window    = nullptr;
    bool m_shouldQuit       = false;

    EventManager m_eventManager;
    Renderer* m_renderer = nullptr;

    float m_rotation = 0.0f;
};