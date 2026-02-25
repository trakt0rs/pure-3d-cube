#pragma once
#include <SDL3/SDL.h>
#include <iostream>

static void SDLCheckError(const char* function, const char* file, int line) {
    const char* error = SDL_GetError();
    if (error && *error != '\0') {
        std::cerr << "[SDL Error] " << function 
                  << " " << error 
                  << " " << file << ":" << line << std::endl;
        SDL_ClearError();
    }
}

// For void functions
#define SDL_CALL_VOID(x)                    \
    x;                                      \
    SDLCheckError(#x, __FILE__, __LINE__)

// For functions that return a value
#define SDL_CALL(x)                             \
    [&]() {                                     \
        auto _r = (x);                          \
        SDLCheckError(#x, __FILE__, __LINE__);  \
        return _r;                              \
    }()
