#pragma once

#include "game/graphics/IMesh.hpp"

class RectangleMesh : public IMesh
{
private:
    std::vector<std::unique_ptr<Vertex2D>> vertices;

public:
    RectangleMesh(float x, float y, float z,
                      float width, float height, glm::vec4 color,
                      float tilingFactor);
    ~RectangleMesh();

    const std::vector<std::unique_ptr<Vertex2D>> &getVertices() const override;
};