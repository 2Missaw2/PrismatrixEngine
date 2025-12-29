#include "Renderer3D.h"
#include <glad/glad.h>
#include "Shader.h"   

unsigned int Renderer3D::s_VAO = 0;
unsigned int Renderer3D::s_VBO = 0;
unsigned int Renderer3D::s_EBO = 0;

static Shader* s_Shader = nullptr;

void Renderer3D::Init()
{
    glEnable(GL_DEPTH_TEST);

    float vertices[] = {
        // positions
        -0.5f,-0.5f,-0.5f,
         0.5f,-0.5f,-0.5f,
         0.5f, 0.5f,-0.5f,
        -0.5f, 0.5f,-0.5f,

        -0.5f,-0.5f, 0.5f,
         0.5f,-0.5f, 0.5f,
         0.5f, 0.5f, 0.5f,
        -0.5f, 0.5f, 0.5f,
    };

    uint32_t indices[] = {
        0,1,2, 2,3,0, // back
        4,5,6, 6,7,4, // front
        0,4,7, 7,3,0, // left
        1,5,6, 6,2,1, // right
        3,2,6, 6,7,3, // top
        0,1,5, 5,4,0  // bottom
    };

    glGenVertexArrays(1, &s_VAO);
    glBindVertexArray(s_VAO);

    glGenBuffers(1, &s_VBO);
    glBindBuffer(GL_ARRAY_BUFFER, s_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &s_EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, s_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

    s_Shader = new Shader("assets/shaders/Basic3D.glsl");
}

void Renderer3D::Shutdown()
{
    delete s_Shader;

    glDeleteBuffers(1, &s_VBO);
    glDeleteBuffers(1, &s_EBO);
    glDeleteVertexArrays(1, &s_VAO);
}

void Renderer3D::BeginScene(const Camera3D& camera)
{
    s_Shader->Bind();
    s_Shader->SetMat4("u_ViewProjection", camera.GetViewProjection());
}

void Renderer3D::EndScene()
{
}

void Renderer3D::DrawCube(const glm::mat4& transform)
{
    s_Shader->SetMat4("u_Model", transform);
    glBindVertexArray(s_VAO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, nullptr);
}
