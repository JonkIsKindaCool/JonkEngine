#include "game/backend/VideoBackend.hpp"

SDL_Window *VideoBackend::window = nullptr;
SDL_GLContext VideoBackend::context = nullptr;

bool VideoBackend::initBackend()
{
    VideoBackend::window = SDL_CreateWindow(
        "AlePsych",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1280, 720,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

    if (!VideoBackend::window)
    {
        fatal("[Video Backend] Error creating the window %s", SDL_GetError());
        SDL_Quit();
        return false;
    }

    VideoBackend::context = SDL_GL_CreateContext(VideoBackend::window);
    if (!VideoBackend::context)
    {
        SDL_DestroyWindow(VideoBackend::window);
        SDL_Quit();
        fatal("Video Backend: Error creating the gl context %s", SDL_GetError());
        return false;
    }

    SDL_GL_SetSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
    {
        SDL_GL_DeleteContext(VideoBackend::context);
        SDL_DestroyWindow(VideoBackend::window);
        SDL_Quit();
        fatal("Video Backend: Error initializing GLAD");
        return false;
    }

    log("[Video Backend] Using OpenGL %s", glGetString(GL_VERSION));
    log("[Video Backend] GPU %s", glGetString(GL_RENDERER));

    return true;
}

void VideoBackend::closeBackend()
{
    SDL_GL_DeleteContext(VideoBackend::context);
    SDL_DestroyWindow(VideoBackend::window);

    log("[Video Backend] Closing");
}

void VideoBackend::clear()
{
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
void VideoBackend::render()
{
    SDL_GL_SwapWindow(VideoBackend::window);
}