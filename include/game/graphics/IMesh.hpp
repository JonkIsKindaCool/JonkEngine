#pragma once

#include <memory>
#include <vector>
#include "game/renderer/Vertex2D.hpp"

class IMesh
{
public:
    IMesh() = default;
    virtual ~IMesh() = default;

    virtual const std::vector<std::unique_ptr<Vertex2D>>& getVertices() const = 0;
};