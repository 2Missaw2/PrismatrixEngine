#pragma once
#include <string>

class Texture2D
{
public:
    Texture2D(const std::string& path);
    ~Texture2D();

    void Bind(unsigned int slot = 0) const;

    unsigned int GetID() const { return m_RendererID; }
    int GetWidth() const { return m_Width; }
    int GetHeight() const { return m_Height; }

private:
    unsigned int m_RendererID = 0;
    int m_Width = 0;
    int m_Height = 0;
};
