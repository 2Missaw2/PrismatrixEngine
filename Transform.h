#pragma once
#include <glm/glm.hpp>

struct Transform
{
    glm::vec2 position{ 0.0f, 0.0f };
    float rotation = 0.0f;          // radians
    glm::vec2 scale{ 1.0f, 1.0f };

    Transform() = default;

    Transform(const glm::vec2& pos)
        : position(pos) {}
};
