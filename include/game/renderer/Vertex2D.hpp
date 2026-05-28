#pragma once

#include "glm/glm.hpp"

class Vertex2D
{
private:
    /* data */
public:
    glm::vec3 position;   
    glm::vec4 color;
    glm::vec2 texCoord;
    float     texIndex; 
    float     tilingFactor;

    Vertex2D(glm::vec3 pos, glm::vec4 col, glm::vec2 texCoord, float texIndex, float tilingFactor);
    ~Vertex2D();
};


