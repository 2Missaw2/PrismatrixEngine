#pragma once

#include <string>
#include <glm/glm.hpp>

class Shader
{
public:
    Shader(const std::string& filepath);
    ~Shader();

    void Bind() const;
    void Unbind() const;

    void SetMat4(const std::string& name, const glm::mat4& value);
    void SetInt(const std::string& name, int value);
    void SetFloat(const std::string& name, float value);

private:
    unsigned int m_RendererID;

    std::string ReadFile(const std::string& path);
    unsigned int CompileShader(unsigned int type, const std::string& source);
    unsigned int CreateShader(const std::string& vertexSrc, const std::string& fragmentSrc);
};
