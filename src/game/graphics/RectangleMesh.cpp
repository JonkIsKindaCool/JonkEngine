#include "game/graphics/RectangleMesh.hpp"

RectangleMesh::RectangleMesh(
    float x,
    float y,
    float z,
    float width,
    float height,
    glm::vec4 color,
    const SpriteFrame& frame,
    float tilingFactor)
{
    m_Vertices = {
        { { x,         y,          z }, color, { frame.min.x, frame.min.y }, 0.0f, tilingFactor },
        { { x + width, y,          z }, color, { frame.max.x, frame.min.y }, 0.0f, tilingFactor },
        { { x + width, y + height, z }, color, { frame.max.x, frame.max.y }, 0.0f, tilingFactor },
        { { x,         y + height, z }, color, { frame.min.x, frame.max.y }, 0.0f, tilingFactor },
    };

    m_Indices = {
        0, 1, 2,
        2, 3, 0
    };
}

const std::vector<Vertex2D>& RectangleMesh::getVertices() const
{
    return m_Vertices;
}

const std::vector<uint32_t>& RectangleMesh::getIndices() const
{
    return m_Indices;
}
