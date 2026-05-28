#pragma once

#include <glm/glm.hpp>

#include "game/graphics/Mesh.hpp"
#include "game/graphics/Texture.hpp"

class Renderer2D
{
public:
    static void init();
    static void shutdown();

    static void begin(const glm::mat4& camera);
    static void flush();

    static void drawMesh(
        const Mesh& mesh,
        const Texture* texture = nullptr);
};
