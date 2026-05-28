#pragma once

#include <glm/glm.hpp>

struct SpriteFrame
{
    glm::vec2 min = { 0.0f, 0.0f };
    glm::vec2 max = { 1.0f, 1.0f };

    SpriteFrame() = default;

    SpriteFrame(float minX, float minY, float maxX, float maxY)
        : min(minX, minY), max(maxX, maxY)
    {
    }

    static SpriteFrame fromGrid(
        int frameX,
        int frameY,
        int frameWidth,
        int frameHeight,
        int textureWidth,
        int textureHeight)
    {
        float minX = (frameX * frameWidth) / (float)textureWidth;
        float minY = (frameY * frameHeight) / (float)textureHeight;

        float maxX = ((frameX + 1) * frameWidth) / (float)textureWidth;
        float maxY = ((frameY + 1) * frameHeight) / (float)textureHeight;

        return SpriteFrame(minX, minY, maxX, maxY);
    }
};
