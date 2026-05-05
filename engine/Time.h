#pragma once
#include <SDL.h>

class Time {
public:
    static void Init();
    static void Update();
    static float GetDeltaTime();

private:
    static Uint32 s_LastTick;
    static float s_DeltaTime;
};
