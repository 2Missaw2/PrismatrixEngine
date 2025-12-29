#include "Camera3D.h"
#include "Input.h"
#include <glm/gtc/matrix_transform.hpp>
#include <GLFW/glfw3.h>

Camera3D::Camera3D(float fov, float aspect, float nearClip, float farClip)
    : m_FOV(fov), m_Aspect(aspect), m_Near(nearClip), m_Far(farClip)
{
    m_Projection = glm::perspective(glm::radians(m_FOV), m_Aspect, m_Near, m_Far);
    RecalculateView();
}

void Camera3D::OnUpdate(float dt)
{
    float velocity = m_MoveSpeed * dt;

    glm::vec3 front;
    front.x = cos(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
    front.y = sin(glm::radians(m_Pitch));
    front.z = sin(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
    front = glm::normalize(front);

    glm::vec3 right = glm::normalize(glm::cross(front, glm::vec3(0, 1, 0)));

    if (Input::IsKeyPressed(GLFW_KEY_W)) m_Position += front * velocity;
    if (Input::IsKeyPressed(GLFW_KEY_S)) m_Position -= front * velocity;
    if (Input::IsKeyPressed(GLFW_KEY_A)) m_Position -= right * velocity;
    if (Input::IsKeyPressed(GLFW_KEY_D)) m_Position += right * velocity;

    RecalculateView();
}

void Camera3D::OnMouseMove(float xOffset, float yOffset)
{
    xOffset *= m_MouseSensitivity;
    yOffset *= m_MouseSensitivity;

    m_Yaw   += xOffset;
    m_Pitch += yOffset;

    // Clamp pitch
    if (m_Pitch > 89.0f)  m_Pitch = 89.0f;
    if (m_Pitch < -89.0f) m_Pitch = -89.0f;

    RecalculateView();
}

void Camera3D::RecalculateView()
{
    glm::vec3 front;
    front.x = cos(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
    front.y = sin(glm::radians(m_Pitch));
    front.z = sin(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
    front = glm::normalize(front);

    m_View = glm::lookAt(m_Position, m_Position + front, glm::vec3(0, 1, 0));
    m_ViewProjection = m_Projection * m_View;
}
