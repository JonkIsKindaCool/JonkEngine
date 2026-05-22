#pragma once 

#include <memory>
#include "game/scenes/TitleScene.hpp"
#include "game/backend/VideoBackend.hpp"
#include "game/backend/AudioBackend.hpp"
#include "game/backend/InputBackend.hpp"

class Engine
{
public:
    static std::unique_ptr<Scene> scene;

    static double deltaTime;
    static int fps;

    static bool running;
    static void init();
};