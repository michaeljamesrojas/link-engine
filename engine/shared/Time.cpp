#include "Time.h"
#include <SDL.h>

uint32_t Time::s_LastTick = 0;
float Time::s_DeltaTime = 0.0f;

void Time::Init() {
    s_LastTick = SDL_GetTicks();
    s_DeltaTime = 0.0f;
}

void Time::Update() {
    uint32_t currentTick = SDL_GetTicks();
    s_DeltaTime = (currentTick - s_LastTick) / 1000.0f;
    s_LastTick = currentTick;
}

float Time::GetDeltaTime() {
    return s_DeltaTime;
}
