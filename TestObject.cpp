#include "TestObject.h"
#include "Renderer2D.h"
#include <iostream>

void TestObject::OnCreate()
{
    transform.position = { 400.0f, 400.0f };
    std::cout << "TestObject created\n";
    m_Texture = std::make_shared<Texture2D>("assets/test.png");
}

void TestObject::Update(float dt)
{
    static float timer = 0.0f;
    timer += dt;

    if (timer >= 1.0f)
    {
        std::cout << "X: " << transform.position.x << std::endl;
        timer = 0.0f;
    }
}

void TestObject::Render(float)
{
    Renderer2D::DrawQuad(
        transform.position,
        { 64.0f, 64.0f }
    );
}

