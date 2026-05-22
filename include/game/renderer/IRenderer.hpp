#pragma once

#include <string>
#include <cinttypes>

#include "game/renderer/Shader.hpp"
#include "game/renderer/Texture.hpp"
#include "game/renderer/DrawCmd.hpp"

class IRenderer {
public:
    virtual ~IRenderer() = default;

    virtual bool init(int width, int height, const std::string& title) = 0;
    virtual void shutdown()                                             = 0;

    virtual void beginFrame()                                          = 0;
    virtual void endFrame()                                            = 0;

    virtual Texture loadTexture(const std::string& path)              = 0;
    virtual void    destroyTexture(Texture& texture)                   = 0;
    virtual Shader  loadShader(const std::string& vert,
                               const std::string& frag)               = 0;

    virtual void draw(const DrawCmd& cmd)                              = 0;
    virtual void drawBatch(const DrawCmd* cmds, size_t count)         = 0;

    virtual void setViewport(int x, int y, int w, int h)              = 0;
    virtual void clear(float r, float g, float b, float a)            = 0;
};