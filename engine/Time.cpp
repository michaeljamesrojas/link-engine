#include "Time.h"

Uint32 Time::s_LastTick = 0;
float Time::s_DeltaTime = 0.0f;

void Time::Init() {
    s_LastTick = SDL_GetTicks();
    s_DeltaTime = 0.0f;
}

void Time::Update() {
    Uint32 currentTick = SDL_GetTicks();
    s_DeltaTime = (currentTick - s_LastTick) / 1000.0f;
    s_LastTick = currentTick;
}

float Time::GetDeltaTime() {
    return s_DeltaTime;
}
