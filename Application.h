#pragma once

#include "EngineWindow.h"
#include "Camera3D.h"

class Application
{
public:
    Application();

    static Application& Get();

    Camera3D& GetCamera3D() { return m_Camera3D; }

    void OnMouseMove(double xpos, double ypos);

    void Run();

private:
    void Update(float dt);
    void FixedUpdate(float fixedDt);
    void Render();

private:
    Window   m_Window;
    Camera3D m_Camera3D;
};
