#include "game/backend/VideoBackend.hpp"

SDL_Window *VideoBackend::window = nullptr;
SDL_GLContext VideoBackend::context = nullptr;

int VideoBackend::windowWidth = 1280;
int VideoBackend::windowHeight = 720;

int VideoBackend::texUnits = 0;
int VideoBackend::maxTextureSize = 0;
int VideoBackend::maxVertexAttribs = 0;
int VideoBackend::maxUBOBindings = 0;

const GLubyte *VideoBackend::glVendor = nullptr;
const GLubyte *VideoBackend::glRenderer = nullptr;
const GLubyte *VideoBackend::glVersion = nullptr;

bool VideoBackend::vsyncEnabled = true;
bool VideoBackend::fullscreenEnabled = false;
bool VideoBackend::blendEnabled = false;

bool VideoBackend::initBackend()
{
    window = SDL_CreateWindow(
        "JonkEngine",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        windowWidth, windowHeight,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);

    if (!window)
    {
        FATAL("[VideoBackend] Error creating window: %s", SDL_GetError());
        SDL_Quit();
        return false;
    }

    context = SDL_GL_CreateContext(window);
    if (!context)
    {
        SDL_DestroyWindow(window);
        SDL_Quit();
        FATAL("[VideoBackend] Error creating GL context: %s", SDL_GetError());
        return false;
    }

    if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress))
    {
        SDL_GL_DeleteContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();
        FATAL("[VideoBackend] Error initializing GLAD");
        return false;
    }

    SDL_GL_SetSwapInterval(1);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    blendEnabled = true;

    glViewport(0, 0, windowWidth, windowHeight);

    glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &texUnits);
    glGetIntegerv(GL_MAX_TEXTURE_SIZE, &maxTextureSize);
    glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &maxVertexAttribs);
    glGetIntegerv(GL_MAX_UNIFORM_BUFFER_BINDINGS, &maxUBOBindings);

    glVendor = glGetString(GL_VENDOR);
    glRenderer = glGetString(GL_RENDERER);
    glVersion = glGetString(GL_VERSION);

    LOG("[VideoBackend] OpenGL  : %s", glVersion);
    LOG("[VideoBackend] GPU     : %s", glRenderer);
    LOG("[VideoBackend] Vendor  : %s", glVendor);
    LOG("[VideoBackend] TexUnits: %i", texUnits);
    LOG("[VideoBackend] MaxTexSz: %i", maxTextureSize);
    LOG("[VideoBackend] VAttribs: %i", maxVertexAttribs);
    LOG("[VideoBackend] UBOBinds: %i", maxUBOBindings);

    return true;
}

void VideoBackend::closeBackend()
{
    LOG("[VideoBackend] Shutting down...");
    SDL_GL_DeleteContext(context);
    SDL_DestroyWindow(window);
}

void VideoBackend::clear()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void VideoBackend::render()
{
    SDL_GL_SwapWindow(window);
}

void VideoBackend::setVSync(bool enabled)
{
    SDL_GL_SetSwapInterval(enabled ? 1 : 0);
    vsyncEnabled = enabled;
}

void VideoBackend::setFullscreen(bool fullscreen)
{
    SDL_SetWindowFullscreen(window, fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
    fullscreenEnabled = fullscreen;
}

void VideoBackend::setTitle(const char *title)
{
    SDL_SetWindowTitle(window, title);
}

void VideoBackend::setClearColor(float r, float g, float b, float a)
{
    glClearColor(r, g, b, a);
}

void VideoBackend::setBlend(bool enabled)
{
    if (enabled == blendEnabled)
        return;
    enabled ? glEnable(GL_BLEND) : glDisable(GL_BLEND);
    blendEnabled = enabled;
}

void VideoBackend::setBlendMode(GLenum src, GLenum dst)
{
    glBlendFunc(src, dst);
}

bool VideoBackend::isFullscreen()
{
    return fullscreenEnabled;
}
bool VideoBackend::isVSync()
{
    return vsyncEnabled;
}