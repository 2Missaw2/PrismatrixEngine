#include "EngineTime.h"
#include <chrono>

using HighResClock = std::chrono::high_resolution_clock;

HighResClock::time_point EngineTime::s_LastFrameTime{};
float EngineTime::s_DeltaTime = 0.0f;

float EngineTime::GetDeltaTime()
{
    return s_DeltaTime;
}

void EngineTime::Update()
{
    auto now = HighResClock::now();
    s_DeltaTime = std::chrono::duration<float>(now - s_LastFrameTime).count();
    s_LastFrameTime = now;
}
