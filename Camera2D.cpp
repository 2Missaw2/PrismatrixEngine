#include "Camera2D.h"
#include <glm/gtc/matrix_transform.hpp>

Camera2D::Camera2D(float width, float height)
{
    m_Projection = glm::ortho(0.0f, width, 0.0f, height);
    RecalculateView();
}

void Camera2D::SetPosition(const glm::vec2& position)
{
    m_Position = position;
    RecalculateView();
}

void Camera2D::RecalculateView()
{
    m_View = glm::translate(glm::mat4(1.0f),
        glm::vec3(-m_Position, 0.0f));

    m_ViewProjection = m_Projection * m_View;
}
