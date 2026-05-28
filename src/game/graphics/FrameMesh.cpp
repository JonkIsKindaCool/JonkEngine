#include "game/graphics/FrameMesh.hpp"

FrameMesh::FrameMesh(
    float x,
    float y,
    float width,
    float height,
    float u0,
    float v0,
    float u1,
    float v1,
    const glm::vec4& color,
    float tilingFactor)
{
    vertices = {
        { { x,         y,          0.0f }, color, { u0, v0 }, 0.0f, tilingFactor },
        { { x + width, y,          0.0f }, color, { u1, v0 }, 0.0f, tilingFactor },
        { { x + width, y + height, 0.0f }, color, { u1, v1 }, 0.0f, tilingFactor },
        { { x,         y + height, 0.0f }, color, { u0, v1 }, 0.0f, tilingFactor },
    };

    indices = {
        0, 1, 2,
        2, 3, 0
    };
}
