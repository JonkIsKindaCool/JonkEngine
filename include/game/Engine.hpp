#pragma once 

#include <memory>
#include "game/scenes/TitleScene.hpp"
#include "game/backend/VideoBackend.hpp"
#include "game/backend/AudioBackend.hpp"
#include "game/backend/InputBackend.hpp"
#include "game/renderer/Camera2D.hpp"

class Engine
{
public:
    static std::unique_ptr<Scene> scene;
    static std::unique_ptr<Camera2D> projection;

    static double deltaTime;
    static int fps;

    static bool running;
    static void init();
};