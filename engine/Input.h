#pragma once
#include <SDL.h>

class Input {
public:
    static void Init();
    static void Update();
    static bool IsKeyDown(SDL_Scancode key);
    static bool WasQuitRequested();

private:
    static const Uint8* s_KeyboardState;
    static bool s_QuitRequested;
};
