#pragma once

#include <string>
#include "glad/glad.h"
#include "game/backend/VideoBackend.hpp"

class Texture
{
private:
    unsigned int id;

public:
    int width;
    int height;
    int channels;

    Texture(const std::string& path, bool nearest);

    void bind();
    void unbind();

    ~Texture();
};