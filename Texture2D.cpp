#include "Texture2D.h"
#include <glad/glad.h>
#include <stb/stb_image.h>
#include <iostream>

Texture2D::Texture2D(const std::string& path)
{
    stbi_set_flip_vertically_on_load(1);

    int channels;
    unsigned char* data = stbi_load(
        path.c_str(),
        &m_Width,
        &m_Height,
        &channels,
        4
    );

    if (!data)
    {
        std::cout << "Failed to load texture: " << path << std::endl;
        return;
    }

    glGenTextures(1, &m_RendererID);
    std::cout << "Texture ID: " << m_RendererID << std::endl;
    glBindTexture(GL_TEXTURE_2D, m_RendererID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA8,
        m_Width,
        m_Height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        data
    );

    glBindTexture(GL_TEXTURE_2D, 0);
    stbi_image_free(data);
}

Texture2D::~Texture2D()
{
    glDeleteTextures(1, &m_RendererID);
}

void Texture2D::Bind(unsigned int slot) const
{
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, m_RendererID);
}
