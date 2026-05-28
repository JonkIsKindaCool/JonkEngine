#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include "game/graphics/Texture.hpp"
#include "game/utils/Logger.hpp"

Texture::Texture(const std::string &path, bool nearest)
{
    stbi_set_flip_vertically_on_load(true);

    unsigned char *data = stbi_load(path.c_str(), &width, &height, &channels, 0);

    if (!data)
    {
        FATAL("[Texture] Failed to load '%s': %s", path.c_str(), stbi_failure_reason());
        return;
    }

    if (width > VideoBackend::maxTextureSize || height > VideoBackend::maxTextureSize)
    {
        FATAL("[Texture] '%s' is too large (%dx%d, max %d)",
              path.c_str(), width, height, VideoBackend::maxTextureSize);
        stbi_image_free(data);
        return;
    }

    GLenum format = (channels == 4) ? GL_RGBA : GL_RGB;

    glGenTextures(1, &m_ID);
    glBindTexture(GL_TEXTURE_2D, m_ID);

    GLint filter = nearest ? GL_NEAREST : GL_LINEAR;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);
}

Texture::~Texture()
{
    if (m_ID)
        glDeleteTextures(1, &m_ID);
}

Texture::Texture(Texture &&other) noexcept
    : m_ID(other.m_ID), width(other.width), height(other.height), channels(other.channels)
{
    other.m_ID = 0;
}

Texture &Texture::operator=(Texture &&other) noexcept
{
    if (this != &other)
    {
        if (m_ID)
            glDeleteTextures(1, &m_ID);
        m_ID = other.m_ID;
        width = other.width;
        height = other.height;
        channels = other.channels;
        other.m_ID = 0;
    }
    return *this;
}

void Texture::bind(uint32_t slot) const
{
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, m_ID);
}

void Texture::unbind() const
{
    glBindTexture(GL_TEXTURE_2D, 0);
}