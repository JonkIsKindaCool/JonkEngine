#pragma once

#include <vector>
#include "game/renderer/Vertex2D.hpp"

class IMesh
{
public:
    IMesh()          = default;
    virtual ~IMesh() = default;

    virtual const std::vector<Vertex2D>& getVertices() const = 0;
    virtual const std::vector<uint32_t>& getIndices() const = 0;
};