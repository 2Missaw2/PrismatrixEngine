#include "EngineWindow.h"
#include "Application.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

GLFWwindow* g_GLFWWindow = nullptr;

static float mouseDX = 0.0f;
static float mouseDY = 0.0f;

static void MouseCallback(GLFWwindow* window, double xpos, double ypos)
{
    Application* app =
        static_cast<Application*>(glfwGetWindowUserPointer(window));

    if (!app)
        return;

    app->OnMouseMove(xpos, ypos);
}

Window::Window(int width, int height, const char* title)
{
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    m_Window = glfwCreateWindow(width, height, title, nullptr, nullptr);
    g_GLFWWindow = m_Window;
    glfwSetWindowUserPointer(m_Window, this);

    glfwMakeContextCurrent(m_Window);

    glfwSetCursorPosCallback(m_Window, MouseCallback);
    glfwSetInputMode(m_Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glfwSwapInterval(1);

    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS); // optional but recommended

    std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "Vendor:   " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "OpenGL:   " << glGetString(GL_VERSION) << std::endl;
}

Window::~Window()
{
    glfwDestroyWindow(m_Window);
    glfwTerminate();
}

void Window::PollEvents()
{
    glfwPollEvents();
}

void Window::SwapBuffers()
{
    glfwSwapBuffers(m_Window);
}

bool Window::ShouldClose() const
{
    return glfwWindowShouldClose(m_Window);
}

GLFWwindow* Window::GetNativeWindow() const
{
    return m_Window;
}

float Window::GetMouseDX()
{
    float dx = mouseDX;
    mouseDX = 0.0f;
    return dx;
}

float Window::GetMouseDY()
{
    float dy = mouseDY;
    mouseDY = 0.0f;
    return dy;
}
