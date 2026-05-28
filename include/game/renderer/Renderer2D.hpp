#pragma once

#include "glad/glad.h"

class Renderer2D
{
private:
    GLint buffer;
public:
    static void init();

    static void begin();
    
    
    static void flush();

    static void finish();
};