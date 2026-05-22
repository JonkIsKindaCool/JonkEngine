#pragma once
#include "game/renderer/IRenderer.hpp"

class OpenGLRenderer : public IRenderer {
public:
    bool init(int width, int height, const std::string& title) override;
    void shutdown()                                             override;
    void beginFrame()                                          override;
    void endFrame()                                            override;

    Texture loadTexture(const std::string& path)              override;

    void    destroyTexture(Texture& texture)                   override;

    Shader  loadShader(const std::string& vert,
                       const std::string& frag)               override;
                       
    void draw(const DrawCmd& cmd)                              override;
    void drawBatch(const DrawCmd* cmds, size_t count)         override;
    void setViewport(int x, int y, int w, int h)              override;
    void clear(float r, float g, float b, float a)            override;

private:
    uint32_t vao, vbo;
    uint32_t defaultShader;
};