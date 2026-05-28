#pragma once

#include <vector>
#include <glm/glm.hpp>

#include "game/renderer/Vertex2D.hpp"

class Mesh
{
public:
    std::vector<Vertex2D> vertices;
    std::vector<uint32_t> indices;

    Mesh() = default;
    virtual ~Mesh() = default;
};
