#include "game/Engine.hpp"

bool Engine::running = true;
double Engine::deltaTime = 0;
int Engine::fps = 60;

void Engine::init()
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)
    {
        std::cerr << "SDL_Init error: " << SDL_GetError() << "\n";
        return;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    if (!VideoBackend::initBackend() || !AudioBackend::initBackend())
    {
        return;
    }

    log("Engine: Jonk engine started successfully");

    error("Engine: Probando wi");

    SDL_Event event;

    Uint64 last = 0;

    while (Engine::running)
    {
        Uint64 now = SDL_GetPerformanceCounter();
        Engine::deltaTime = (float)(now - last) / SDL_GetPerformanceFrequency();

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                Engine::running = false;
        }

        VideoBackend::clear();

        VideoBackend::render();

        last = now;

        SDL_Delay(static_cast<Uint32>(1000 / Engine::fps));
    }

    VideoBackend::closeBackend();
    AudioBackend::closeBackend();
    SDL_Quit();

    log("Engine: Shutting down");
}