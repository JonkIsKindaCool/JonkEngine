#define STB_IMAGE_IMPLEMENTATION

#include "game/graphics/Texture.hpp"
#include "stb_image.h"

Texture::Texture(const std::string &path, bool nearest)
{
    unsigned char *data = stbi_load(path.c_str(), &width, &height, &channels, 0);

    if (!data)
    {
        FATAL("[Texture] Failed to load %s: %s", path.c_str(), stbi_failure_reason());
        return;
    }

    if (width > VideoBackend::maxTextureSize || height > VideoBackend::maxTextureSize)
    {
        FATAL("[Texture] Texture in %s is too big (%dx%d, max %d)", path.c_str(), width, height, VideoBackend::maxTextureSize);
        stbi_image_free(data);
        return;
    }

    GLenum format = (channels == 4) ? GL_RGBA : GL_RGB;

    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, nearest ? GL_NEAREST : GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, nearest ? GL_NEAREST : GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);
}

Texture::~Texture()
{
    glDeleteTextures(1, &id);
}

void Texture::bind()
{
    glBindTexture(GL_TEXTURE_2D, id);
}

void Texture::unbind()
{
    glBindTexture(GL_TEXTURE_2D, 0);
}