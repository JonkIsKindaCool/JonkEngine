#pragma once
#include <glad/glad.h>
#include <SDL2/SDL.h>
#include "game/utils/Logger.hpp"

class VideoBackend
{
public:
    static SDL_Window*    window;
    static SDL_GLContext  context;

    static int windowWidth;
    static int windowHeight;

    static int texUnits;       
    static int maxTextureSize;   
    static int maxVertexAttribs; 
    static int maxUBOBindings;  

    static const GLubyte* glVendor;
    static const GLubyte* glRenderer;
    static const GLubyte* glVersion;

    static bool vsyncEnabled;
    static bool fullscreenEnabled;
    static bool blendEnabled;

    static bool initBackend();
    static void closeBackend();

    static void clear();
    static void render();

    static void setVSync(bool enabled);
    static void setFullscreen(bool fullscreen);
    static void setTitle(const char* title);
    static void setClearColor(float r, float g, float b, float a = 1.0f);

    static void setBlend(bool enabled);
    static void setBlendMode(GLenum src, GLenum dst);

    static bool  isFullscreen();
    static bool  isVSync();
};