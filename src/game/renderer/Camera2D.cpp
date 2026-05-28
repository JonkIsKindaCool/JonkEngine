#include "game/renderer/Camera2D.hpp"

#include <glm/gtc/matrix_transform.hpp>

Camera2D::Camera2D(float left, float right, float bottom, float top)
    : m_Left(left), m_Right(right), m_Bottom(bottom), m_Top(top)
{
    m_Projection = glm::ortho(left, right, bottom, top, -1.0f, 1.0f);
    recalculate();
}

void Camera2D::setPosition(const glm::vec2& position)
{
    m_Position = position;
    recalculate();
}

void Camera2D::setZoom(float zoom)
{
    m_Zoom = zoom;
    m_Projection = glm::ortho(
        m_Left  / zoom, m_Right / zoom,
        m_Bottom / zoom, m_Top  / zoom,
        -1.0f, 1.0f);
    recalculate();
}

void Camera2D::recalculate()
{
    glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(m_Position, 0.0f));
    m_View           = glm::inverse(transform);
    m_ViewProjection = m_Projection * m_View;
}