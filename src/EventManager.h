#pragma once

#include <array>
#include <SDL3/SDL_events.h>

class EventManager
{
public:
    EventManager()  = default;
    ~EventManager() = default;

    void PollEvents();

    inline bool GetShouldQuit() const                 { return m_shouldQuit; }
    inline bool IsKeyPressed(SDL_Scancode key) const  { return m_keysPresed[key] && m_prevKeysPressed[key]; }
    inline bool isKeyHeld(SDL_Scancode key) const     { return m_keysPresed[key]; }

private:
    std::array<bool, SDL_SCANCODE_COUNT> m_keysPresed       = {};
    std::array<bool, SDL_SCANCODE_COUNT> m_prevKeysPressed  = {};

    bool m_shouldQuit = false;
};