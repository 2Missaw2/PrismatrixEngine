#pragma once

struct GLFWwindow;

class Window
{
public:
    Window(int width, int height, const char* title);
    ~Window();

    void PollEvents();
    void SwapBuffers();
    bool ShouldClose() const;
    GLFWwindow* GetNativeWindow() const;

private:
    GLFWwindow* m_Window;
    float GetMouseDX();
    float GetMouseDY();
};
