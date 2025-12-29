#include "Shader.h"

#include <glad/glad.h>
#include <fstream>
#include <sstream>
#include <iostream>

Shader::Shader(const std::string& filepath)
{
    std::string source = ReadFile(filepath);

    const std::string typeToken = "#type";
    size_t pos = source.find(typeToken);
    size_t eol = source.find_first_of("\r\n", pos);
    size_t begin = pos + typeToken.size() + 1;
    std::string type = source.substr(begin, eol - begin);

    size_t nextLinePos = source.find_first_not_of("\r\n", eol);
    size_t pos2 = source.find(typeToken, nextLinePos);

    std::string vertexSrc   = source.substr(nextLinePos, pos2 - nextLinePos);

    eol = source.find_first_of("\r\n", pos2);
    begin = pos2 + typeToken.size() + 1;
    type = source.substr(begin, eol - begin);

    nextLinePos = source.find_first_not_of("\r\n", eol);
    std::string fragmentSrc = source.substr(nextLinePos);

    m_RendererID = CreateShader(vertexSrc, fragmentSrc);
}

Shader::~Shader()
{
    glDeleteProgram(m_RendererID);
}

void Shader::Bind() const
{
    glUseProgram(m_RendererID);
}

void Shader::Unbind() const
{
    glUseProgram(0);
}

void Shader::SetMat4(const std::string& name, const glm::mat4& value)
{
    int location = glGetUniformLocation(m_RendererID, name.c_str());
    glUniformMatrix4fv(location, 1, GL_FALSE, &value[0][0]);
}

void Shader::SetInt(const std::string& name, int value)
{
    int location = glGetUniformLocation(m_RendererID, name.c_str());
    glUniform1i(location, value);
}

void Shader::SetFloat(const std::string& name, float value)
{
    int location = glGetUniformLocation(m_RendererID, name.c_str());
    glUniform1f(location, value);
}

std::string Shader::ReadFile(const std::string& path)
{
    std::ifstream file(path);
    std::stringstream ss;

    if (!file.is_open())
    {
        std::cerr << "Failed to open shader file: " << path << std::endl;
        return "";
    }

    ss << file.rdbuf();
    return ss.str();
}

unsigned int Shader::CompileShader(unsigned int type, const std::string& source)
{
    unsigned int id = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(id, 1, &src, nullptr);
    glCompileShader(id);

    int result;
    glGetShaderiv(id, GL_COMPILE_STATUS, &result);
    if (result == GL_FALSE)
    {
        int length;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
        std::string message(length, ' ');
        glGetShaderInfoLog(id, length, &length, &message[0]);

        std::cerr << "Shader compile error:\n" << message << std::endl;
        glDeleteShader(id);
        return 0;
    }

    return id;
}

unsigned int Shader::CreateShader(const std::string& vertexSrc, const std::string& fragmentSrc)
{
    unsigned int program = glCreateProgram();
    unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexSrc);
    unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentSrc);

    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glValidateProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    return program;
}
