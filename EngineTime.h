#pragma once
#include <chrono>

class EngineTime {
public:
    static void Update();
    static float GetDeltaTime();

private:
    static std::chrono::high_resolution_clock::time_point s_LastFrameTime;
    static float s_DeltaTime;
};
