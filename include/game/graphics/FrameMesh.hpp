#pragma once

#include "game/graphics/Mesh.hpp"

class FrameMesh : public Mesh
{
public:
    FrameMesh(
        float x,
        float y,
        float width,
        float height,
        float u0,
        float v0,
        float u1,
        float v1,
        const glm::vec4& color = glm::vec4(1.0f),
        float tilingFactor = 1.0f);
};
