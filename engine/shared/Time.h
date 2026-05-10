#pragma once
#include <cstdint>

class Time {
public:
    static void Init();
    static void Update();
    static float GetDeltaTime();

private:
    static uint32_t s_LastTick;
    static float s_DeltaTime;
};
