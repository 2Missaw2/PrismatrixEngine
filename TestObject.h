#pragma once
#include <memory>
#include "GameObject.h"
#include "Texture2D.h"

class TestObject : public GameObject
{
public:
    void OnCreate() override;
    void Update(float dt) override;
    void Render(float alpha) override;
private:
    std::shared_ptr<Texture2D> m_Texture;
};
