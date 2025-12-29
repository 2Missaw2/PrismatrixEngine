#pragma once

#include <glm/glm.hpp>
#include "Camera3D.h"

class Renderer3D
{
public:
    static void Init();
    static void Shutdown();

    static void BeginScene(const Camera3D& camera);
    static void EndScene();

    static void DrawCube(const glm::mat4& transform);

private:
    static unsigned int s_VAO;
    static unsigned int s_VBO;
    static unsigned int s_EBO;
};
