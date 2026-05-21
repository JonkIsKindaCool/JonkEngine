#pragma once 
#include "game/backend/VideoBackend.hpp"
#include "game/backend/AudioBackend.hpp"
#include "game/backend/InputBackend.hpp"

class Engine
{
public:
    static double deltaTime;
    static int fps;

    static bool running;
    static void init();
};