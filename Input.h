#pragma once
#include <GLFW/glfw3.h>

class Input
{
public:
    static bool IsKeyPressed(int key);
    static bool IsKeyJustPressed(int key);
    
private:
    static bool s_KeyStates[GLFW_KEY_LAST + 1];
};
