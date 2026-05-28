#pragma once

#include <string>
#include <glad/glad.h>
#include "game/backend/VideoBackend.hpp"

class Texture
{
private:
    unsigned int m_ID = 0;

public:
    int width    = 0;
    int height   = 0;
    int channels = 0;

    Texture() = default;
    Texture(const std::string& path, bool nearest = false);

    ~Texture();

    Texture(const Texture&)            = delete;
    Texture& operator=(const Texture&) = delete;

    Texture(Texture&& other) noexcept;
    Texture& operator=(Texture&& other) noexcept;

    void bind(uint32_t slot = 0) const;
    void unbind() const;

    unsigned int getID() const { return m_ID; }
    bool isValid()       const { return m_ID != 0; }
};