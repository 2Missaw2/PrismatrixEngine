#include "Input.h"
#include "EngineWindow.h"

extern GLFWwindow* g_GLFWWindow;

bool Input::s_KeyStates[GLFW_KEY_LAST + 1] = {};

bool Input::IsKeyPressed(int key)
{
    auto state = glfwGetKey(g_GLFWWindow, key);
    return state == GLFW_PRESS || state == GLFW_REPEAT;
}

bool Input::IsKeyJustPressed(int key)
{
    bool pressed = glfwGetKey(g_GLFWWindow, key) == GLFW_PRESS;

    bool justPressed = pressed && !s_KeyStates[key];
    s_KeyStates[key] = pressed;

    return justPressed;
}
