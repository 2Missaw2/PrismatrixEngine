#include "Application.h"
#include "EngineTime.h"
#include "Renderer3D.h"
#include <glad/glad.h>
#include <iostream>

constexpr float FIXED_DT = 1.0f / 60.0f;
static Application* s_Instance = nullptr;
static bool firstMouse = true;
static double lastX = 0.0, lastY = 0.0;

Application::Application()
    : m_Window(1280, 720, "Prismatrix Engine"),
      m_Camera3D(
          60.0f,
          1280.0f / 720.0f,
          0.1f,
          100.0f
      )
{
    s_Instance = this;

    // OpenGL global state
    glEnable(GL_DEPTH_TEST);

    Renderer3D::Init();
}

Application& Application::Get()
{
    return *s_Instance;
}

void Application::Run()
{
    float accumulator = 0.0f;
    int frameCount = 0;
    float fpsTimer = 0.0f;

    EngineTime::Update();

    while (!m_Window.ShouldClose())
    {
        EngineTime::Update();
        float dt = EngineTime::GetDeltaTime();

        accumulator += dt;
        fpsTimer += dt;
        frameCount++;

        m_Window.PollEvents();

        Update(dt);

        while (accumulator >= FIXED_DT)
        {
            FixedUpdate(FIXED_DT);
            accumulator -= FIXED_DT;
        }

        Render();

        if (fpsTimer >= 1.0f)
        {
            std::cout << "FPS: " << frameCount << std::endl;
            frameCount = 0;
            fpsTimer = 0.0f;
        }

        m_Window.SwapBuffers();
    }

    Renderer3D::Shutdown();
}

void Application::Update(float dt)
{
     m_Camera3D.OnUpdate(dt);
}

void Application::FixedUpdate(float fixedDt)
{
}

void Application::Render()
{
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    Renderer3D::BeginScene(m_Camera3D);

    glm::mat4 transform = glm::mat4(1.0f);
    Renderer3D::DrawCube(transform); // temporary debug cube

    Renderer3D::EndScene();
}

void Application::OnMouseMove(double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xOffset = float(xpos - lastX);
    float yOffset = float(lastY - ypos); // reversed

    lastX = xpos;
    lastY = ypos;

    m_Camera3D.OnMouseMove(xOffset, yOffset);
}



