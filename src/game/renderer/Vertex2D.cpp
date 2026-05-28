#include "game/renderer/Vertex2D.hpp"

Vertex2D::Vertex2D(glm::vec3 pos, glm::vec4 col, glm::vec2 texCoord, float texIndex, float tilingFactor) : position(pos), color(col), texCoord(texCoord), texIndex(texIndex), tilingFactor(tilingFactor) {}

Vertex2D::~Vertex2D(){}