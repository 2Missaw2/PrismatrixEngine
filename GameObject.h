#pragma once
#include "Transform.h"

class GameObject
{
public:
    virtual ~GameObject() = default;

    virtual void OnCreate() {}
    virtual void OnDestroy() {}

    virtual void Update(float dt) {}
    virtual void FixedUpdate(float fixedDt) {}
    virtual void Render(float alpha) {}

    Transform transform;
};
