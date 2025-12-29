#pragma once

#include <glm/glm.hpp>
#include "Camera2D.h"

class Renderer2D
{
public:
    // Lifecycle
    static void Init();
    static void Shutdown();

    // Scene
    static void BeginScene(const Camera2D& camera);
    static void EndScene();

    // Primitives
    static void DrawQuad(
        const glm::vec2& position,
        const glm::vec2& size
    );

    static constexpr uint32_t MaxQuads = 1000;
    static constexpr uint32_t MaxVertices = MaxQuads * 4;
    static constexpr uint32_t MaxIndices  = MaxQuads * 6;

    static struct QuadVertex
    {
        glm::vec2 Position;
        glm::vec2 UV;
    }* s_BufferBase, * s_BufferPtr;

    static uint32_t s_QuadCount;

    static unsigned int s_EBO;

private:
    // GPU resources
    static unsigned int s_VAO;
    static unsigned int s_VBO;
    static unsigned int s_Shader;

    // Camera
    static glm::mat4 s_ViewProjection;

    // Texture ID
    static unsigned int s_Texture;
};
