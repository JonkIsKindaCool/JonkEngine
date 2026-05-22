#pragma once

#include "glm/glm.hpp"

typedef struct Vertex2D {
    glm::vec3 position;   
    glm::vec4 color;
    glm::vec2 texCoord;
    float     texIndex; 
    float     tilingFactor;
} Vertex2D;