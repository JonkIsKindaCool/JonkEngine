#include "game/renderer/Renderer2D.hpp"
#include "game/Engine.hpp"

bool Engine::running = true;
double Engine::deltaTime = 0;
int Engine::fps = 60;
std::unique_ptr<Scene> Engine::scene = nullptr;
std::unique_ptr<Camera2D> Engine::projection = nullptr;

static void calcLetterbox(int windowW, int windowH, int gameW, int gameH,
                          int &outX, int &outY, int &outW, int &outH)
{
    float scaleX = (float)windowW / gameW;
    float scaleY = (float)windowH / gameH;
    float scale = std::min(scaleX, scaleY);

    outW = (int)(gameW * scale);
    outH = (int)(gameH * scale);
    outX = (windowW - outW) / 2;
    outY = (windowH - outH) / 2;
}

void Engine::init()
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)
    {
        FATAL("[Engine] SDL Init Error: %s", SDL_GetError());
        return;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    Engine::projection = std::make_unique<Camera2D>(0.0f, 1280.f, 0.0f, 720.0f);

    if (!VideoBackend::initBackend() || !AudioBackend::initBackend())
        return;

    Renderer2D::init();

    LOG("[Engine] Jonk engine started successfully");

    Engine::scene = std::make_unique<TitleScene>();
    Engine::scene->create();

    SDL_Event event;
    Uint64 last = SDL_GetPerformanceCounter();

    while (Engine::running)
    {
        Uint64 now = SDL_GetPerformanceCounter();
        Engine::deltaTime = (double)(now - last) / SDL_GetPerformanceFrequency();

        InputBackend::beginFrame();

        while (SDL_PollEvent(&event))
        {
            InputBackend::processEvent(event);
            if (event.type == SDL_QUIT)
                Engine::running = false;
        }

        int winW, winH;
        SDL_GetWindowSize(VideoBackend::window, &winW, &winH);

        int vpX, vpY, vpW, vpH;
        calcLetterbox(winW, winH, 320, 180, vpX, vpY, vpW, vpH);

        glDisable(GL_SCISSOR_TEST);
        glViewport(0, 0, winW, winH);
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glEnable(GL_SCISSOR_TEST);
        glScissor(vpX, vpY, vpW, vpH);
        glViewport(vpX, vpY, vpW, vpH);

        VideoBackend::clear();

        glDisable(GL_SCISSOR_TEST);

        Renderer2D::begin(Engine::projection->getViewProjection());

        Engine::scene->update(Engine::deltaTime);
        Engine::scene->render();

        Renderer2D::flush();

        VideoBackend::render();

        Uint64 frameEnd = SDL_GetPerformanceCounter();
        double frameTime = (double)(frameEnd - now) / SDL_GetPerformanceFrequency();
        double target = 1.0 / Engine::fps;
        if (frameTime < target)
            SDL_Delay((Uint32)((target - frameTime) * 1000));

        last = now;
    }

    LOG("[Engine] Shutting down");
    VideoBackend::closeBackend();
    AudioBackend::closeBackend();
    Renderer2D::shutdown();
    SDL_Quit();
}