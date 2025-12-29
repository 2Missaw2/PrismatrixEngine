#include "Renderer2D.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <stb/stb_image.h>

// Static data
unsigned int Renderer2D::s_VAO = 0;
unsigned int Renderer2D::s_VBO = 0;
unsigned int Renderer2D::s_EBO = 0;
unsigned int Renderer2D::s_Shader = 0;
unsigned int Renderer2D::s_Texture = 0;
glm::mat4 Renderer2D::s_ViewProjection;
Renderer2D::QuadVertex* Renderer2D::s_BufferBase = nullptr;
Renderer2D::QuadVertex* Renderer2D::s_BufferPtr  = nullptr;
uint32_t Renderer2D::s_QuadCount = 0;

static unsigned int CompileShader(unsigned int type, const char* src)
{
    unsigned int id = glCreateShader(type);
    glShaderSource(id, 1, &src, nullptr);
    glCompileShader(id);

    int success;
    glGetShaderiv(id, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(id, 512, nullptr, infoLog);
        std::cerr << "Shader compile error:\n" << infoLog << std::endl;
    }

    return id;
}

static unsigned int CreateShader()
{
    const char* vertexSrc = R"(
        #version 460 core
        layout (location = 0) in vec2 aPos;
        layout (location = 1) in vec2 aUV;

        uniform mat4 u_MVP;
        out vec2 v_UV;

        void main()
        {
            v_UV = aUV;
            gl_Position = u_MVP * vec4(aPos, 0.0, 1.0);
        }
    )";

    const char* fragmentSrc = R"(
        #version 460 core
        out vec4 FragColor;

        in vec2 v_UV;
        uniform sampler2D u_Texture;

        void main()
        {
            FragColor = texture(u_Texture, v_UV);
        }
    )";

    unsigned int program = glCreateProgram();
    unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexSrc);
    unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentSrc);

    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    return program;
}

void Renderer2D::Init()
{
    uint32_t indices[MaxIndices];
    uint32_t offset = 0;

    for (uint32_t i = 0; i < MaxIndices; i += 6)
    {
        indices[i + 0] = offset + 0;
        indices[i + 1] = offset + 1;
        indices[i + 2] = offset + 2;

        indices[i + 3] = offset + 2;
        indices[i + 4] = offset + 3;
        indices[i + 5] = offset + 0;

        offset += 4;
    }

    glGenVertexArrays(1, &s_VAO);
    glBindVertexArray(s_VAO);

    glGenBuffers(1, &s_VBO);
    glBindBuffer(GL_ARRAY_BUFFER, s_VBO);
    glBufferData(GL_ARRAY_BUFFER,
    MaxVertices * sizeof(QuadVertex),
    nullptr,
    GL_DYNAMIC_DRAW
    );

    glGenBuffers(1, &s_EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, s_EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
    sizeof(indices),
    indices,
    GL_STATIC_DRAW
    );

    // Position
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Renderer2D::QuadVertex), (void*)0);

    // UV
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Renderer2D::QuadVertex),
                          (void*)offsetof(Renderer2D::QuadVertex, UV));

    s_BufferBase = new QuadVertex[MaxVertices];
    s_BufferPtr  = s_BufferBase;

    s_Shader = CreateShader();

    int width, height, channels;
    stbi_set_flip_vertically_on_load(1);
    unsigned char* data = stbi_load("assets/test.png", &width, &height, &channels, 4);

    if (!data)
    {
        std::cerr << "Failed to load texture: assets/test.png\n";
    }
    
    glGenTextures(1, &s_Texture);
    glBindTexture(GL_TEXTURE_2D, s_Texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    if (data)
    {
        glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA8,
        width,
        height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        data
        );

        stbi_image_free(data);
    }

    glUseProgram(s_Shader);
    glUniform1i(glGetUniformLocation(s_Shader, "u_Texture"), 0);
}

void Renderer2D::Shutdown()
{
    glDeleteVertexArrays(1, &s_VAO);
    glDeleteBuffers(1, &s_VBO);
    glDeleteBuffers(1, &s_EBO);
    glDeleteProgram(s_Shader);
    delete[] s_BufferBase;
}

void Renderer2D::BeginScene(const Camera2D& camera)
{
    s_ViewProjection = camera.GetViewProjection();
    glUseProgram(s_Shader);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, s_Texture);

    s_BufferPtr = s_BufferBase;
    s_QuadCount = 0;
}

void Renderer2D::EndScene()
{
    if (s_QuadCount == 0)
        return;

    uint32_t dataSize =
        (uint8_t*)s_BufferPtr - (uint8_t*)s_BufferBase;

    glBindBuffer(GL_ARRAY_BUFFER, s_VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, dataSize, s_BufferBase);

    glm::mat4 vp = s_ViewProjection;
    glUniformMatrix4fv(
        glGetUniformLocation(s_Shader, "u_MVP"),
        1, GL_FALSE, &vp[0][0]
    );

    glBindVertexArray(s_VAO);
    glDrawElements(
    GL_TRIANGLES,
    s_QuadCount * 6,
    GL_UNSIGNED_INT,
    nullptr
    );
}

void Renderer2D::DrawQuad(const glm::vec2& position, const glm::vec2& size)
{
    if (s_QuadCount >= MaxQuads)
    {
        return;
    }

    glm::vec2 p0 = position;
    glm::vec2 p1 = position + glm::vec2(size.x, 0.0f);
    glm::vec2 p2 = position + size;
    glm::vec2 p3 = position + glm::vec2(0.0f, size.y);

    // UVs
    glm::vec2 uv0 = {0.0f, 0.0f};
    glm::vec2 uv1 = {1.0f, 0.0f};
    glm::vec2 uv2 = {1.0f, 1.0f};
    glm::vec2 uv3 = {0.0f, 1.0f};

    s_BufferPtr->Position = p0; s_BufferPtr->UV = uv0; s_BufferPtr++;
    s_BufferPtr->Position = p1; s_BufferPtr->UV = uv1; s_BufferPtr++;
    s_BufferPtr->Position = p2; s_BufferPtr->UV = uv2; s_BufferPtr++;
    s_BufferPtr->Position = p3; s_BufferPtr->UV = uv3; s_BufferPtr++;

    s_QuadCount++;
}
