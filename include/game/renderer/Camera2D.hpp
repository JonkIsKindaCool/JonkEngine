#pragma once

#include <glm/glm.hpp>

class Camera2D
{
public:
    Camera2D(float left, float right, float bottom, float top);

    void setPosition(const glm::vec2& position);
    void setZoom(float zoom);

    const glm::vec2& getPosition() const { return m_Position; }
    float            getZoom()     const { return m_Zoom; }

    const glm::mat4& getViewProjection() const { return m_ViewProjection; }

private:
    void recalculate();

    glm::mat4 m_Projection     = glm::mat4(1.0f);
    glm::mat4 m_View           = glm::mat4(1.0f);
    glm::mat4 m_ViewProjection = glm::mat4(1.0f);

    glm::vec2 m_Position = { 0.0f, 0.0f };
    float     m_Zoom     = 1.0f;

    float m_Left, m_Right, m_Bottom, m_Top;
};