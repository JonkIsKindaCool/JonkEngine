#include "game/graphics/RectangleMesh.hpp"

RectangleMesh::RectangleMesh(float x, float y, float z,
                                     float width, float height, glm::vec4 color,
                                     float tilingFactor)
{
    vertices.reserve(4);

    vertices.push_back(std::make_unique<Vertex2D>(
        glm::vec3(x, y, z), color,
        glm::vec2(0.0f, 0.0f), 0, tilingFactor));

    vertices.push_back(std::make_unique<Vertex2D>(
        glm::vec3(x + width, y, z), color,
        glm::vec2(1.0f, 0.0f), 0, tilingFactor));

    vertices.push_back(std::make_unique<Vertex2D>(
        glm::vec3(x + width, y + height, z), color,
        glm::vec2(1.0f, 1.0f), 0, tilingFactor));

    vertices.push_back(std::make_unique<Vertex2D>(
        glm::vec3(x, y + height, z), color,
        glm::vec2(0.0f, 1.0f), 0, tilingFactor));
}

RectangleMesh::~RectangleMesh()
{
    vertices.clear();
}

const std::vector<std::unique_ptr<Vertex2D>> &
RectangleMesh::getVertices() const
{
    return vertices;
}