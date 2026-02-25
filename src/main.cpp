#include "Application.h"

#include <SDL3/SDL.h>
#include <stdio.h>

int main()
{
    Application app("Pure 3D Cube", 800, 800);
    app.Run();
}