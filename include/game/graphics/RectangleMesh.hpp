#pragma once

#include "game/graphics/IMesh.hpp"
#include "game/graphics/SpriteFrame.hpp"

class RectangleMesh : public IMesh
{
private:
    std::vector<Vertex2D> m_Vertices;
    std::vector<uint32_t> m_Indices;

public:
    RectangleMesh(
        float x,
        float y,
        float z,
        float width,
        float height,
        glm::vec4 color,
        const SpriteFrame& frame = SpriteFrame(),
        float tilingFactor = 1.0f);

    const std::vector<Vertex2D>& getVertices() const override;
    const std::vector<uint32_t>& getIndices() const override;
};
