#include "EventManager.h"

#include "debug.h"

void EventManager::PollEvents()
{
    m_prevKeysPressed = m_keysPresed;

    SDL_Event evt;
    while(SDL_CALL(SDL_PollEvent(&evt))) {
        switch(evt.type) {
            case SDL_EVENT_QUIT:
                m_shouldQuit = true;
                break;
            case SDL_EVENT_KEY_DOWN:
                m_keysPresed[evt.key.scancode] = true;
                break;
            case SDL_EVENT_KEY_UP:
                m_keysPresed[evt.key.scancode] = false;
                break;
        }
    }
}