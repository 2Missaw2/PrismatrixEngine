#pragma once
#include <glm/glm.hpp>

class Camera2D
{
public:
    Camera2D(float width, float height);

    void SetPosition(const glm::vec2& position);
    const glm::vec2& GetPosition() const { return m_Position; }

    const glm::mat4& GetViewProjection() const { return m_ViewProjection; }

private:
    void RecalculateView();

private:
    glm::mat4 m_Projection;
    glm::mat4 m_View;
    glm::mat4 m_ViewProjection;

    glm::vec2 m_Position = { 100.0f, 100.0f };
};
