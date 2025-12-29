#pragma once
#include <glm/glm.hpp>

class Camera3D
{
public:
    Camera3D(float fov, float aspect, float nearClip, float farClip);

    void OnUpdate(float dt);
    void OnMouseMove(float xOffset, float yOffset);

    const glm::mat4& GetViewProjection() const { return m_ViewProjection; }
    const glm::vec3& GetPosition() const { return m_Position; }

private:
    void RecalculateView();

private:
    // Camera state
    glm::vec3 m_Position = { 0.0f, 0.0f, 3.0f };
    float m_Yaw   = -90.0f;
    float m_Pitch = 0.0f;

    float m_FOV;
    float m_Aspect;
    float m_Near, m_Far;

    float m_MoveSpeed = 5.0f;
    float m_MouseSensitivity = 0.1f;

    // Matrices
    glm::mat4 m_View;
    glm::mat4 m_Projection;
    glm::mat4 m_ViewProjection;
};
