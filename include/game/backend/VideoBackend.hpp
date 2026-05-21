#pragma once
#include <glad/glad.h>
#include "game/utils/Logger.hpp"
#include <iostream>
#include "SDL2/SDL.h"

class VideoBackend
{
public:
    static SDL_Window* window;
    static SDL_GLContext context;

    static bool initBackend();
    static void closeBackend();

    static void clear();
    static void render();
};